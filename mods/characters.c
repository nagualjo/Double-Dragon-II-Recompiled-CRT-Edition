/* Local character selection for USA Rev 1. See docs/character-select.md. */
#include "characters.h"
#include "../src/dd2_wide_sprites.h"
#include "ladder_sprites.h"
#include "story_runtime.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "mod_function_hooks.h"
#include "mod_runtime.h"

#include <stdio.h>
#include <string.h>

#define PLUGIN_ID "dd2.characters"
#define START_ID "dd2.characters.start"
#define DIFFICULTY1_ID "dd2.characters.difficulty1"
#define DIFFICULTY2_ID "dd2.characters.difficulty2"
#define STATE_ID "dd2.characters.state"
#define NINJA_SPEED_ID "dd2.characters.ninja-speed"
#define STAR_GROUND_ID "dd2.characters.star-ground"
#define STAR_OWNER_ID "dd2.characters.star-owner"
#define STAR_AIR_ID "dd2.characters.star-air"
#define STAR_TARGET_ID "dd2.characters.star-target"
#define STAR_VELOCITY_ID "dd2.characters.star-velocity"
#define STAR_AIM_ID "dd2.characters.star-aim"
#define STAR_LEFT_EDGE_ID "dd2.characters.star-left-edge"
#define STRONG_ID "dd2.characters.strong"
#define CONTACT_ID "dd2.characters.contact"
#define IMPACT_ID "dd2.characters.impact"
#define REVERSE_ID "dd2.characters.reverse"
#define BUILD_ID "dd2.characters.build"
#define BUILT_ID "dd2.characters.built"
#define RESUME_ID "dd2.characters.resume"
#define ACTOR_ID "dd2.characters.actor"
#define ANIMATION_ID "dd2.characters.animation"
#define FINISH_ID "dd2.characters.finish"
#define PALETTE_ID "dd2.characters.palette"
#define LINK_ID "dd2.characters.link"
#define DMA_ID "dd2.characters.dma"

enum {
    SAVE_MAGIC = 0x0436, SAVE_MAGIC2 = 0x0437, SAVE_PLAYERS = 0x0438,
    BUILD_TAG = 0x0442, BUILD_START = 0x0443, BUILD_ACTIVE = 0x80, BUILD_STAR = 0x10,
    OAM_PAGE = 0x0200,
    FLAGS = 0x35, CONTINUE_BIT = 0x40, MODE = 0x34, TWO_PLAYERS = 0x80,
    STATE = 0x43, ACTOR = 0x1A, OAM_NEXT = 0x04A7, PRESSED = 0xE0, HELD = 0xE2,
    BUILD_RANGES = 0x043A, DISPLAY_RANGES = 0x043E,
    STAR_BUILD_RANGES = 0x05B3, STAR_DISPLAY_RANGES = 0x05B7, STAR_TARGETS = 0x0462,
    OAM_RANGE_BYTES = 4,
    OBJECT_FLAGS = 0x3C, OBJECT_ID = 0xBF, OBJECT_LINK = 0x044A,
    HIT_FLAGS = 0x4A, POSE_TIME = 0x55, FACING = 0x63, ANIMATION = 0xC7,
    X_LOW = 0x77, X_HIGH = 0x80, CAMERA_X = 0xD0, DIRECTION = 0x030F,
    HEALTH = 0x041E, EQUIPPED = 0x0446,
    FIRST_WEAPON = 4, WEAPON_END = 6, STAR_OBJECT = 0x19, GROUND_STAR = 0x68, AIR_STAR = 0x78,
    WEAPON_CULL_DISTANCE = 0x60,
    NINJA_HIGH_JUMP = 0x0C, NINJA_GROUND_THROW = 0x4D,
    PAD_UP = 0x08, PAD_A = 0x80, PAD_B = 0x40, CPU_ZERO = 0x02, CPU_CARRY = 0x01,
    BOLO = 0x06, BURNOV = 0x07,
    BOLO_THROW = 0x53, BURNOV_GRAB = 0x54, BURNOV_PUNCH = 0x55,
    WALK = 0x01, PUNCH = 0x2D, KICK = 0x33, STRONG = 0x3D, THROW = 0x42, DASH = 0x47
};

typedef struct {
    uint8_t object, chr_bank, animation_count;
    uint8_t punch, kick, special, dash_pose;
} Character;

/* Native object IDs select the original animation data. Player object IDs
 * remain unchanged for controls, collision ownership and lives. */
static const Character characters[DD2_CHARACTER_COUNT] = {
    { 0 },
    { 0x04, 0x44, 27, PUNCH, 0x31, 0x3C, 0 },    /* Linda */
    { 0x09, 0x4C, 20, 0x3E, 0x34, 0x48, 0 },    /* Chin Taimei */
    { 0x0F, 0x56, 35, PUNCH, 0x31, 0, 0 },      /* Ninja has two physical-button specials */
    { 0x06, 0x46, 25, PUNCH, DASH, STRONG, 0x15 }, /* Abobo */
    { 0x07, 0x50, 17, PUNCH, STRONG, DASH, 0x0D }, /* Burnov */
    { 0x0A, 0x54, 38, PUNCH, 0x32, DASH, 0x25 }  /* Right Arm */
};

static bool enabled;
static uint8_t displayed[64], actor_tag, actor_start;
static bool displayed_special;
static bool building, building_star, interrupted;
static uint8_t unfinished[256];
/* Read only from the loaded cartridge, never from a distributed asset. */
static uint8_t cart[0x40000];
static bool cart_ready;
static uint8_t colors[DD2_CHARACTER_COUNT][16];

uint8_t dd2_character_selected(unsigned player)
{
    if (!enabled || player >= 2 || cyc_mod_peek(SAVE_MAGIC) != 0xD2 ||
        cyc_mod_peek(SAVE_MAGIC2) != 0x2D) return 0;
    uint8_t id = cyc_mod_peek((uint16_t)(SAVE_PLAYERS + player));
    return id < DD2_CHARACTER_COUNT ? id : 0;
}

static int start_game(uint16_t pc)
{
    /* At the RTS of player selection, before level select can set bit 6. */
    if (cyc_mod_prg_offset(pc) != 0x1F47C || (cyc_mod_peek(FLAGS) & CONTINUE_BIT)) return 0;
    if (!enabled) {
        dd2_story_start_new_game();
        return 0;
    }
    for (unsigned player = 0; player < 2; ++player) {
        char value[8] = {0};
        const char *key = player ? "player-2" : "player-1";
        unsigned id = 0;
        if (nes_mod_option_value(PLUGIN_ID, "character-select", key, value, sizeof value) &&
            value[0] >= '0' && value[0] < '0' + DD2_CHARACTER_COUNT && value[1] == 0)
            id = (unsigned)(value[0] - '0');
        if (player && !(cyc_mod_peek(MODE) & TWO_PLAYERS)) id = 0;
        cyc_mod_poke((uint16_t)(SAVE_PLAYERS + player), (uint8_t)id);
    }
    cyc_mod_poke(SAVE_MAGIC, 0xD2);
    cyc_mod_poke(SAVE_MAGIC2, 0x2D);
    dd2_story_start_new_game();
    return 0;
}

