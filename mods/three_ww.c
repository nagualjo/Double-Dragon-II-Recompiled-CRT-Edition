/* Optional DD2 USA Rev 1 encounter reinforcements. See docs/3ww-mode.md. */
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"

#include <stdio.h>

#define PLUGIN_ID "dd2.3ww"
#define START_ID "dd2.3ww.budget"
#define GROUND_ID "dd2.3ww.wave"
#define DOOR_ID "dd2.3ww.door"

enum {
    AREA = 0x0422, WAVE = 0x0423, SCRIPT = 0x0424, REMAINING = 0x0425, CURSOR = 0x0426,
    FIRST_ENEMY_ID = 0xC1,
    WAVE_SCRIPT = 0x00, DOOR_SCRIPT = 0x09,
    DOPPELGANGER = 0x0C, SHADOW_WARRIOR = 0x11, SYMBOL_II = 0x1E,
    SAVED_AREA = 0x0493, SAVED_WAVE = 0x0494, BATCH_SIZE = 0x0495, BATCHES_LEFT = 0x0496,
    EXTRA_BATCHES = 2, WAVE_FIRST_RECORD = 0x0D, DOOR_FIRST_RECORD = 0x0E
};

static int begin_encounter(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1902E) return 0;
    const unsigned script = cyc_mod_peek(SCRIPT);
    const unsigned id = cyc_mod_peek(FIRST_ENEMY_ID);
    const unsigned count = cyc_mod_peek(REMAINING);
    /* Use the effective quota after the native roster check. The characters
     * that copy a player or drive the finale have their own lifecycle. */
    const bool can_repeat = count && (script == WAVE_SCRIPT || script == DOOR_SCRIPT) &&
                            id != DOPPELGANGER && id != SHADOW_WARRIOR && id != SYMBOL_II;
    cyc_mod_poke(SAVED_AREA, cyc_mod_peek(AREA));
    cyc_mod_poke(SAVED_WAVE, cyc_mod_peek(WAVE));
    cyc_mod_poke(BATCH_SIZE, can_repeat ? (uint8_t)count : 0);
    cyc_mod_poke(BATCHES_LEFT, can_repeat ? EXTRA_BATCHES : 0);
    return 0;
}

static int refill_encounter(uint16_t pc)
{
    const size_t offset = cyc_mod_prg_offset(pc);
    const unsigned script = cyc_mod_peek(SCRIPT);
    if ((offset != 0x18885 || script != WAVE_SCRIPT) &&
        (offset != 0x189FD || script != DOOR_SCRIPT)) return 0;
    if (cyc_mod_peek(REMAINING) ||
        cyc_mod_peek(SAVED_AREA) != cyc_mod_peek(AREA) ||
        cyc_mod_peek(SAVED_WAVE) != cyc_mod_peek(WAVE)) return 0;

    const unsigned left = cyc_mod_peek(BATCHES_LEFT);
    const unsigned count = cyc_mod_peek(BATCH_SIZE);
    if (!count || !left || left > EXTRA_BATCHES) return 0;

    /* The following native LDA sees the new quota before it can end the
     * encounter. Restart the record cursor so the loader never runs past
     * the authored list. Its own free-slot check controls actual arrivals. */
    cyc_mod_poke(CURSOR, script == DOOR_SCRIPT ? DOOR_FIRST_RECORD : WAVE_FIRST_RECORD);
    cyc_mod_poke(REMAINING, (uint8_t)count);
    cyc_mod_poke(BATCHES_LEFT, (uint8_t)(left - 1));
    return 0;
}

static void set_hooks(bool enabled)
{
    nes_mod_set_function_hook_enabled(START_ID, enabled);
    nes_mod_set_function_hook_enabled(GROUND_ID, enabled);
    nes_mod_set_function_hook_enabled(DOOR_ID, enabled);
}

static void reset(void) { set_hooks(false); }
static void activate(void) { set_hooks(true); }

NES_MOD_CONSTRUCTOR(register_dd2_three_ww)
{
    if (!nes_mod_register_function_entry_plugin(START_ID, 0x902E, begin_encounter) ||
        !nes_mod_register_function_entry_plugin(GROUND_ID, 0x8885, refill_encounter) ||
        !nes_mod_register_function_entry_plugin(DOOR_ID, 0x89FD, refill_encounter) ||
        !nes_mod_register_reset_callback(reset) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "3WW Mode changes the enemy quota in local games.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, activate))
        fprintf(stderr, "[DD2] Could not register %s. 3WW Mode unavailable.\n", PLUGIN_ID);
}
