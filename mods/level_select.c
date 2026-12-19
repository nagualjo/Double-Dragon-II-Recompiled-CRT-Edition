/* DD2 USA Rev 1, new games only. See docs/level-select.md. */
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"

#include <stdio.h>

#define PLUGIN_ID "dd2.level-select"
enum {
    START_PC = 0xED7C, START_PRG = 0x1ED7C,
    GAME_FLAGS = 0x35, CONTINUE_BIT = 0x40, AREA = 0x0422
};

static int select_mission(uint16_t pc)
{
    /* Several missions span multiple areas. Start at each mission's first
     * area, before the game reads the map, enemies, music or player data. */
    static const uint8_t first_area[] = { 0, 1, 2, 3, 5, 6, 7, 12, 13 };
    if (cyc_mod_prg_offset(pc) != START_PRG) return 0;
    const uint8_t flags = cyc_mod_peek(GAME_FLAGS);
    if (flags & CONTINUE_BIT) return 0;

    char mission[2];
    if (!nes_mod_option_value("dd2.levels", "level-select", "mission", mission, sizeof mission) ||
        mission[0] < '2' || mission[0] > '9') return 0;

    /* Use the game's own nonzero-area start path. The flag prevents
     * $EE33 from clearing the area and the game consumes it at $EE66. */
    cyc_mod_poke(AREA, first_area[mission[0] - '1']);
    cyc_mod_poke(GAME_FLAGS, flags | CONTINUE_BIT);
    return 0;
}

static void reset_levels(void)  { nes_mod_set_function_hook_enabled(PLUGIN_ID, 0); }
static void enable_levels(void) { nes_mod_set_function_hook_enabled(PLUGIN_ID, 1); }

NES_MOD_CONSTRUCTOR(register_dd2_levels)
{
    if (!nes_mod_register_function_entry_plugin(PLUGIN_ID, START_PC, select_mission) ||
        !nes_mod_register_reset_callback(reset_levels) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "Level select changes the starting mission.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, enable_levels)) {
        fprintf(stderr, "[DD2] Could not register %s. Level select unavailable.\n", PLUGIN_ID);
    }
}