static int extreme_default(uint16_t pc)
{
    size_t off = cyc_mod_prg_offset(pc);
    if (off != 0x1ED47 && off != 0x1ED68) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.a = 2;
    cyc_mod_set_regs(&r);
    return 0;
}

static int player_state(uint16_t pc)
{
    /* Intercept STY only after the original input logic has ruled out jumps,
     * weapons, grabs and situational moves. Both control schemes reach it. */
    if (cyc_mod_prg_offset(pc) != 0x184AF) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x >= 2) return 0;
    uint8_t id = dd2_character_selected(r.x);
    if (!id || (r.y != PUNCH && r.y != KICK)) return 0;
    const Character *c = &characters[id];
    bool special = (cyc_mod_peek(HELD + r.x) & PAD_UP) != 0;
    if (id == DD2_CHARACTER_NINJA && special && !cyc_mod_peek(EQUIPPED + r.x)) {
        switch (cyc_mod_peek(PRESSED + r.x) & (PAD_A | PAD_B)) {
        case PAD_A:
            r.y = NINJA_GROUND_THROW;
            break;
        case PAD_B:
            r.y = NINJA_HIGH_JUMP;
            /* The original jump moves backward while keeping its combat facing. */
            cyc_mod_poke(DIRECTION + r.x, (cyc_mod_peek(FACING + r.x) & 0x80) ? 0x40 : 0xC0);
            break;
        default:
            return 0;
        }
    } else {
        r.y = special && c->special ? c->special : r.y == PUNCH ? c->punch : c->kick;
    }
    cyc_mod_set_regs(&r);
    return 0;
}

static bool attach_star(unsigned player)
{
    for (unsigned slot = FIRST_WEAPON; slot < WEAPON_END; ++slot) {
        if (cyc_mod_peek(OBJECT_FLAGS + slot) & 0x80) continue;
        cyc_mod_poke(OBJECT_ID + slot, STAR_OBJECT);
        cyc_mod_poke(HIT_FLAGS + slot, 0);
        cyc_mod_poke(OBJECT_FLAGS + slot, 0x82);
        cyc_mod_poke(OBJECT_LINK + player, (uint8_t)(0x80 | slot));
        return true;
    }
    return false;
}

static int star_ground_release(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x92D7) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    /* Native BNE after checking pose $11 and timer $04. If both slots are
     * occupied, let the same branch advance the animation without a shot. */
    if ((r.p & CPU_ZERO) && dd2_character_selected(r.x) == DD2_CHARACTER_NINJA &&
        !attach_star(r.x)) {
        r.p &= (uint8_t)~CPU_ZERO;
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static bool star_slot(unsigned slot)
{
    return slot >= FIRST_WEAPON && slot < WEAPON_END && cyc_mod_peek(OBJECT_ID + slot) == STAR_OBJECT;
}

bool dd2_character_ninja_projectile(unsigned slot)
{
    if (!star_slot(slot) || !(cyc_mod_peek(OBJECT_FLAGS + slot) & 0x80) ||
        dd2_character_selected(cyc_mod_peek(OBJECT_LINK + slot)) != DD2_CHARACTER_NINJA)
        return false;
    unsigned state = cyc_mod_peek(STATE + slot) & 0x7F;
    return state == GROUND_STAR || state == AIR_STAR;
}

static int star_ground_owner(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x92EF) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_selected(r.x) == DD2_CHARACTER_NINJA && star_slot(r.y)) {
        r.a = r.x; /* The ground routine otherwise assigns NPC slot 2. */
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static int star_air_release(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x84CE) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_selected(r.x) == DD2_CHARACTER_NINJA &&
        !cyc_mod_peek(EQUIPPED + r.x) && !(cyc_mod_peek(OBJECT_LINK + r.x) & 0x80) &&
        (cyc_mod_peek(ANIMATION + r.x) & 0x7F) == 0x21 && !cyc_mod_peek(POSE_TIME + r.x))
        attach_star(r.x);
    return 0;
}

static int object_x(unsigned actor)
{
    return cyc_mod_peek(X_LOW + actor) | (cyc_mod_peek(X_HIGH + actor) << 8);
}

static int star_left_edge(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0xA2E3) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (!dd2_character_ninja_projectile(r.x)) return 0;
    int x = (int16_t)object_x(r.x);
    int camera = cyc_mod_peek(CAMERA_X) | (cyc_mod_peek(CAMERA_X + 1) << 8);
    /* The native unsigned right-side check also sees negative world X as a
     * distant right-side coordinate. In that case use its left-side radius. */
    if (x < 0 && camera - x < WEAPON_CULL_DISTANCE) {
        r.p &= (uint8_t)~CPU_CARRY;
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static int star_air_target(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x8510) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_selected(r.x) != DD2_CHARACTER_NINJA || !star_slot(r.y)) return 0;

    /* Native AI supplies an aim index. For a player, pick a living enemy in
     * front within the range of the native eight-bit distance calculation. */
    int x = object_x(r.x);
    int sign = (cyc_mod_peek(FACING + r.x) & 0x80) ? -1 : 1;
    int nearest = 256;
    r.a = r.x;
    for (unsigned enemy = 2; enemy < FIRST_WEAPON; ++enemy) {
        if (!(cyc_mod_peek(OBJECT_FLAGS + enemy) & 0x80) || !cyc_mod_peek(HEALTH + enemy)) continue;
        int distance = sign * (object_x(enemy) - x);
        if (distance <= 0 || distance >= nearest) continue;
        nearest = distance;
        r.a = (uint8_t)enemy;
    }
    /* $0454 has entries only for actors 0–3. Weapon indices there would
     * overwrite the two enemies' AI fields at $0458/$0459. */
    cyc_mod_poke(STAR_TARGETS + r.y - FIRST_WEAPON, r.a);
    cyc_mod_set_regs(&r);
    return 0;
}

