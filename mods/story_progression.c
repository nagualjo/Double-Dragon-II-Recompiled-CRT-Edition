/* Optional DD2 USA Rev 1 story routes. See docs/story-routes.md. */
#include "story_routes.h"
#include "characters.h"
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"

#include <stdio.h>

#define PLUGIN_ID "dd2.story"
#define ADVANCE_ID "dd2.story.advance"
#define LIMIT_ID "dd2.story.difficulty-limit"
#define COUNT_ID "dd2.story.scene-count"
#define SCENE_ID "dd2.story.scene-index"
enum {
    ADVANCE_PC = 0x94E7, ADVANCE_PRG = 0x194E7,
    LIMIT_PC = 0x94D5, LIMIT_PRG = 0x194D5,
    COUNT_PC = 0xFABB, COUNT_PRG = 0x1FABB,
    SCENE_PC = 0xFB06, SCENE_PRG = 0x1FB06,
    AREA = 0x0422, DIFFICULTY = 0x0435, FLAGS = 0x0035, PROLOGUE = 0x02,
    EMPTY_SCENE_AREA = 4
};

/* Player 1 owns the shared route in cooperative play. */
static const Dd2StoryRoute *current_route(void)
{
    const Dd2StoryProfile *profile = dd2_story_for_character(dd2_character_selected(0));
    return profile ? profile->route : NULL;
}

static int advance(uint16_t pc)
{
    uint8_t area, next;
    if (cyc_mod_prg_offset(pc) != ADVANCE_PRG) return 0;
    area = cyc_mod_peek(AREA);
    if (dd2_story_next_area(current_route(), area, &next) && next != area + 1)
        /* The original INC immediately follows. It then loads the destination
         * using its normal initialization, checkpoints and music. */
        cyc_mod_poke(AREA, (uint8_t)(next - 1));
    return 0;
}

static int difficulty_limit(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != LIMIT_PRG) return 0;
    const Dd2StoryProfile *profile = dd2_story_for_character(dd2_character_selected(0));
    uint8_t difficulty = cyc_mod_peek(DIFFICULTY), last;
    if (!profile || !dd2_story_valid(profile->route) || difficulty > 2) return 0;
    const Dd2StoryProfile *partner = dd2_story_for_character(dd2_character_selected(1));
    bool unlocked = profile->difficulty == DD2_STORY_DIFFICULTY_UNLOCK_ALL ||
                    (partner && partner->difficulty == DD2_STORY_DIFFICULTY_UNLOCK_ALL);
    if (!unlocked && profile->route == &dd2_story_stock)
        return 0;
    if (!unlocked &&
        (profile->difficulty != DD2_STORY_DIFFICULTY_ROUTE ||
         !dd2_story_difficulty_end(profile->route, difficulty, &last))) return 0;
    /* The native CMP expects 2, 12 or 15. Present that value only at the
     * route's limit. The actual area remains untouched for initialization. */
    static const uint8_t native_limits[] = { 2, 12, DD2_STORY_END };
    CycModRegs regs;
    cyc_mod_regs(&regs);
    regs.a = !unlocked &&
             cyc_mod_peek(AREA) == last ? native_limits[difficulty] : 0xFF;
    cyc_mod_set_regs(&regs);
    return 0;
}

static int scene_override(uint8_t *scene)
{
    if (cyc_mod_peek(FLAGS) & PROLOGUE) return 0;
    return dd2_story_scene(current_route(), cyc_mod_peek(AREA), scene) &&
           *scene != DD2_SCENE_NATIVE;
}

static int scene_count(uint16_t pc)
{
    uint8_t scene;
    if (cyc_mod_prg_offset(pc) != COUNT_PRG || !scene_override(&scene)) return 0;
    CycModRegs regs;
    cyc_mod_regs(&regs);
    /* Area 4 has no native scene. Its zero count makes the dispatcher return. */
    regs.x = scene == DD2_SCENE_NONE ? EMPTY_SCENE_AREA : scene;
    cyc_mod_set_regs(&regs);
    return 0;
}

static int scene_index(uint16_t pc)
{
    uint8_t scene;
    if (cyc_mod_prg_offset(pc) != SCENE_PRG || !scene_override(&scene) ||
        scene == DD2_SCENE_NONE) return 0;
    CycModRegs regs;
    cyc_mod_regs(&regs);
    /* The next ASL/TAX selects the matching native scene sequence. */
    regs.a = scene;
    cyc_mod_set_regs(&regs);
    return 0;
}

static void story_hooks(int enabled)
{
    nes_mod_set_function_hook_enabled(ADVANCE_ID, enabled);
    nes_mod_set_function_hook_enabled(LIMIT_ID, enabled);
    nes_mod_set_function_hook_enabled(COUNT_ID, enabled);
    nes_mod_set_function_hook_enabled(SCENE_ID, enabled);
}

static void reset_story(void) { story_hooks(0); }
static void enable_story(void) { story_hooks(1); }
void dd2_story_enable_character_routes(void) { story_hooks(1); }

NES_MOD_CONSTRUCTOR(register_dd2_story)
{
    if (!nes_mod_register_function_entry_plugin(ADVANCE_ID, ADVANCE_PC, advance) ||
        !nes_mod_register_function_entry_plugin(LIMIT_ID, LIMIT_PC, difficulty_limit) ||
        !nes_mod_register_function_entry_plugin(COUNT_ID, COUNT_PC, scene_count) ||
        !nes_mod_register_function_entry_plugin(SCENE_ID, SCENE_PC, scene_index) ||
        !nes_mod_register_reset_callback(reset_story) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "Story routes change local mission progression.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, enable_story)) {
        fprintf(stderr, "[DD2] Could not register %s. Story routes unavailable.\n", PLUGIN_ID);
    }
}
