/* Local character selection for USA Rev 1. See docs/character-select.md. */
#include "characters.h"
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
#define STAR_RELEASE_ID "dd2.characters.star-release"
#define STAR_LAUNCH_ID "dd2.characters.star-launch"
#define STAR_AIM_ID "dd2.characters.star-aim"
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
    BUILD_TAG = 0x0442, BUILD_START = 0x0443, BUILD_ACTIVE = 0x80,
    OAM_PAGE = 0x0200,
    FLAGS = 0x35, CONTINUE_BIT = 0x40, MODE = 0x34, TWO_PLAYERS = 0x80,
    STATE = 0x43, ACTOR = 0x1A, OAM_NEXT = 0x04A7, HELD = 0xE2,
    BUILD_RANGES = 0x043A, DISPLAY_RANGES = 0x043E,
    OBJECT_FLAGS = 0x3C, OBJECT_ID = 0xBF, OBJECT_LINK = 0x044A,
    FIRST_WEAPON = 4, WEAPON_END = 6, STAR_OBJECT = 0x19, STAR_FLIGHT = 0x78,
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
    { 0x0F, 0x56, 35, PUNCH, 0x31, THROW, 0 },   /* Ninja */
    { 0x06, 0x46, 25, PUNCH, DASH, STRONG, 0x15 }, /* Abobo */
    { 0x07, 0x50, 17, PUNCH, STRONG, DASH, 0x0D }, /* Burnov */
    { 0x0A, 0x54, 38, PUNCH, 0x32, DASH, 0x25 }  /* Right Arm */
};

static bool enabled;
static uint8_t displayed[64], actor_tag, actor_start;
static bool displayed_special;
static bool building, interrupted;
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
    bool special = (cyc_mod_peek((uint16_t)(HELD + r.x)) & 0x08) != 0;
    if (id == DD2_CHARACTER_NINJA && special)
        cyc_mod_poke(OBJECT_LINK + r.x, r.x); /* pending cast, no equipped weapon */
    r.y = special ? c->special : r.y == PUNCH ? c->punch : c->kick;
    cyc_mod_set_regs(&r);
    return 0;
}

static int star_release(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x9043) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_selected(r.x) != DD2_CHARACTER_NINJA ||
        cyc_mod_peek(OBJECT_LINK + r.x) != r.x) return 0;
    /* Claim a free weapon slot only on the release pose. The native throw
     * then attaches the owner, places the object and applies facing. */
    for (unsigned slot = FIRST_WEAPON; slot < WEAPON_END; ++slot) {
        if (cyc_mod_peek(OBJECT_FLAGS + slot) & 0x80) continue;
        cyc_mod_poke(OBJECT_ID + slot, STAR_OBJECT);
        cyc_mod_poke(0x4A + slot, 0);
        cyc_mod_poke(0xC7 + slot, 3);
        cyc_mod_poke(OBJECT_FLAGS + slot, 0x82);
        cyc_mod_poke(OBJECT_LINK + r.x, (uint8_t)(0x80 | slot));
        break;
    }
    return 0;
}

static int star_launch(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x905F) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (dd2_character_selected(r.x) != DD2_CHARACTER_NINJA ||
        r.y < FIRST_WEAPON || r.y >= WEAPON_END ||
        cyc_mod_peek(OBJECT_ID + r.y) != STAR_OBJECT) return 0;
    r.a = STAR_FLIGHT;
    cyc_mod_poke(0x0316 + r.y, 0x0A); /* same horizontal speed as a player's knife */
    cyc_mod_set_regs(&r);
    return 0;
}

static int star_aim(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x9D63) return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    if (r.x >= FIRST_WEAPON && r.x < WEAPON_END &&
        cyc_mod_peek(OBJECT_ID + r.x) == STAR_OBJECT && cyc_mod_peek(OBJECT_LINK + r.x) < 2) {
        /* The NPC steers toward an actor. Comparing a player's star to
         * itself keeps the heading and lane supplied by the throw. */
        r.y = r.x;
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

static bool ninja_star_cast(unsigned actor)
{
    unsigned link = cyc_mod_peek(OBJECT_LINK + actor);
    return link == actor || (link >= FIRST_WEAPON && link < WEAPON_END &&
                             cyc_mod_peek(OBJECT_ID + link) == STAR_OBJECT);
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
    if (id == DD2_CHARACTER_NINJA && state == THROW) return 0;
    if (state != c->punch && state != c->kick && state != c->special) return 0;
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
            for (uint16_t i = BUILD_RANGES; i < DISPLAY_RANGES; ++i) cyc_mod_poke(i, 0);
            cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE);
            cyc_mod_poke(BUILD_START, 0);
        }
        actor_tag = 0;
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
        uint16_t sx = (uint16_t)(x + (flip ? -dx : dx));
        uint16_t sy = (uint16_t)(y + (int8_t)xy[2 * i + 1]);
        if (sx > 255 || sy < 0x48 || sy > 255) continue;
        cyc_mod_poke(OAM_PAGE + next, (uint8_t)(255 - sy));
        cyc_mod_poke(OAM_PAGE + next + 1, tiles[i]);
        cyc_mod_poke(OAM_PAGE + next + 2, attrs[uniform ? 0 : i] ^ (flip ? 0x40 : 0));
        cyc_mod_poke(OAM_PAGE + next + 3, (uint8_t)sx);
        next -= 4;
    }
    cyc_mod_poke(OAM_NEXT, next);
}

