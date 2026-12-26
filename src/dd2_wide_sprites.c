#include "dd2_wide_sprites.h"

#include "cyc_mod.h"
#include "mod_runtime.h"

#include <stdio.h>
#include <string.h>

#define BUILD_ID "dd2.widescreen.oam-build"
#define PIECE_ID "dd2.widescreen.oam-piece"
#define READY_ID "dd2.widescreen.oam-ready"
#define DMA_ID "dd2.widescreen.oam-dma"

enum {
    OAM_BUILD = 0xe7a2, OAM_PIECE = 0xeab4, OAM_READY = 0xe867, OAM_DMA = 0xfe59,
    AREA = 0x0422, ACTOR = 0x001a, OBJECT_ID = 0x00bf, OBJECT_FLAGS = 0x003c,
    Y_LO = 0x0092, Y_HI = 0x009b, HEIGHT_LO = 0x00ad, HEIGHT_HI = 0x00b6,
    RELATIVE_X = 0x001f, CAMERA_Y = 0x00d2,
    OFFSET_INDEX = 0x000c, OFFSET_TABLE = 0x002f, OAM_PAGE = 0x0200,
    MISSION_ONE = 0, PILOT_ENEMY = 0x02, SPRITE_CAPACITY = 64
};

typedef struct {
    Dd2WideSprite pieces[SPRITE_CAPACITY];
    size_t count;
} SpriteList;

static SpriteList assembling, visible;
static bool building, ready;

static unsigned word(unsigned lo, unsigned hi)
{
    return cyc_mod_peek((uint16_t)lo) | (unsigned)cyc_mod_peek((uint16_t)hi) << 8;
}

void dd2_wide_sprites_clear(void)
{
    assembling.count = visible.count = 0;
    building = ready = false;
}

void dd2_wide_sprites_enable(bool enabled)
{
    dd2_wide_sprites_clear();
    nes_mod_set_function_hook_enabled(BUILD_ID, enabled);
    nes_mod_set_function_hook_enabled(PIECE_ID, enabled);
    nes_mod_set_function_hook_enabled(READY_ID, enabled);
    nes_mod_set_function_hook_enabled(DMA_ID, enabled);
}

const Dd2WideSprite *dd2_wide_sprites_visible(size_t *count)
{
    *count = visible.count;
    return visible.pieces;
}

static int begin_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1e7a2) return 0;
    assembling.count = 0;
    ready = false;
    building = true;
    return 0;
}

static int observe_piece(uint16_t pc)
{
    if (!building || assembling.count == SPRITE_CAPACITY ||
        cyc_mod_prg_offset(pc) != 0x1eab4 || cyc_mod_peek(AREA) != MISSION_ONE) return 0;

    const unsigned actor = cyc_mod_peek(ACTOR);
    if (actor < 2 || actor > 3 || !(cyc_mod_peek(OBJECT_FLAGS + actor) & 0x80) ||
        cyc_mod_peek(OBJECT_ID + actor) != PILOT_ENEMY) return 0;

    /* The caller has already written tile and attributes. At this site A
     * holds the high byte of projected X, before DD2 rejects either edge. */
    CycModRegs regs;
    cyc_mod_regs(&regs);
    if (!regs.x || (regs.x & 3)) return 0;
    const int x = (int16_t)(cyc_mod_peek(RELATIVE_X) | (unsigned)regs.a << 8);

    const unsigned table = word(OFFSET_TABLE, OFFSET_TABLE + 1);
    const unsigned index = (uint8_t)(cyc_mod_peek(OFFSET_INDEX) + 1);
    uint8_t offset;
    if (table < 0x8000 || table + index > 0xffff ||
        !cyc_mod_peek_ok((uint16_t)(table + index), &offset)) return 0;

    /* Match the vertical path of the same projector, including its clip.
     * The PPU draws the first row one line after the stored OAM Y. */
    const int y = (int)word(Y_LO + actor, Y_HI + actor) +
                  (int)word(HEIGHT_LO + actor, HEIGHT_HI + actor) +
                  19 + (int8_t)offset - (int)word(CAMERA_Y, CAMERA_Y + 1);
    if (y < 0x48 || y > 0xff) return 0;

    assembling.pieces[assembling.count++] = (Dd2WideSprite){
        .x = (int16_t)x,
        .y = (uint8_t)(256 - y),
        .tile = cyc_mod_peek((uint16_t)(OAM_PAGE + regs.x + 1)),
        .attributes = cyc_mod_peek((uint16_t)(OAM_PAGE + regs.x + 2)),
        .actor = (uint8_t)(actor - 2),
    };
    return 0;
}

static int finish_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1e867 || !building) return 0;
    ready = true;
    building = false;
    return 0;
}

static int publish_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1fe59) return 0;
    CycModRegs regs;
    cyc_mod_regs(&regs);
    if (regs.a != (OAM_PAGE >> 8)) return 0;
    if (building || cyc_mod_peek(AREA) != MISSION_ONE) {
        visible.count = 0;
    } else if (ready) {
        visible.count = assembling.count;
        memcpy(visible.pieces, assembling.pieces, assembling.count * sizeof(*visible.pieces));
        ready = false;
    }
    return 0;
}

NES_MOD_CONSTRUCTOR(register_dd2_wide_sprites)
{
    if (!nes_mod_register_function_entry_plugin(BUILD_ID, OAM_BUILD, begin_sprites) ||
        !nes_mod_register_function_entry_plugin(PIECE_ID, OAM_PIECE, observe_piece) ||
        !nes_mod_register_function_entry_plugin(READY_ID, OAM_READY, finish_sprites) ||
        !nes_mod_register_function_entry_plugin(DMA_ID, OAM_DMA, publish_sprites)) {
        fprintf(stderr, "[DD2] Could not register widescreen sprite observers.\n");
    }
}