static int star_air_velocity(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x853A) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_selected(r.x) == DD2_CHARACTER_NINJA && star_slot(r.y)) {
        if (cyc_mod_peek(STAR_TARGETS + r.y - FIRST_WEAPON) == r.x) {
            /* Empty lane. Retain a meaningful forward throw in either facing. */
            r.a = 6;
            cyc_mod_poke(DIRECTION + r.y, (cyc_mod_peek(FACING + r.x) & 0x80) ? 0xC0 : 0x40);
        } else if (!r.a) {
            r.a = 1;
        }
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static int star_aim(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x9D62) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_ninja_projectile(r.x)) {
        unsigned target = cyc_mod_peek(STAR_TARGETS + r.x - FIRST_WEAPON);
        r.a = (target >= 2 && target < FIRST_WEAPON && (cyc_mod_peek(OBJECT_FLAGS + target) & 0x80) &&
               cyc_mod_peek(HEALTH + target)) ? (uint8_t)target : r.x;
        r.p |= CPU_CARRY; /* A self-comparison must not borrow from X high. */
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static int ninja_walk_speed(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x9E6A) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.a != 4 || dd2_character_selected(r.y) != DD2_CHARACTER_NINJA ||
        (cyc_mod_peek((uint16_t)(STATE + r.y)) & 0x7F) != WALK) return 0;
    /* Use the enemy's running speed for this calculation. Keep $0316 intact
     * so idle deceleration and other actions inherit the original value. */
    r.a = cyc_mod_peek(0x826C); /* Ninja's LDY immediate in the same PRG bank */
    cyc_mod_set_regs(&r);
    return 0;
}

static int strong_animation(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x8F0E) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t id = dd2_character_selected(r.x);
    /* Only entry 8 has the heavy two-pose sequence used by these fighters.
     * Entries 0 and 1 point into instructions in this revision. */
    if (id == DD2_CHARACTER_ABOBO || id == DD2_CHARACTER_BURNOV) {
        r.a = 8;
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static uint8_t attack_pose(const Character *c, unsigned state, uint8_t pose)
{
    if (state == DASH && pose == 0x10 && c->dash_pose) return c->dash_pose;
    return pose;
}

static int contact(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0xB3FA) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    uint8_t id = dd2_character_selected(r.x);
    if (!id) return 0;
    const Character *c = &characters[id];
    unsigned state = cyc_mod_peek((uint16_t)(STATE + r.x)) & 0x7F;
    if (state != c->punch && state != c->kick && (!c->special || state != c->special)) return 0;
    /* Only adapt the current contact lookup. The original player tables
     * still govern movement, taking damage, weapons and aerial abilities. */
    uint8_t pose = attack_pose(c, state, r.a & 0x7F);
    if (pose >= c->animation_count) return 0;
    uint16_t table = (uint16_t)(0xB4D2 + 2 * c->object);
    cyc_mod_poke(0x29, cyc_mod_peek(table));
    cyc_mod_poke(0x2A, cyc_mod_peek((uint16_t)(table + 1)));
    r.a = pose;
    cyc_mod_set_regs(&r);
    return 0;
}

static int impact(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0xAE27) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    /* Strong punch has null hit-result pointers for both human slots.
     * Use the game's knockdown response without changing the attacker ID. */
    if (r.a == STRONG && dd2_character_selected(r.x)) {
        r.a = DASH;
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static int begin_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) == 0x1E7A2) {
        building = dd2_character_selected(0) || dd2_character_selected(1);
        if (building) {
            for (unsigned i = 0; i < OAM_RANGE_BYTES; ++i) {
                cyc_mod_poke(BUILD_RANGES + i, 0);
                cyc_mod_poke(STAR_BUILD_RANGES + i, 0);
            }
            cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE);
            cyc_mod_poke(BUILD_START, 0);
        }
        actor_tag = 0;
        building_star = false;
    }
    return 0;
}

static int sprites_built(uint16_t pc)
{
    if (building && cyc_mod_prg_offset(pc) == 0x1E867) {
        building = false;
        cyc_mod_poke(BUILD_TAG, 0);
        cyc_mod_poke(BUILD_START, 0);
    }
    return 0;
}

/* $06 in a player animation references a second object. During a hold,
 * the engine hides that object's own animation ($7F). Its tiles must keep
 * the scene's CHR and palette, outside the selected fighter's slot range.
 * Read the original player bank even if Chin has switched the live bank. */
static const uint8_t *player_data(const uint8_t *word, size_t bytes)
{
    size_t addr = word[0] | (unsigned)word[1] << 8;
    if (addr < 0x8000 || addr + bytes > 0xC000) return NULL;
    return cart + 0xC000 + (addr - 0x8000);
}

static const uint8_t *linked_sprite(unsigned actor, unsigned anim, unsigned object, bool first)
{
    if (anim >= 0x60 || object > 0x1C) return NULL;
    const uint8_t *table = player_data(cart + 0xC000 + 2 * actor, 2 * anim + 2);
    if (!table) return NULL;
    const uint8_t *p = player_data(table + 2 * anim, 1);
    const uint8_t *end = cart + 0x10000;
    if (!p || (*p == 6) != first) return NULL;

    /* Walk only top-level commands. $05 points at a body fragment. */
    while (end - p >= 3) {
        unsigned step;
        switch (*p) {
        case 1: step = 7; break;
        case 2: step = 8; break;
        case 3:
        case 4: step = 4 + p[2]; break;
        case 5: step = 3; break;
        case 6: {
            unsigned index = cart[0x1E9A7 + object];
            unsigned offset = 2 + 2 * index;
            if (offset + 2 > p[1] || end - p < p[1]) return NULL;
            return player_data(p + offset, 9);
        }
        default: return NULL;
        }
        if (end - p < step) return NULL;
        p += step;
    }
    return NULL;
}

static int sprite_position(unsigned lo, unsigned hi)
{
    return cyc_mod_peek((uint16_t)lo) | cyc_mod_peek((uint16_t)hi) << 8;
}

typedef struct { int8_t x, y; } SpriteOffset;

/* Screen-space corrections measured from the grip pixel of the native
 * attachment to the hand of each fighter, in the right-facing reach pose.
 * Only the drawing moves. The second object keeps its collision position. */
static SpriteOffset linked_offset(uint8_t fighter, uint8_t state, uint8_t pose)
{
    static const SpriteOffset baton[DD2_CHARACTER_COUNT] = {
        { 0, 0 }, { 13, -10 }, { 10, -8 }, { 12, -10 },
        { 21, -12 }, { 20, -15 }, { 17, -14 }
    };
    static const SpriteOffset hold[DD2_CHARACTER_COUNT] = {
        { 0, 0 }, { 5, -9 }, { 1, -5 }, { 4, -9 },
        { 12, -11 }, { 11, -13 }, { 8, -12 }
    };
    if (state == 0x43 && pose == 0x13) return baton[fighter];
    if ((state == 0x4E && pose == 0x23) || (state == 0x57 && pose == 0x24))
        return hold[fighter];
    return (SpriteOffset){ 0, 0 };
}