static int actor_sprite(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E81B) return 0;
    unsigned actor = cyc_mod_peek(ACTOR);
    actor_tag = actor < 2 ? dd2_character_selected(actor) : 0;
    if (actor_tag) {
        CycModRegs r;
        cyc_mod_regs(&r);
        if (r.a == actor) {
            draw_linked_sprite(actor, true);
            actor_start = cyc_mod_peek(OAM_NEXT);
            cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE | actor_tag);
            cyc_mod_poke(BUILD_START, actor_start);
            r.a = characters[actor_tag].object;
            cyc_mod_set_regs(&r);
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

/* Burnov draws a held player as a linked piece while the player's own
 * animation is hidden. Identify the active link without touching combat RAM. */
static bool burnov_holds_abobo(unsigned holder, unsigned victim)
{
    if (holder < 2 || holder >= 4 || victim >= 2 ||
        dd2_character_selected(victim) != DD2_CHARACTER_ABOBO)
        return false;
    unsigned state = cyc_mod_peek((uint16_t)(STATE + holder)) & 0x7F;
    return cyc_mod_peek((uint16_t)(0x3C + holder)) & 0x80 &&
           cyc_mod_peek((uint16_t)(0xBF + holder)) == 7 &&
           (state == 0x54 || state == 0x55) &&
           cyc_mod_peek((uint16_t)(0x044A + holder)) == (0x80 | victim) &&
           (cyc_mod_peek((uint16_t)(STATE + victim)) & 0x7F) == 0x7F &&
           (cyc_mod_peek((uint16_t)(0xC7 + victim)) & 0x7F) == 0x7F;
}

static int animation(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E847 || !actor_tag) return 0;
    const Character *c = &characters[actor_tag];
    CycModRegs r;
    cyc_mod_regs(&r);
    unsigned a = r.a & 0x7F;
    unsigned actor = cyc_mod_peek(ACTOR);
    if (a == 0x7F) {
        if (burnov_holds_abobo(2, actor) || burnov_holds_abobo(3, actor)) {
            r.a = (uint8_t)((r.a & 0x80) | 7); /* native stagger pose */
            cyc_mod_set_regs(&r);
        }
        return 0;
    }
    unsigned state = cyc_mod_peek((uint16_t)(STATE + actor)) & 0x7F;
    uint8_t pose = attack_pose(c, state, (uint8_t)a);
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
    } else if (state == THROW && actor_tag == DD2_CHARACTER_NINJA && (a == 0x10 || a == 0x11) &&
               ninja_star_cast(actor)) {
        pose = a == 0x10 ? 0x06 : 0x11; /* Ninja's grounded throw sequence */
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
    } else if (state != c->punch && state != c->kick && state != c->special && pose >= 0x0C) {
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

static int finish_actor(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E85F || !actor_tag) return 0;
    uint8_t end = cyc_mod_peek(OAM_NEXT);
    unsigned actor = cyc_mod_peek(ACTOR);
    if (actor < 2 && end < actor_start) {
        uint16_t range = (uint16_t)(BUILD_RANGES + 2 * actor);
        cyc_mod_poke(range, (uint8_t)(end / 4 + 1));
        cyc_mod_poke((uint16_t)(range + 1), (uint8_t)(actor_start / 4 + 1));
    }
    if (actor < 2) draw_linked_sprite(actor, false);
    cyc_mod_poke(BUILD_TAG, BUILD_ACTIVE);
    actor_tag = 0;
    return 0;
}

