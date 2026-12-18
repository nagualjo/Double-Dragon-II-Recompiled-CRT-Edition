/* Optional DD2 input policy for the cycle backend. See docs/fixed-controls.md. */
#include "cyc_mod.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"

#include <stdio.h>

#define PLUGIN_ID "dd2.fixed-attacks"
enum { LEFT_ATTACK_PC = 0x86FF, LEFT_ATTACK_PRG = 0x186FF, ATTACK_BITS = 0xC0 };

static int fixed_attacks(uint16_t pc)
{
    /* The hook signature checks the mapped code. Also reject another bank
     * at the same CPU address and anything outside the two player slots. */
    if (cyc_mod_prg_offset(pc) != LEFT_ATTACK_PRG) return 0;
    CycModRegs regs;
    cyc_mod_regs(&regs);
    if (regs.x >= 2) return 0;

    /* Facing right, DD2 already converts A (0x80) into punch (0x40) and
     * B (0x40) into kick (0x80). Mirror that conversion on the left path.
     * Only swap single presses. Keep A+B, releases and other bits intact.
     * Resume at the original AND, which sets N/Z before the game stores
     * the result. The pad and held-button history are never rewritten. */
    const unsigned attack = regs.a & ATTACK_BITS;
    if (attack != 0 && attack != ATTACK_BITS) {
        regs.a ^= ATTACK_BITS;
        cyc_mod_set_regs(&regs);
    }
    return 0;
}

static void reset_attacks(void)  { nes_mod_set_function_hook_enabled(PLUGIN_ID, 0); }
static void enable_attacks(void) { nes_mod_set_function_hook_enabled(PLUGIN_ID, 1); }

NES_MOD_CONSTRUCTOR(register_dd2_attacks)
{
    if (!nes_mod_register_function_entry_plugin(PLUGIN_ID, LEFT_ATTACK_PC, fixed_attacks) ||
        !nes_mod_register_reset_callback(reset_attacks) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "Fixed attack buttons change local gameplay input.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, enable_attacks)) {
        fprintf(stderr, "[DD2] Could not register %s. Fixed attack buttons unavailable.\n", PLUGIN_ID);
    }
}