static void draw_linked_sprite(unsigned actor, bool first)
{
    uint8_t link = cyc_mod_peek((uint16_t)(0x044A + actor));
    if (!cart_ready || link < 0x82 || link > 0x86) return;
    uint8_t object = cyc_mod_peek((uint16_t)(0xBF + (link & 0x7F)));
    uint8_t anim = cyc_mod_peek((uint16_t)(0xC7 + actor));
    const uint8_t *p = linked_sprite(actor, anim & 0x7F, object, first);
    if (!p || (p[0] != 1 && p[0] != 2)) return;
    unsigned count = p[1], uniform = p[0] == 1;
    const uint8_t *attrs = uniform ? p + 2 : player_data(p + 2, count);
    const uint8_t *tiles = player_data(p + 4 - uniform, count);
    const uint8_t *xy = player_data(p + 6 - uniform, 2 * count);
    if (!attrs || !tiles || !xy) return;

    /* Same origin, clipping and mirroring as $EA7B. Preserve slot zero
     * as the end marker and never wrap the OAM cursor. */
    int x = sprite_position(0x77 + actor, 0x80 + actor) - sprite_position(0xD0, 0xD1) - 4;
    int y = sprite_position(0x92 + actor, 0x9B + actor) + sprite_position(0xAD + actor, 0xB6 + actor)
          - sprite_position(0xD2, 0xD3) + 19;
    bool flip = (anim & 0x80) != 0;
    SpriteOffset grip = linked_offset(actor_tag, cyc_mod_peek((uint16_t)(STATE + actor)) & 0x7F,
                                      anim & 0x7F);
    x += flip ? grip.x : -grip.x;
    y -= grip.y;
    uint8_t next = cyc_mod_peek(OAM_NEXT);
    for (unsigned i = 0; i < count && next >= 4; ++i) {
        int dx = (int8_t)xy[2 * i];
        int sx = x + (flip ? -dx : dx);
        int sy = y + (int8_t)xy[2 * i + 1];
        if (sy < 0x48 || sy > 255) continue;
        const uint8_t attributes = attrs[uniform ? 0 : i] ^ (flip ? 0x40 : 0);
        /* Share the held opponent's scene tiles before the NES discards X. */
        if (link < 0x84)
            dd2_wide_sprites_grab_piece(actor, sx, 256 - sy, tiles[i], attributes);
        if (sx < 0 || sx > 255) continue;
        cyc_mod_poke(OAM_PAGE + next, (uint8_t)(255 - sy));
        cyc_mod_poke(OAM_PAGE + next + 1, tiles[i]);
        cyc_mod_poke(OAM_PAGE + next + 2, attributes);
        cyc_mod_poke(OAM_PAGE + next + 3, (uint8_t)sx);
        next -= 4;
    }
    cyc_mod_poke(OAM_NEXT, next);
}

/* Chin borrows the live player's ladder geometry and CHR. Keep the
 * other prototype poses on their own drawing path. */
static bool chin_stock_ladder(unsigned actor)
{
    if (actor_tag != DD2_CHARACTER_CHIN || actor >= 2) return false;
    unsigned state = cyc_mod_peek((uint16_t)(STATE + actor)) & 0x7F;
    unsigned pose = cyc_mod_peek((uint16_t)(0xC7 + actor)) & 0x7F;
    return state >= 3 && state <= 5 && (pose == 3 || pose == 4);
}

static int actor_sprite(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E81B) return 0;
    unsigned actor = cyc_mod_peek(ACTOR);
    actor_tag = actor < 2 ? dd2_character_selected(actor) : 0;
    building_star = dd2_character_ninja_projectile(actor);
    if (building_star) {
        /* The cartridge still projects object $19. Only its finished OAM
         * pieces take the Ninja's graphics and palette in the host. */
        actor_start = cyc_mod_peek(OAM_NEXT);
        cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE | BUILD_STAR);
        cyc_mod_poke(BUILD_START, actor_start);
    }
    if (actor_tag) {
        CycModRegs r;
        cyc_mod_regs(&r);
        if (r.a == actor) {
            bool native_ladder = chin_stock_ladder(actor);
            if (!native_ladder) draw_linked_sprite(actor, true);
            actor_start = cyc_mod_peek(OAM_NEXT);
            cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE | actor_tag);
            cyc_mod_poke(BUILD_START, actor_start);
            if (!native_ladder) {
                r.a = characters[actor_tag].object;
                cyc_mod_set_regs(&r);
            }
        } else actor_tag = 0;
    }
    return 0;
}

/* The Lee brothers' weapon and grapple indices are outside the enemy
 * animation tables. Use a wind-up, a reach and a follow-through from
 * the selected fighter. This is presentation only, never hit geometry. */
static uint8_t interaction_pose(uint8_t id, unsigned state, uint8_t raw)
{
    uint8_t ready = id == DD2_CHARACTER_CHIN ? 0x0F : 0x0E;
    uint8_t reach = id == DD2_CHARACTER_CHIN ? 0x0E : 0x0D;
    uint8_t finish = id == DD2_CHARACTER_CHIN ? 0x0D : 0x0F;
    static const uint8_t strike[DD2_CHARACTER_COUNT] = {
        0, 0x15, 0x10, 0x10, 0x15, 0x0E, 0x11
    };
    switch (state) {
    case 0x42: /* throw */
    case 0x43: /* baton */
    case 0x45: /* chain */
        if (raw == 0x10 || raw == 0x12) return ready;
        if (raw == 0x13 || raw == 0x5E) return reach;
        return finish;
    case 0x4E: /* grab */
    case 0x57: /* hold */
        return reach;
    case 0x4F: /* knee */
    case 0x51: /* upper kick */
        return strike[id];
    case 0x50: /* throw the target */
        return raw == 0x26 ? ready : raw == 0x27 ? reach : finish;
    case 0x52: /* elbow */
        return raw == 0x2D ? ready : finish;
    default:
        return state >= 0x2D && state <= 0x45 ? finish : 2;
    }
}

/* A holder draws the stock player as a linked piece while the victim's
 * animation is hidden. Redirect only live links to a selected player. */
static bool holds_special(unsigned holder, unsigned victim)
{
    if (holder < 2 || holder >= 4 || victim >= 2 ||
        !(cyc_mod_peek((uint16_t)(OBJECT_FLAGS + holder)) & 0x80) ||
        cyc_mod_peek((uint16_t)(OBJECT_LINK + holder)) != (0x80 | victim) ||
        (cyc_mod_peek((uint16_t)(STATE + victim)) & 0x7F) != 0x7F) return false;
    unsigned selected = dd2_character_selected(victim);
    unsigned state = cyc_mod_peek((uint16_t)(STATE + holder)) & 0x7F;
    unsigned object = cyc_mod_peek((uint16_t)(OBJECT_ID + holder));
    if (object == BOLO && state == BOLO_THROW &&
        victim == 0 && selected == DD2_CHARACTER_ABOBO) return true;
    return object == BURNOV && (state == BURNOV_GRAB || state == BURNOV_PUNCH) &&
           selected && (cyc_mod_peek((uint16_t)(0xC7 + victim)) & 0x7F) == 0x7F;
}