static int palette(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1E9A3 || !actor_tag) return 0;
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
    if (!actor_tag && !burnov_holds_abobo(holder, 0) && !burnov_holds_abobo(holder, 1))
        return 0;
    CycModRegs r;
    cyc_mod_regs(&r);
    r.a = 0xFF;
    cyc_mod_set_regs(&r);
    return 0;
}

static int reverse_sprites(uint16_t pc)
{
    if (cyc_mod_prg_offset(pc) != 0x1D0E2 || interrupted) return 0;
    for (unsigned player = 0; player < 2; ++player) {
        if (!dd2_character_selected(player)) continue;
        uint16_t p = (uint16_t)(BUILD_RANGES + 2 * player);
        uint8_t lo = cyc_mod_peek(p), hi = cyc_mod_peek((uint16_t)(p + 1));
        if (lo >= hi || hi > 64) continue;
        cyc_mod_poke(p, (uint8_t)(64 - hi));
        cyc_mod_poke((uint16_t)(p + 1), (uint8_t)(64 - lo));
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

/* Retain both half-open slot ranges in save states. Never infer an actor's
 * identity from screen positions, tile numbers or overlap with another. */
void dd2_character_restore_sprites(void)
{
    /* A frame boundary can fall inside an actor, before the next NMI.
     * Save the unfinished actor independently of the last published list. */
    uint8_t mark = cyc_mod_peek(BUILD_TAG);
    building = (mark & BUILD_ACTIVE) && (dd2_character_selected(0) || dd2_character_selected(1));
    actor_tag = building ? mark & 0x7F : 0;
    if (actor_tag >= DD2_CHARACTER_COUNT) actor_tag = 0;
    actor_start = actor_tag ? cyc_mod_peek(BUILD_START) : 0;
    interrupted = false;
    memset(displayed, 0, sizeof displayed);
    displayed_special = false;
    for (unsigned player = 0; player < 2; ++player) {
        uint8_t id = dd2_character_selected(player);
        if (!id) continue;
        uint16_t p = (uint16_t)(DISPLAY_RANGES + 2 * player);
        unsigned lo = cyc_mod_peek(p), hi = cyc_mod_peek((uint16_t)(p + 1));
        if (lo >= hi || hi > 64) continue;
        memset(displayed + lo, id, hi - lo);
        displayed_special = true;
    }
    if (displayed_special && !cart_ready) cart_ready = load_character_palettes();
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
        for (unsigned i = 0; i < 4; ++i)
            cyc_mod_poke((uint16_t)(DISPLAY_RANGES + i), cyc_mod_peek((uint16_t)(BUILD_RANGES + i)));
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

uint8_t dd2_character_sprite_byte(unsigned slot, uint16_t pattern)
{
    uint8_t id = slot < 64 && dd2_character_has_sprites() ? displayed[slot] : 0;
    if (!id) return cyc_render_chr(pattern);
    size_t offset = 0x20000u + (size_t)characters[id].chr_bank * 1024u + (pattern & 0x07FFu);
    return cart[offset];
}

uint32_t dd2_character_color(unsigned slot, unsigned palette_index, unsigned value)
{
    uint8_t id = slot < 64 && dd2_character_has_sprites() ? displayed[slot] : 0;
    unsigned index = (palette_index & 3u) * 4u + (value & 3u);
    return id ? cyc_render_color_value(colors[id][index]) : cyc_render_color(16 + (int)index);
}

void dd2_character_story_start_enabled(bool on)
{
    nes_mod_set_function_hook_enabled(START_ID, enabled || on);
}

static void hooks(int on)
{
    const char *ids[] = { START_ID, DIFFICULTY1_ID, DIFFICULTY2_ID, STATE_ID, NINJA_SPEED_ID,
        STAR_RELEASE_ID, STAR_LAUNCH_ID, STAR_AIM_ID,
        BUILD_ID, BUILT_ID, RESUME_ID,
        STRONG_ID, CONTACT_ID, IMPACT_ID, REVERSE_ID,
        ACTOR_ID, ANIMATION_ID, FINISH_ID, PALETTE_ID, LINK_ID, DMA_ID };
    for (unsigned i = 0; i < sizeof ids / sizeof ids[0]; ++i)
        nes_mod_set_function_hook_enabled(ids[i], on);
}

static void reset_characters(void)
{
    building = interrupted = false;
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
        !nes_mod_register_function_entry_plugin(STAR_RELEASE_ID, 0x9043, star_release) ||
        !nes_mod_register_function_entry_plugin(STAR_LAUNCH_ID, 0x905F, star_launch) ||
        !nes_mod_register_function_entry_plugin(STAR_AIM_ID, 0x9D63, star_aim) ||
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
