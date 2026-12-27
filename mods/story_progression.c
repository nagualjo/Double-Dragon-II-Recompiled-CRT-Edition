/* Optional DD2 USA Rev 1 story routes. See docs/story-routes.md. */
#include "story_runtime.h"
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
#define SCENE_WAIT_ID "dd2.story.scene-wait"
#define SCENE_END_ID "dd2.story.scene-end"
enum {
    ADVANCE_PC = 0x94E7, ADVANCE_PRG = 0x194E7,
    LIMIT_PC = 0x94D5, LIMIT_PRG = 0x194D5,
    COUNT_PC = 0xFABB, COUNT_PRG = 0x1FABB,
    SCENE_PC = 0xFB06, SCENE_PRG = 0x1FB06,
    SCENE_WAIT_PC = 0xFB4D, SCENE_WAIT_PRG = 0x1FB4D,
    SCENE_END_PC = 0xFB72, SCENE_END_PRG = 0x1FB72,
    NATIVE_SCENE_TIMER = 0xFF,
    AREA = 0x0422, DIFFICULTY = 0x0435, FLAGS = 0x0035, PROLOGUE = 0x02,
    EMPTY_SCENE_AREA = 4, SAVED_PROFILE = 0x0444, CARD_TIMER = 0x0445,
    BUTTON_PRESS = 0xE0, SELECT = 0x20, PAUSED = 0x80,
    CARD_PENDING = 0xFE, CARD_DISMISSED = 0xFF
};

static bool story_enabled;

/* Player 1 chooses the shared route at the start of a new game. Existing
 * saves with no key or an unavailable version use the original route. */
static const Dd2StoryProfile *current_profile(void)
{
    uint8_t key = cyc_mod_peek(SAVED_PROFILE);
    const Dd2StoryProfile *profile = key ? dd2_story_profile_by_key(key) : NULL;
    if (profile && profile->save_key == key && dd2_story_valid(profile->route))
        return profile;
    return dd2_character_selected(0) ? &dd2_story_all_paths_profile : &dd2_story_standard_profile;
}

Dd2StoryIntro dd2_story_active_intro(void)
{
    if (!story_enabled || !(cyc_mod_peek(FLAGS) & PROLOGUE) || cyc_mod_peek(AREA))
        return DD2_STORY_INTRO_NATIVE;
    return current_profile()->intro;
}

void dd2_story_start_new_game(void)
{
    if (!story_enabled) return;
    const Dd2StoryProfile *profile = dd2_story_for_character(dd2_character_selected(0));
    uint8_t key = profile && dd2_story_valid(profile->route) ? profile->save_key : 0;
    if (key && dd2_story_profile_by_key(key) != profile) key = 0;
    if (key || cyc_mod_peek(SAVED_PROFILE)) cyc_mod_poke(SAVED_PROFILE, key);
    if (cyc_mod_peek(CARD_TIMER)) cyc_mod_poke(CARD_TIMER, 0);
}

static void arm_card(uint8_t area)
{
    uint8_t timer = cyc_mod_peek(CARD_TIMER);
    const Dd2StoryCard *card = dd2_story_card_for_area(current_profile(), area);
    if (card && timer == (card->scene == DD2_STORY_CARD_OVERLAY ? 0 : CARD_PENDING))
        cyc_mod_poke(CARD_TIMER, card->frames);
}

const Dd2StoryCard *dd2_story_active_card(void)
{
    if (!story_enabled) return NULL;
    uint8_t timer = cyc_mod_peek(CARD_TIMER);
    if (!timer || timer > DD2_STORY_CARD_MAX_FRAMES) return NULL;
    const Dd2StoryCard *card = dd2_story_card_for_area(current_profile(), cyc_mod_peek(AREA));
    return card && timer <= card->frames ? card : NULL;
}

void dd2_story_tick_card(void)
{
    const Dd2StoryCard *card = dd2_story_active_card();
    if (!card || card->scene != DD2_STORY_CARD_OVERLAY ||
        (cyc_mod_peek(FLAGS) & PAUSED)) return;
    uint8_t timer = cyc_mod_peek(CARD_TIMER);
    bool dismiss = (cyc_mod_peek(BUTTON_PRESS) & SELECT) != 0;
    if (cyc_mod_peek(0x34) & 0x80)
        dismiss = dismiss || (cyc_mod_peek(BUTTON_PRESS + 1) & SELECT) != 0;
    cyc_mod_poke(CARD_TIMER, dismiss || timer == 1 ? CARD_DISMISSED : timer - 1);
}