static unsigned special_holder(unsigned victim)
{
    if (holds_special(2, victim)) return 2;
    if (holds_special(3, victim)) return 3;
    return 0;
}

static int animation(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E847 || !actor_tag) return 0;
    const Character *c = &characters[actor_tag];
    CycModRegs r;
    cyc_mod_regs(&r);
    unsigned a = r.a & 0x7F;
    unsigned actor = cyc_mod_peek(ACTOR);
    if (chin_stock_ladder(actor)) return 0;
    unsigned holder = special_holder(actor);
    if (holder) {
        unsigned anim = cyc_mod_peek((uint16_t)(0xC7 + holder));
        bool bolo = cyc_mod_peek((uint16_t)(OBJECT_ID + holder)) == BOLO;
        /* Bolo lifts the victim using Abobo's own recoil and airborne poses. */
        unsigned pose = bolo && (anim & 0x7F) != 3 ? 0x0B : 7;
        r.a = (uint8_t)(((anim & 0x80) ^ 0x80) | pose);
        cyc_mod_set_regs(&r);
        return 0;
    }
    if (a == 0x7F) return 0;
    unsigned state = cyc_mod_peek((uint16_t)(STATE + actor)) & 0x7F;
    uint8_t pose = attack_pose(c, state, (uint8_t)a);
    bool native_ninja_move = actor_tag == DD2_CHARACTER_NINJA &&
                            (state == NINJA_GROUND_THROW || state == NINJA_HIGH_JUMP);
    if (actor_tag == DD2_CHARACTER_NINJA && pose <= 2) {
        /* The player's walk cycles 00, 01, 02, 01. Ninja's 02 is upright. */
        if (state == WALK && pose == 2) pose = 0;
        else if (state == 0) pose = 2;
    }
    if (state == 0x39 && a >= 0x1F && a <= 0x22) {
        static const uint8_t reach[DD2_CHARACTER_COUNT] = {
            0, 0x15, 0x10, 0x10, 0x15, 0x0D, 0x11
        };
        /* Alternate the tucked jump and the extended attack on each
         * side. $1B holds the sprite flip, separate from combat facing. */
        unsigned phase = a - 0x1F;
        pose = (phase & 1) ? reach[actor_tag] : 6;
        if (phase >= 2) cyc_mod_poke(0x1B, cyc_mod_peek(0x1B) ^ 0x40);
    } else if (state == 0x5C || state == THROW) {
        /* Throws use player-only animation indices. Select complete native
         * poses for each fighter while leaving the projectile timing intact. */
        static const uint8_t throws[DD2_CHARACTER_COUNT][3] = {
            { 0, 0, 0 }, { 0x0E, 0x0D, 0x0C }, { 0x0F, 0x0E, 0x0D },
            { 0x0E, 0x0D, 0x0C }, { 0x0C, 0x0D, 0x0F },
            { 0x0C, 0x0D, 0x0F }, { 0x0E, 0x0D, 0x0C }
        };
        if (a == 0x10 || a == 0x12) pose = throws[actor_tag][0];
        else if (a == 0x11 || a == 0x13) pose = throws[actor_tag][1];
        else if (a == 0x14) pose = throws[actor_tag][2];
        else if (a >= 0x0C) pose = interaction_pose(actor_tag, state, (uint8_t)a);
    } else if (!native_ninja_move && state != c->punch && state != c->kick &&
               (!c->special || state != c->special) && pose >= 0x0C) {
        /* Other player-only moves still need a valid native pose. */
        pose = interaction_pose(actor_tag, state, pose);
    }
    uint16_t table = cyc_mod_peek(0x2B) | (uint16_t)cyc_mod_peek(0x2C) << 8;
    uint16_t p = (uint16_t)(table + pose * 2);
    if (pose >= c->animation_count || !(cyc_mod_peek(p) | cyc_mod_peek((uint16_t)(p + 1))))
        pose = 2;
    if (pose != a) {
        r.a = (uint8_t)((r.a & 0x80) | pose);
        cyc_mod_set_regs(&r);
    }
    return 0;
}

static bool held_impact(unsigned animation)
{
    animation &= 0x7F;
    return animation == 4 || animation == 0x10;
}

/* The native linked victim is positioned relative to the holder, while
 * the hidden player's world origin remains at the collision point. Move
 * only this actor's OAM pieces to the hand. Combat coordinates stay intact. */
static void position_held_actor(unsigned actor, uint8_t end)
{
    unsigned holder = special_holder(actor);
    if (!holder || end >= actor_start) return;
    int hx = sprite_position(0x77 + holder, 0x80 + holder);
    int vx = sprite_position(0x77 + actor, 0x80 + actor);
    int hy = sprite_position(0x92 + holder, 0x9B + holder) +
             sprite_position(0xAD + holder, 0xB6 + holder);
    int vy = sprite_position(0x92 + actor, 0x9B + actor) +
             sprite_position(0xAD + actor, 0xB6 + actor);
    /* Align the victim's near shoulder with the closed hand. */
    static const int reach_by_character[DD2_CHARACTER_COUNT] = { 0, 16, 16, 16, 17, 17, 16 };
    int reach = reach_by_character[actor_tag];
    unsigned animation_id = cyc_mod_peek((uint16_t)(0xC7 + holder));
    int lift = 16;
    if (cyc_mod_peek((uint16_t)(OBJECT_ID + holder)) == BOLO) {
        bool lifting = (animation_id & 0x7F) != 3;
        reach = lifting ? -1 : 19;
        lift = lifting ? 34 : 6;
    } else if (actor_tag == DD2_CHARACTER_ABOBO && held_impact(animation_id)) {
        /* Recoil away from Burnov's striking glove while staying in reach. */
        reach += 4;
    }
    bool right = (animation_id & 0x80) != 0;
    int dx = hx - vx + (right ? reach : -reach);
    int dy = vy - hy - lift;
    for (unsigned i = (unsigned)end + 4; i <= actor_start; i += 4) {
        int x = cyc_mod_peek((uint16_t)(OAM_PAGE + i + 3)) + dx;
        int y = cyc_mod_peek((uint16_t)(OAM_PAGE + i)) + dy;
        if (x < 0 || x > 255 || y < 0 || y >= 239) {
            cyc_mod_poke((uint16_t)(OAM_PAGE + i), 0xF8);
        } else {
            cyc_mod_poke((uint16_t)(OAM_PAGE + i), (uint8_t)y);
            cyc_mod_poke((uint16_t)(OAM_PAGE + i + 3), (uint8_t)x);
        }
    }
}

