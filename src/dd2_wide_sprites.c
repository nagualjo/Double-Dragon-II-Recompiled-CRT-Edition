#include "dd2_wide_sprites.h"
#include "dd2_world_view.h"
#include "../mods/characters.h"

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
    AREA = 0x0422, ACTOR = 0x001a, OBJECT_ID = 0x00bf, OBJECT_FLAGS = 0x003c, ACTOR_STATE = 0x0043,
    X_LO = 0x0077, X_HI = 0x0080, Y_LO = 0x0092, Y_HI = 0x009b,
    HEIGHT_LO = 0x00ad, HEIGHT_HI = 0x00b6, CAMERA_X = 0x00d0, CAMERA_Y = 0x00d2,
    RELATIVE_X = 0x001f,
    OFFSET_INDEX = 0x000c, OFFSET_TABLE = 0x002f, OAM_PAGE = 0x0200,
    ENEMY_FIRST = 2, WEAPON_FIRST = 4, DOUBLE_ILLUSION = 12,
    WILLIAMS = 0x02, ROPER = 0x03, LINDA = 0x04, CHIN = 0x09, BOOMERANG = 0x1a,
    KNOCKED_DOWN = 0x19, THROWN = 0x1e,
    GRAB_REACH = 0x4e, GRAB_ELBOW = 0x52, GRAB_HOLD = 0x57,
    SPRITE_CAPACITY = 64
};

typedef struct {
    Dd2WideSprite pieces[SPRITE_CAPACITY];
    Dd2WideActorFrame actors[DD2_WIDE_SPRITE_ACTORS];
    size_t count;
    int area;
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
    memset(assembling.actors, 0, sizeof(assembling.actors));
    memset(visible.actors, 0, sizeof(visible.actors));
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

const Dd2WideActorFrame *dd2_wide_sprites_actors(void)
{
    return visible.actors;
}

typedef enum { NO_CAPTURE, GLIDE_AT_EDGE, GLIDE_THROUGHOUT } CaptureScope;

static bool player_grab(unsigned state)
{
    return (state >= GRAB_REACH && state <= GRAB_ELBOW) || state == GRAB_HOLD;
}

static CaptureScope capture_actor(unsigned actor, unsigned id, unsigned state)
{
    if (actor >= WEAPON_FIRST) {
        if (dd2_character_ninja_projectile(actor)) return GLIDE_THROUGHOUT;
        return assembling.area == DD2_UNDERSEA_AREA && id == BOOMERANG ? GLIDE_THROUGHOUT : NO_CAPTURE;
    }
    if (state == THROWN || state == KNOCKED_DOWN) return GLIDE_THROUGHOUT;
    /* The native player emits the held enemy's tiles as part of its pose.
     * A selected fighter emits that attachment separately. */
    if (actor < ENEMY_FIRST) return player_grab(state) ? GLIDE_THROUGHOUT : NO_CAPTURE;
    if ((assembling.area == DD2_TURF_AREA && (id == WILLIAMS || id == ROPER)) ||
        (assembling.area == DD2_UNDERSEA_AREA && id == ROPER) ||
        (assembling.area == DD2_FOREST_AREA && id == LINDA) ||
        (assembling.area == DOUBLE_ILLUSION && id == CHIN)) return GLIDE_THROUGHOUT;
    /* Native fighter IDs. Slots 2 and 3 can also contain scripted objects,
     * so slot occupancy alone does not qualify a piece for the margin. */
    switch (id) {
    case 0x00: case 0x01: case 0x02: case 0x03: case 0x04:
    case 0x06: case 0x07: case 0x08: case 0x09: case 0x0a:
    case 0x0c: case 0x0f: case 0x11:
        return assembling.area == DD2_HELIPORT_AREA ? GLIDE_THROUGHOUT : GLIDE_AT_EDGE;
    default:
        return NO_CAPTURE;
    }
}

static int begin_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1e7a2) return 0;
    assembling.count = 0;
    assembling.area = cyc_mod_peek(AREA);
    memset(assembling.actors, 0, sizeof(assembling.actors));
    ready = false;
    building = true;
    return 0;
}

static void record_piece(unsigned actor, unsigned id, bool shared_glide, int x, int y,
                         uint8_t tile, uint8_t attributes, uint8_t fighter)
{
    Dd2WideActorFrame *frame = &assembling.actors[actor];
    if (!frame->active) {
        const int height = (int)word(Y_LO + actor, Y_HI + actor) +
                           (int)word(HEIGHT_LO + actor, HEIGHT_HI + actor);
        *frame = (Dd2WideActorFrame){
            .world_x = (int16_t)word(X_LO + actor, X_HI + actor),
            .world_y = -height,
            .camera_x = (int)word(CAMERA_X, CAMERA_X + 1),
            .camera_y = (int)word(CAMERA_Y, CAMERA_Y + 1),
            .id = (uint8_t)id,
            .active = true,
            .shared_glide = shared_glide,
        };
    }

    assembling.pieces[assembling.count++] = (Dd2WideSprite){
        .x = (int16_t)x,
        .y = (uint8_t)y,
        .tile = tile,
        .attributes = attributes,
        .actor = (uint8_t)actor,
        .fighter = fighter,
    };
}

void dd2_wide_sprites_grab_piece(unsigned holder, int x, int y, uint8_t tile, uint8_t attributes)
{
    if (!building || assembling.count == SPRITE_CAPACITY || holder >= ENEMY_FIRST ||
        !player_grab(cyc_mod_peek((uint16_t)(ACTOR_STATE + holder)) & 0x7f)) return;
    record_piece(holder, cyc_mod_peek((uint16_t)(OBJECT_ID + holder)), true, x, y, tile, attributes, 0);
}

static int observe_piece(uint16_t pc)
{
    if (!building || assembling.count == SPRITE_CAPACITY ||
        cyc_mod_prg_offset(pc) != 0x1eab4) return 0;

    const unsigned actor = cyc_mod_peek(ACTOR);
    if (actor >= DD2_WIDE_SPRITE_ACTORS || !(cyc_mod_peek(OBJECT_FLAGS + actor) & 0x80)) return 0;
    const unsigned id = cyc_mod_peek(OBJECT_ID + actor);
    const unsigned state = cyc_mod_peek((uint16_t)(ACTOR_STATE + actor)) & 0x7f;
    const CaptureScope capture = capture_actor(actor, id, state);
    if (capture == NO_CAPTURE) return 0;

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
    const int height = (int)word(Y_LO + actor, Y_HI + actor) +
                       (int)word(HEIGHT_LO + actor, HEIGHT_HI + actor);
    const int y = height + 19 + (int8_t)offset - (int)word(CAMERA_Y, CAMERA_Y + 1);
    if (y < 0x48 || y > 0xff) return 0;

    const uint8_t fighter = dd2_character_ninja_projectile(actor) ? DD2_CHARACTER_NINJA :
                            actor < ENEMY_FIRST && player_grab(state) ? dd2_character_selected(actor) : 0;
    record_piece(actor, id, capture == GLIDE_THROUGHOUT, x, 256 - y,
                 cyc_mod_peek((uint16_t)(OAM_PAGE + regs.x + 1)),
                 cyc_mod_peek((uint16_t)(OAM_PAGE + regs.x + 2)), fighter);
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
    if (building || assembling.area != cyc_mod_peek(AREA)) {
        visible.count = 0;
        memset(visible.actors, 0, sizeof(visible.actors));
    } else if (ready) {
        visible = assembling;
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