unsigned dd2_story_card_elapsed(const Dd2StoryCard *card)
{
    return card->frames - cyc_mod_peek(CARD_TIMER);
}

static int advance(uint16_t pc)
{
    uint8_t area, next;
    if (cyc_mod_prg_offset(pc) != ADVANCE_PRG) return 0;
    area = cyc_mod_peek(AREA);
    if (cyc_mod_peek(CARD_TIMER)) cyc_mod_poke(CARD_TIMER, 0);
    if (dd2_story_next_area(current_profile()->route, area, &next)) {
        const Dd2StoryCard *card = dd2_story_card_for_area(current_profile(), next);
        if (card && card->scene != DD2_STORY_CARD_OVERLAY)
            cyc_mod_poke(CARD_TIMER, CARD_PENDING);
        /* The original INC immediately follows and loads the destination. */
        if (next != area + 1) cyc_mod_poke(AREA, (uint8_t)(next - 1));
        if (next == DD2_STORY_END) arm_card(next);
    }
    return 0;
}

static int difficulty_limit(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != LIMIT_PRG) return 0;
    const Dd2StoryProfile *profile = current_profile();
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
    return dd2_story_scene(current_profile()->route, cyc_mod_peek(AREA), scene) &&
           *scene != DD2_SCENE_NATIVE;
}

static int scene_count(uint16_t pc)
{
    uint8_t scene;
    if (cyc_mod_prg_offset(pc) != COUNT_PRG) return 0;
    arm_card(cyc_mod_peek(AREA));
    if (!scene_override(&scene)) return 0;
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

/* Run one tick per native wait iteration (three NMIs). The native dispatcher
 * continues to handle music, fade, input and loading the next stage. */
static int scene_wait(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != SCENE_WAIT_PRG) return 0;
    const Dd2StoryCard *card = dd2_story_active_card();
    if (!card || card->scene == DD2_STORY_CARD_OVERLAY) return 0;
    uint8_t timer = cyc_mod_peek(CARD_TIMER);
    if (card->scene == DD2_STORY_CARD_LOVE_IS_IN_THE_AIR) {
        /* The hook runs before the native DEC. Use its countdown to store
         * which half of the story tick is active, including in save states. */
        enum { SECOND_HALF = 0xFD };
        if (cyc_mod_peek(NATIVE_SCENE_TIMER) != SECOND_HALF) {
            cyc_mod_poke(NATIVE_SCENE_TIMER, SECOND_HALF + 1);
            return 0;
        }
        cyc_mod_poke(NATIVE_SCENE_TIMER, SECOND_HALF);
    }
    if (timer > 1) cyc_mod_poke(CARD_TIMER, timer - 1);
    else cyc_mod_poke(NATIVE_SCENE_TIMER, 1);
    return 0;
}

static int scene_end(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != SCENE_END_PRG) return 0;
    const Dd2StoryCard *card = dd2_story_active_card();
    if (card && card->scene != DD2_STORY_CARD_OVERLAY)
        cyc_mod_poke(CARD_TIMER, CARD_DISMISSED);
    return 0;
}

static void story_hooks(int enabled)
{
    story_enabled = enabled != 0;
    dd2_character_story_start_enabled(story_enabled);
    nes_mod_set_function_hook_enabled(ADVANCE_ID, enabled);
    nes_mod_set_function_hook_enabled(LIMIT_ID, enabled);
    nes_mod_set_function_hook_enabled(COUNT_ID, enabled);
    nes_mod_set_function_hook_enabled(SCENE_ID, enabled);
    nes_mod_set_function_hook_enabled(SCENE_WAIT_ID, enabled);
    nes_mod_set_function_hook_enabled(SCENE_END_ID, enabled);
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
        !nes_mod_register_function_entry_plugin(SCENE_WAIT_ID, SCENE_WAIT_PC, scene_wait) ||
        !nes_mod_register_function_entry_plugin(SCENE_END_ID, SCENE_END_PC, scene_end) ||
        !nes_mod_register_reset_callback(reset_story) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "Story routes change local mission progression.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, enable_story)) {
        fprintf(stderr, "[DD2] Could not register %s. Story routes unavailable.\n", PLUGIN_ID);
    }
}