/* Saved range flags identify the authored poses after DMA and state loads.
 * OAM attribute bits 2-4 are cleared by the PPU. */
enum {
    POSE_LADDER = 0x80, POSE_HELD = 0x40,
    POSE_CHIN_LADDER = POSE_LADDER | POSE_HELD,
    RANGE_MASK = 0x3F
};

static uint8_t draw_special_pose(unsigned actor, uint8_t end)
{
    unsigned state = cyc_mod_peek((uint16_t)(STATE + actor)) & 0x7F;
    unsigned phase = cyc_mod_peek((uint16_t)(0xC7 + actor)) & 0x7F;
    unsigned holder = special_holder(actor);
    uint8_t kind;
    bool mirror = false;
    const uint8_t (*tiles)[32];
    unsigned rows = 6, tile_base = 0;
    if (holder) {
        if (cyc_mod_peek((uint16_t)(OBJECT_ID + holder)) != BURNOV) return 0;
        kind = POSE_HELD;
        uint8_t animation_id = cyc_mod_peek((uint16_t)(0xC7 + holder));
        phase = held_impact(animation_id);
        mirror = (animation_id & 0x80) != 0;
        tiles = held_tiles[actor_tag];
    } else if (state >= 3 && state <= 5 && (phase == 3 || phase == 4)) {
        /* Linda and Right Arm already have both climbing frames in their
         * native object tables. Keep the pieces emitted by the game. */
        if (actor_tag == DD2_CHARACTER_LINDA || actor_tag == DD2_CHARACTER_RIGHT_ARM)
            return 0;
        kind = POSE_LADDER;
        phase -= 3;
        tiles = ladder_tiles[actor_tag];
        if (actor_tag == DD2_CHARACTER_ABOBO) {
            tiles = abobo_tall_ladder_tiles;
            rows = ABOBO_LADDER_ROWS;
            tile_base = ABOBO_LADDER_BASE;
        }
    } else return 0;
    if (end >= actor_start) return 0;

    unsigned tiles_per_phase = rows * 4;
    unsigned first_tile = phase * tiles_per_phase;
    unsigned needed = 0;
    for (unsigned tile = first_tile; tile < first_tile + tiles_per_phase; ++tile) {
        for (unsigned b = 0; b < 32; ++b) {
            if (tiles[tile][b]) { ++needed; break; }
        }
    }
    /* Keep the complete native pose if the list cannot hold every tile. */
    if (needed > actor_start / 4) return 0;
    for (unsigned i = (unsigned)end + 4; i <= actor_start; i += 4)
        cyc_mod_poke((uint16_t)(OAM_PAGE + i), 0xF8);

    int x = sprite_position(0x77 + actor, 0x80 + actor) -
            sprite_position(0xD0, 0xD1) - 16;
    int y = 255 - (sprite_position(0x92 + actor, 0x9B + actor) +
                   sprite_position(0xAD + actor, 0xB6 + actor) -
                   sprite_position(0xD2, 0xD3) + 19) - 33;
    /* Ninja's edited sheets include four transparent rows above the
     * original player's head. Anchor the canvas at -40 from native Y. */
    if (kind == POSE_LADDER && actor_tag == DD2_CHARACTER_NINJA) y -= 7;
    /* The extra row in Abobo's canvas is above the old artwork. */
    y -= (int)(rows - 6) * 8;
    uint8_t next = actor_start;
    for (unsigned row = 0; row < rows; ++row) {
        for (unsigned col = 0; col < 4; ++col) {
            unsigned tile = first_tile + row * 4 + col;
            bool visible = false;
            for (unsigned b = 0; b < 32; ++b)
                if (tiles[tile][b]) { visible = true; break; }
            int sx = x + (int)(mirror ? 3 - col : col) * 8, sy = y + (int)row * 8;
            if (!visible || sx < 0 || sx > 255 || sy < 0 || sy >= 239) continue;
            cyc_mod_poke((uint16_t)(OAM_PAGE + next), (uint8_t)sy);
            cyc_mod_poke((uint16_t)(OAM_PAGE + next + 1), (uint8_t)(tile_base + tile));
            cyc_mod_poke((uint16_t)(OAM_PAGE + next + 2), mirror ? 0x40 : 0);
            cyc_mod_poke((uint16_t)(OAM_PAGE + next + 3), (uint8_t)sx);
            next -= 4;
        }
    }
    cyc_mod_poke(OAM_NEXT, next);
    return kind;
}

static int finish_actor(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E85F || (!actor_tag && !building_star)) return 0;
    uint8_t end = cyc_mod_peek(OAM_NEXT);
    unsigned actor = cyc_mod_peek(ACTOR);
    uint8_t pose_kind = 0;
    if (actor < 2) {
        pose_kind = chin_stock_ladder(actor) ? POSE_CHIN_LADDER : draw_special_pose(actor, end);
        end = cyc_mod_peek(OAM_NEXT);
        position_held_actor(actor, end);
    }
    if (end < actor_start && (actor < 2 || building_star)) {
        uint16_t range = actor < 2 ? BUILD_RANGES + 2 * actor : STAR_BUILD_RANGES + 2 * (actor - FIRST_WEAPON);
        cyc_mod_poke(range, (uint8_t)((end / 4 + 1) | pose_kind));
        cyc_mod_poke((uint16_t)(range + 1), (uint8_t)(actor_start / 4 + 1));
    }
    if (actor < 2 && pose_kind != POSE_CHIN_LADDER) draw_linked_sprite(actor, false);
    cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE);
    actor_tag = 0;
    building_star = false;
    return 0;
}

static int palette(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E9A3 || !actor_tag ||
        chin_stock_ladder(cyc_mod_peek(ACTOR))) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.a = cyc_mod_peek((uint16_t)(0xE9A7 + characters[actor_tag].object));
    cyc_mod_set_regs(&r);
    return 0;
}

/* The selected NPC's $06 table can be shorter than the player's list
 * of weapons. Suppress that lookup, using the native "no link" selector.
 * The player's own secondary pieces are emitted separately above. */
static int skip_npc_link(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E938) return 0;
    unsigned holder = cyc_mod_peek(ACTOR);
    if (!actor_tag && !holds_special(holder, 0) && !holds_special(holder, 1))
        return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.a = 0xFF;
    cyc_mod_set_regs(&r);
    return 0;
}

static void reverse_range(uint16_t p)
{
    uint8_t raw = cyc_mod_peek(p), lo = raw & RANGE_MASK, hi = cyc_mod_peek((uint16_t)(p + 1));
    if (lo >= hi || hi > 64) return;
    cyc_mod_poke(p, (uint8_t)((64 - hi) | (raw & (POSE_LADDER | POSE_HELD))));
    cyc_mod_poke((uint16_t)(p + 1), (uint8_t)(64 - lo));
}

static int reverse_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1D0E2 || interrupted) return 0;
    for (unsigned player = 0; player < 2; ++player) {
        if (dd2_character_selected(player)) reverse_range(BUILD_RANGES + 2 * player);
        reverse_range(STAR_BUILD_RANGES + 2 * player);
    }
    return 0;
}

static bool load_character_palettes(void)
{
    if (cyc_mod_copy_cart_payload(cart, sizeof cart) != sizeof cart) return false;
    for (unsigned id = 1; id < DD2_CHARACTER_COUNT; ++id) {
        /* The spawn table maps each object to a palette set. */
        unsigned set = cart[0x19430 + characters[id].object];
        unsigned p = 0x1E360 + set * 2;
        unsigned address = cart[p] | (unsigned)cart[p + 1] << 8;
        if (address < 0xE000 || address > 0xFFF0) return false;
        memcpy(colors[id], cart + 0x10000 + address, sizeof colors[id]);
    }
    /* Preserve all four native groups, including secondary colours used
     * only by individual poses (e.g. the sole of Abobo's raised foot). */
    return true;
}

static void display_range(uint16_t p, uint8_t id)
{
    unsigned raw = cyc_mod_peek(p), lo = raw & RANGE_MASK, hi = cyc_mod_peek((uint16_t)(p + 1));
    if (lo >= hi || hi > 64) return;
    memset(displayed + lo, id | (raw & (POSE_LADDER | POSE_HELD)), hi - lo);
    displayed_special = true;
}

/* Retain the half-open slot ranges in save states. Never infer an actor's
 * identity from screen positions, tile numbers or overlap with another. */
void dd2_character_restore_sprites(void)
{
    /* A frame boundary can fall inside an actor, before the next NMI.
     * Save the unfinished actor independently of the last published list. */
    uint8_t mark = cyc_mod_peek(BUILD_TAG);
    building = (mark & BUILD_ACTIVE) && (dd2_character_selected(0) || dd2_character_selected(1));
    building_star = building && (mark & BUILD_STAR);
    actor_tag = building && !building_star ? mark & 0x7F : 0;
    if (actor_tag >= DD2_CHARACTER_COUNT) actor_tag = 0;
    actor_start = actor_tag || building_star ? cyc_mod_peek(BUILD_START) : 0;
    interrupted = false;
    memset(displayed, 0, sizeof displayed);
    displayed_special = false;
    bool ninja = false;
    for (unsigned player = 0; player < 2; ++player) {
        uint8_t id = dd2_character_selected(player);
        if (!id) continue;
        display_range(DISPLAY_RANGES + 2 * player, id);
        ninja |= id == DD2_CHARACTER_NINJA;
    }
    if (ninja)
        for (unsigned slot = FIRST_WEAPON; slot < WEAPON_END; ++slot)
            display_range(STAR_DISPLAY_RANGES + 2 * (slot - FIRST_WEAPON), DD2_CHARACTER_NINJA);
    if ((displayed_special || ninja) && !cart_ready) cart_ready = load_character_palettes();
}

static int dma(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1FE59) return 0;
    /* A large 2P list can still be under construction when NMI fires.
     * Let the original DMA and blink routine run on the last complete
     * frame. Neither a half-written actor nor a reversal of the scratch
     * page belongs in the next visible frame. Keep the original clocks. */
    if (building) {
        if (!interrupted) {
            const uint8_t *visible = cyc_render_oam();
            for (uint16_t i = 0; i < sizeof unfinished; ++i) {
                unfinished[i] = cyc_mod_peek(OAM_PAGE + i);
                cyc_mod_poke(OAM_PAGE + i, visible[i]);
            }
            interrupted = true;
        }
        return 0;
    }
    if (dd2_character_selected(0) || dd2_character_selected(1))
        for (unsigned i = 0; i < OAM_RANGE_BYTES; ++i) {
            cyc_mod_poke(DISPLAY_RANGES + i, cyc_mod_peek(BUILD_RANGES + i));
            cyc_mod_poke(STAR_DISPLAY_RANGES + i, cyc_mod_peek(STAR_BUILD_RANGES + i));
        }
    dd2_character_restore_sprites();
    return 0;
}

static int resume_sprites(uint16_t pc)
{
    if (interrupted && cyc_mod_prg_offset(pc) == 0x1EC21) {
        for (uint16_t i = 0; i < sizeof unfinished; ++i)
            cyc_mod_poke(OAM_PAGE + i, unfinished[i]);
        interrupted = false;
    }
    return 0;
}

bool dd2_character_has_sprites(void) { return enabled && displayed_special && cart_ready; }

static const uint8_t *custom_tile(uint8_t tag, unsigned tile)
{
    unsigned id = tag & 0x0F;
    if (id == DD2_CHARACTER_ABOBO && (tag & POSE_CHIN_LADDER) == POSE_LADDER &&
        tile >= ABOBO_LADDER_BASE && tile < ABOBO_LADDER_BASE + 2 * 4 * ABOBO_LADDER_ROWS)
        return abobo_tall_ladder_tiles[tile - ABOBO_LADDER_BASE];
    if (tile >= 48) return NULL;
    if (tag & POSE_HELD) return held_tiles[id][tile];
    if (tag & POSE_LADDER) return ladder_tiles[id][tile];
    return NULL;
}

static bool is_chin_ladder(uint8_t tag)
{
    return (tag & RANGE_MASK) == DD2_CHARACTER_CHIN &&
           (tag & POSE_CHIN_LADDER) == POSE_CHIN_LADDER;
}

static unsigned tile_index(const uint8_t *row, unsigned column)
{
    return (row[column / 2] >> (4 * (1 - (column & 1)))) & 15;
}

uint8_t dd2_character_bank_byte(unsigned fighter, uint16_t pattern)
{
    if (!cart_ready || fighter == 0 || fighter >= DD2_CHARACTER_COUNT) return cyc_render_chr(pattern);
    const size_t offset = 0x20000u + (size_t)characters[fighter].chr_bank * 1024u + (pattern & 0x07FFu);
    return cart[offset];
}

uint32_t dd2_character_palette_color(unsigned fighter, unsigned index)
{
    index &= 0x0Fu;
    if (!cart_ready || fighter == 0 || fighter >= DD2_CHARACTER_COUNT)
        return cyc_render_color(16 + (int)index);
    return cyc_render_color_value(colors[fighter][index]);
}

uint8_t dd2_character_sprite_byte(unsigned slot, uint16_t pattern)
{
    uint8_t tag = slot < 64 && dd2_character_has_sprites() ? displayed[slot] : 0;
    uint8_t id = tag & 0x0F;
    if (!id || is_chin_ladder(tag)) return cyc_render_chr(pattern);
    if (tag & (POSE_LADDER | POSE_HELD)) {
        const uint8_t *tile = custom_tile(tag, cyc_render_oam()[slot * 4 + 1]);
        if (tile) {
            /* For custom art the two pattern bytes serve as an opacity mask.
             * Look up the original palette index separately during colouring. */
            if (pattern & 8) return 0;
            const uint8_t *row = tile + (pattern & 7) * 4;
            uint8_t mask = 0;
            for (unsigned x = 0; x < 8; ++x)
                if (tile_index(row, x)) mask |= (uint8_t)(0x80 >> x);
            return mask;
        }
    }
    return dd2_character_bank_byte(id, pattern);
}

uint32_t dd2_character_color(unsigned slot, unsigned palette, unsigned value,
                             unsigned row, unsigned column)
{
    uint8_t tag = slot < 64 && dd2_character_has_sprites() ? displayed[slot] : 0;
    uint8_t id = tag & 0x0F;
    unsigned index = (palette & 3u) * 4u + (value & 3u);
    if (is_chin_ladder(tag)) {
        unsigned tile = cyc_render_oam()[slot * 4 + 1];
        /* Both players use the same climbing pieces with different OAM
         * palettes. Match the material by piece so skin cannot tint the suit. */
        static const uint8_t boots[] = { 0, 1, 1, 10 };
        switch (tile) {
        case 0x37: case 0x3B: case 0x6C: case 0x7C: /* jacket and trousers */
            index = 12 + (value & 3u);
            break;
        case 0x43:
            index = boots[value & 3u];
            break;
        default: /* head, hands and arms */
            index = value & 3u;
            break;
        }
        return cyc_render_color_value(colors[id][index]);
    }
    if (id) {
        if (tag & (POSE_LADDER | POSE_HELD)) {
            const uint8_t *tile = custom_tile(tag, cyc_render_oam()[slot * 4 + 1]);
            if (tile) index = tile_index(tile + (row & 7) * 4, column & 7);
        }
        return dd2_character_palette_color(id, index);
    }
    return cyc_render_color(16 + (int)index);
}

void dd2_character_story_start_enabled(bool on)
{
    nes_mod_set_function_hook_enabled(START_ID, enabled || on);
}

static void hooks(int on)
{
    const char *ids[] = { START_ID, DIFFICULTY1_ID, DIFFICULTY2_ID, STATE_ID, NINJA_SPEED_ID,
        STAR_GROUND_ID, STAR_OWNER_ID, STAR_AIR_ID, STAR_TARGET_ID, STAR_VELOCITY_ID, STAR_AIM_ID, STAR_LEFT_EDGE_ID,
        BUILD_ID, BUILT_ID, RESUME_ID,
        STRONG_ID, CONTACT_ID, IMPACT_ID, REVERSE_ID,
        ACTOR_ID, ANIMATION_ID, FINISH_ID, PALETTE_ID, LINK_ID, DMA_ID };
    for (unsigned i = 0; i < sizeof ids / sizeof ids[0]; ++i)
        nes_mod_set_function_hook_enabled(ids[i], on);
}

static void reset_characters(void)
{
    building = building_star = interrupted = false;
    enabled = displayed_special = false;
    actor_tag = actor_start = 0;
    cart_ready = false;
    memset(displayed, 0, sizeof displayed);
    hooks(0);
}

static void enable_characters(void)
{
    enabled = true;
    hooks(1);
    dd2_story_enable_character_routes();
}

NES_MOD_CONSTRUCTOR(register_dd2_characters)
{
    if (!nes_mod_register_function_entry_plugin(START_ID, 0xF47C, start_game) ||
        !nes_mod_register_function_entry_plugin(DIFFICULTY1_ID, 0xED47, extreme_default) ||
        !nes_mod_register_function_entry_plugin(DIFFICULTY2_ID, 0xED68, extreme_default) ||
        !nes_mod_register_function_entry_plugin(STATE_ID, 0x84AF, player_state) ||
        !nes_mod_register_function_entry_plugin(NINJA_SPEED_ID, 0x9E6A, ninja_walk_speed) ||
        !nes_mod_register_function_entry_plugin(STAR_GROUND_ID, 0x92D7, star_ground_release) ||
        !nes_mod_register_function_entry_plugin(STAR_OWNER_ID, 0x92EF, star_ground_owner) ||
        !nes_mod_register_function_entry_plugin(STAR_AIR_ID, 0x84CE, star_air_release) ||
        !nes_mod_register_function_entry_plugin(STAR_TARGET_ID, 0x8510, star_air_target) ||
        !nes_mod_register_function_entry_plugin(STAR_VELOCITY_ID, 0x853A, star_air_velocity) ||
        !nes_mod_register_function_entry_plugin(STAR_AIM_ID, 0x9D62, star_aim) ||
        !nes_mod_register_function_entry_plugin(STAR_LEFT_EDGE_ID, 0xA2E3, star_left_edge) ||
        !nes_mod_register_function_entry_plugin(STRONG_ID, 0x8F0E, strong_animation) ||
        !nes_mod_register_function_entry_plugin(CONTACT_ID, 0xB3FA, contact) ||
        !nes_mod_register_function_entry_plugin(IMPACT_ID, 0xAE27, impact) ||
        !nes_mod_register_function_entry_plugin(REVERSE_ID, 0xD0E2, reverse_sprites) ||
        !nes_mod_register_function_entry_plugin(BUILD_ID, 0xE7A2, begin_sprites) ||
        !nes_mod_register_function_entry_plugin(BUILT_ID, 0xE867, sprites_built) ||
        !nes_mod_register_function_entry_plugin(RESUME_ID, 0xEC21, resume_sprites) ||
        !nes_mod_register_function_entry_plugin(ACTOR_ID, 0xE81B, actor_sprite) ||
        !nes_mod_register_function_entry_plugin(ANIMATION_ID, 0xE847, animation) ||
        !nes_mod_register_function_entry_plugin(FINISH_ID, 0xE85F, finish_actor) ||
        !nes_mod_register_function_entry_plugin(PALETTE_ID, 0xE9A3, palette) ||
        !nes_mod_register_function_entry_plugin(LINK_ID, 0xE938, skip_npc_link) ||
        !nes_mod_register_function_entry_plugin(DMA_ID, 0xFE59, dma) ||
        !nes_mod_register_reset_callback(reset_characters) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "Character selection changes local gameplay and presentation.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, enable_characters))
        fprintf(stderr, "[DD2] Could not register %s. Character selection unavailable.\n", PLUGIN_ID);
}
