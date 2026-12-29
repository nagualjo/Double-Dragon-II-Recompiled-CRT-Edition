/*
 * dd2_extras.c - Double Dragon II's additions to the NESRecomp cycle host
 * (cyc_host_extras.h). Presentation and observation only: nothing here
 * changes what the emulated machine does.
 *
 *   Scroll log    --scroll-log FILE writes one line per machine frame: the
 *                 playfield X the PPU drew line --scroll-line (default 100)
 *                 with, its step, the HUD's X, the OAM extent of visible
 *                 sprites (as billy_x.lua), the smoother's X shift, the
 *                 playfield Y and its shift, and the first HUD line.
 *                 tools/scroll_pattern.py and tools/smooth_sim.c read it.
 *
 *   Overscan crop config.ini [Game] OverscanTop/Bottom/Left/Right (pixels,
 *                 default 8, 10, 8, 8), or --overscan T,B,L,R for one run.
 *
 *   Smooth camera config.ini [Game] SmoothCamera, or --smooth N for one run:
 *                 0 off, 1 background (default) (sprites stay where the game
 *                 drew them), 2 playfield (background and sprites together).
 *                 Shifts the playfield by up to SmoothMargin px (default
 *                 3, --smooth-margin N) in X and Y so the camera moves
 *                 evenly (dd2_smooth.c). SmoothEase = 1 (--smooth-ease 1,
 *                 default 0) also eases the camera's speed in and out,
 *                 more gently with a wider margin. The left, right and top crop grow by
 *                 the margin so no edge the game did not draw is shown; the
 *                 HUD is never shifted.
 *
 *   No sprite limit config.ini [Game] NoSpriteLimit (default 1), or
 *                 --no-sprite-limit 0|1: the NES draws at most 8 sprites per
 *                 line and DD2 takes turns when more share one (flicker).
 *                 DD2 also writes its sprite list backwards every other
 *                 frame, which swaps every overlap. This redraws the
 *                 playfield from the background and all sprites in the
 *                 same order on every frame (background capture).
 *
 *   Character glide config.ini [Game] CharSmooth (default 1), --char-smooth
 *                 0|1: characters glide between the game's 30 Hz positions,
 *                 drawn up to one update behind, never ahead; they move with
 *                 the smoothed camera. Draws every sprite (no 8-per-line
 *                 limit) in DD2's order. See "character glide" below.
 *
 *   HUD split fix config.ini [Game] HudSplitFix (default 1), --hud-split-fix
 *                 0|1: the game switches to the HUD partway along its last
 *                 playfield line, at a slightly different dot each frame, so
 *                 the right end of that line flickers black. The fix draws
 *                 that line from the playfield line above it.
 */
#include "cyc_host_extras.h"
#include "cyc_core.h"
#include "cyc_render.h"
#include "dd2_smooth.h"
#include "dd2_widescreen.h"
#include "dd2_wide_sprites.h"
#include "../mods/characters.h"
#include "../mods/story_runtime.h"
#include "dd2_story_card.h"
#include "dd2_story_intro.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#if defined(_WIN32) && defined(CYC_WITH_SDL)
#include <SDL_hints.h>
#endif

enum {
    NES_W = 256,
    NES_H = 240,
    HUD_SAMPLE_LINE = 200,
    CROP_MAX = 64,
    SCROLL_H = 480,          /* playfield Y spans two nametables, 0-479 */
    SPLIT_HISTORY = 60,      /* frames the steady HUD line is taken over */
};

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ---- settings ---- */
typedef struct { int top, bottom, left, right; } Crop;
enum { SMOOTH_OFF, SMOOTH_BACKGROUND, SMOOTH_PLAYFIELD, SMOOTH_MODES };

/* Defaults (a fresh config.ini): the recommended setup in README.md, except
 * the picture rate, which stays at one per machine frame because not every
 * monitor refreshes faster than 60 Hz. */
#define DD2_DEFAULT_CROP { 8, 10, 8, 8 }
static Crop s_crop_saved = DD2_DEFAULT_CROP, s_crop = DD2_DEFAULT_CROP;   /* config.ini / in effect */
static int  s_smooth_saved = 1, s_smooth = 1;        /* SMOOTH_BACKGROUND: scenery only */
static int  s_split_saved = 1, s_split = 1;
enum { DEFAULT_MARGIN = DD2_SMOOTH_MARGIN };
static int  s_ease_saved, s_ease;
static int  s_unlimit_saved = 1, s_unlimit = 1;
static int  s_rate_saved, s_present_rate;          /* pictures per second, 0: one per frame */
static int  s_scale_saved = 4, s_scale = 4;        /* picture scale: the window gets the picture
                                                    * this many times the NES size, always, so
                                                    * changing PresentRate in the menu never
                                                    * changes the picture's size (the window does
                                                    * not take a 4x jump while the menu is open) */
static int  s_margin_saved = DEFAULT_MARGIN, s_margin = DEFAULT_MARGIN;

/* ---- per-frame state (frame_end) ---- */
static long      s_frame;                     /* machine frames since power on */
static CycHostExtras s_extras;                /* defined at the end */
static int       s_line = 100;                /* playfield line sampled */
static Dd2Smooth s_smx, s_smy;
static int       s_ox, s_oy;                  /* shifts for the last frame's picture */
static int       s_prev_x = -1, s_prev_y = -1;
static int       s_wide_camera = -1, s_wide_previous = -1, s_wide_camera_y, s_wide_top;
static const Dd2WorldBand *s_wide_band;
static bool      s_wide_returning;
static int       s_top = -1, s_hud = -1;      /* playfield rows [s_top, s_hud) */
static int       s_hud_steady = -1;           /* latest HUD line over SPLIT_HISTORY */
static int       s_hud_hist[SPLIT_HISTORY], s_hud_n, s_hud_head;

static uint32_t s_bg[NES_W * NES_H];
static uint8_t  s_sprite[NES_W * NES_H];     /* 1 where a sprite pixel shows in the native picture */
static uint8_t  s_extra_at[NES_W * NES_H];   /* dropped sprites: 1 front, 2 behind the background */
static uint32_t s_extra[NES_W * NES_H];
static uint8_t  s_layer_at[NES_W * NES_H];   /* all sprites: 1 front, 2 behind the background */
static uint32_t s_layer[NES_W * NES_H];

/* Line y continues the playfield drawn on line y - 1: same X, next Y. */
static bool continues(int y)
{
    if (!(cyc_render_line_mask(y) & 0x08) || !(cyc_render_line_mask(y - 1) & 0x08)) return false;
    if (cyc_render_line_scroll_x(y) != cyc_render_line_scroll_x(y - 1)) return false;
    return cyc_render_line_scroll_y(y) == (cyc_render_line_scroll_y(y - 1) + 1) % SCROLL_H;
}

/* The playfield around s_line: s_top..s_hud-1, or -1 when there is none. */
static void find_playfield(void)
{
    s_top = s_hud = -1;
    if (!(cyc_render_line_mask(s_line) & 0x08)) return;
    int t = s_line, h = s_line + 1;
    while (t > 0 && continues(t)) --t;
    while (h < NES_H && continues(h)) ++h;
    if (h >= NES_H) return;                     /* no HUD below: not gameplay */
    s_top = t;
    s_hud = h;
}

static void steady_hud(void)
{
    if (s_hud < 0) { s_hud_n = 0; s_hud_head = 0; s_hud_steady = -1; return; }
    s_hud_hist[s_hud_head] = s_hud;
    s_hud_head = (s_hud_head + 1) % SPLIT_HISTORY;
    if (s_hud_n < SPLIT_HISTORY) s_hud_n++;
    int m = 0;
    for (int i = 0; i < s_hud_n; ++i) if (s_hud_hist[i] > m) m = s_hud_hist[i];
    s_hud_steady = m - s_hud > 2 ? s_hud : m;   /* a real move of the HUD: follow it */
}

/* The sprite layer of playfield rows [y0, y1), from the frame's OAM as the
 * PPU drew it. s_sprite: 1 where one of the (at most 8, first in OAM order)
 * sprites the PPU drew on that line shows in the native picture: opaque
 * pattern pixels, the left-column clip, behind-background sprites only where
 * the background was transparent. Colour comparison cannot tell a sprite
 * pixel from a background pixel of the same colour; this can.
 * With dropped: s_extra / s_extra_at get the sprites past the 8th on each
 * line (what the game's flicker hides this frame), lower OAM slots on top,
 * 1 in front of the background, 2 behind it. Returns how many such pixels. */
static int sprite_layers(int y0, int y1, bool dropped)
{
    memset(s_sprite + y0 * NES_W, 0, (size_t)(y1 - y0) * NES_W);
    if (dropped) memset(s_extra_at + y0 * NES_W, 0, (size_t)(y1 - y0) * NES_W);
    const uint8_t *oam = cyc_render_oam();
    const uint8_t *bg_opaque = cyc_frame_bg_opaque();
    int extra = 0;
    for (int py = y0; py < y1; ++py) {
        uint8_t mask = cyc_render_line_mask(py);
        if (!(mask & 0x10)) continue;
        bool tall = cyc_render_line_sprite16(py);
        int rows = tall ? 16 : 8, found = 0;
        uint16_t table = cyc_render_line_sprite_table(py);
        uint8_t *cov = s_sprite + py * NES_W, *at = s_extra_at + py * NES_W;
        uint32_t *ex = s_extra + py * NES_W;
        const uint8_t *opaque = bg_opaque + py * NES_W;
        for (int slot = 0; slot < 64; ++slot) {
            const uint8_t *o = oam + slot * 4;
            int top = o[0] + 1, r = py - top;
            if (o[0] >= 0xEF || r < 0 || r >= rows) continue;
            bool drawn = found++ < 8;
            if (!drawn && !dropped) break;
            unsigned attr = o[2];
            int row = (attr & 0x80) ? rows - 1 - r : r;
            uint16_t pattern = tall ? (uint16_t)(((o[1] & 1) ? 0x1000 : 0) + (o[1] & 0xFE) * 16 + (row >= 8 ? 16 : 0))
                                    : (uint16_t)(table + o[1] * 16);
            uint8_t lo = cyc_render_chr((uint16_t)(pattern + (row & 7)));
            uint8_t hi = cyc_render_chr((uint16_t)(pattern + (row & 7) + 8));
            for (int c = 0; c < 8; ++c) {
                int px = o[3] + c;
                if (px >= NES_W) break;
                if (px < 8 && !(mask & 0x04)) continue;
                int bit = (attr & 0x40) ? c : 7 - c;
                int v = ((lo >> bit) & 1) | (((hi >> bit) & 1) << 1);
                if (!v) continue;
                if (drawn) {
                    if (!((attr & 0x20) && opaque[px])) cov[px] = 1;
                } else if (!at[px]) {
                    at[px] = (attr & 0x20) ? 2 : 1;
                    ex[px] = cyc_render_color(16 + (attr & 3) * 4 + v);
                    ++extra;
                }
            }
        }
    }
    return extra;
}

/* DD2 writes its sprite list forwards (from slot 0) and backwards (ending at
 * slot 63) on alternate frames, so the NES takes turns when more than 8
 * share a line, and every overlap swaps which sprite is on top. Which way
 * this frame's list runs: slot 0 empty with slot 63 used is backwards; a list
 * that fills both ends alternates with the previous frame. */
static bool s_oam_backwards;
static void oam_direction(void)
{
    const uint8_t *oam = cyc_render_oam();
    bool first = oam[0] < 0xEF, final = oam[63 * 4] < 0xEF;
    if (first != final) s_oam_backwards = final;
    else s_oam_backwards = !s_oam_backwards;
}

/* With the NES sprite limit, use the first eight slots on each scanline.
 * Otherwise use the backward order, keeping Billy's outlines behind his skin.
 * s_layer gets the colour of the top opaque sprite
 * pixel and s_layer_at 1 (in front of the background) or 2 (behind it). */
static void sprite_layer_all(int y0, int y1, bool limited)
{
    memset(s_layer_at + y0 * NES_W, 0, (size_t)(y1 - y0) * NES_W);
    const uint8_t *oam = cyc_render_oam();
    for (int py = y0; py < y1; ++py) {
        uint8_t mask = cyc_render_line_mask(py);
        if (!(mask & 0x10)) continue;
        bool tall = cyc_render_line_sprite16(py);
        int rows = tall ? 16 : 8;
        uint16_t table = cyc_render_line_sprite_table(py);
        uint8_t *at = s_layer_at + py * NES_W;
        uint32_t *col = s_layer + py * NES_W;
        int found = 0;
        for (int k = 0; k < 64; ++k) {
            int slot = limited ? k : (s_oam_backwards ? k : 63 - k);
            const uint8_t *o = oam + slot * 4;
            int top = o[0] + 1, r = py - top;
            if (o[0] >= 0xEF || r < 0 || r >= rows) continue;
            if (limited && found++ >= 8) break;
            unsigned attr = o[2];
            int row = (attr & 0x80) ? rows - 1 - r : r;
            uint16_t pattern = tall ? (uint16_t)(((o[1] & 1) ? 0x1000 : 0) + (o[1] & 0xFE) * 16 + (row >= 8 ? 16 : 0))
                                    : (uint16_t)(table + o[1] * 16);
            uint8_t lo = dd2_character_sprite_byte(slot, (uint16_t)(pattern + (row & 7)));
            uint8_t hi = dd2_character_sprite_byte(slot, (uint16_t)(pattern + (row & 7) + 8));
            for (int c = 0; c < 8; ++c) {
                int px = o[3] + c;
                if (px >= NES_W) break;
                if (at[px] || (px < 8 && !(mask & 0x04))) continue;
                int bit = (attr & 0x40) ? c : 7 - c;
                int v = ((lo >> bit) & 1) | (((hi >> bit) & 1) << 1);
                if (!v) continue;
                at[px] = (attr & 0x20) ? 2 : 1;
                col[px] = dd2_character_color(slot, attr & 3, v, (unsigned)row, (unsigned)(7 - bit));
            }
        }
    }
}

static double s_phase;            /* fraction of a frame since the machine frame */

/* ---- character glide (CharSmooth) ----
 * DD2 moves its characters every other frame (30 Hz), 1-3 px at a time. Each
 * frame this splits the sprite list into characters (DD2 writes each one top
 * row to bottom, so a new one starts where the forward list climbs back up or
 * jumps sideways), matches every sprite to the same tile in the previous
 * frame (world coordinates: screen plus camera), and when a character's
 * matched sprites agree on one movement, glides it there over the update
 * period: it is drawn from where it was, never ahead of where the game put it
 * ("glide behind"). A character the matching is unsure of is drawn where the
 * game drew it. Sprites move with the smoothed camera, so standing ones stay
 * put on the floor. */
enum { CS_PERIOD = 2, CS_REACH = 12, CS_MAX_GLIDE = 8, CS_MAX_SPRITES = 60 };
typedef struct { int y, tile, attr, x, ch, slot, wide_actor; } CsSprite;
typedef struct { double gx, gy; int t; bool ok; int from; } CsChar;   /* from: matched previous character, -1 */
static CsSprite s_cs[64], s_cs_prev[64];
static CsChar   s_cc[64], s_cc_prev[64];
static int      s_cs_n, s_cs_prev_n, s_cc_n;
static long     s_wx, s_wy, s_prev_wx, s_prev_wy;   /* the real camera, unwrapped */
static bool     s_cs_valid, s_cs_prev_valid;
static Dd2WideActorFrame s_wide_actors[DD2_WIDE_SPRITE_ACTORS];
static CsChar s_wide_chars[DD2_WIDE_SPRITE_ACTORS];
static int      s_charsmooth_saved = 1, s_charsmooth = 1;

static double cs_left(const CsChar *c, double t)    /* fraction of the glide still to go */
{
    double f = 1.0 - t / CS_PERIOD;
    return c->ok && f > 0 ? f : 0;
}

static void cs_step(CsChar *cur, const CsChar *prev, int dx, int dy)
{
    const int t = prev->t + 1;
    const double remaining = cs_left(prev, t);
    if (dx || dy) {
        cur->gx = dx + prev->gx * remaining;
        cur->gy = dy + prev->gy * remaining;
        cur->t = 0;
    } else {
        cur->gx = prev->ok ? prev->gx : 0;
        cur->gy = prev->ok ? prev->gy : 0;
        cur->t = t;
    }
    cur->ok = fabs(cur->gx) <= CS_MAX_GLIDE && fabs(cur->gy) <= CS_MAX_GLIDE;
}

static void char_frame(bool on, int dx, int dy)
{
    memcpy(s_cs_prev, s_cs, sizeof(s_cs));
    memcpy(s_cc_prev, s_cc, sizeof(s_cc));
    s_cs_prev_n = s_cs_n;
    s_cs_prev_valid = s_cs_valid;
    s_prev_wx = s_wx; s_prev_wy = s_wy;
    s_cs_n = s_cc_n = 0;
    s_cs_valid = false;
    if (!on || !s_charsmooth) { s_wx = s_wy = 0; return; }
    s_wx += dx; s_wy += dy;

    /* The forward list (DD2 writes it forwards and backwards on alternate frames). */
    const uint8_t *oam = cyc_render_oam();
    for (int k = 0; k < 64; ++k) {
        int slot = s_oam_backwards ? 63 - k : k;
        const uint8_t *o = oam + slot * 4;
        if (o[0] >= 0xEF) continue;
        s_cs[s_cs_n++] = (CsSprite){ o[0], o[1], o[2], o[3], 0, slot, -1 };
    }
    if (s_cs_n == 0 || s_cs_n >= CS_MAX_SPRITES) { s_cs_n = 0; return; }   /* menus, title */
    s_cs_valid = true;
    for (int i = 0; i < s_cs_n; ++i) {
        const CsSprite *a = &s_cs[i], *b = i ? &s_cs[i - 1] : NULL;
        if (!b || a->y < b->y - 2 || abs(a->x - b->x) > 24) s_cc[s_cc_n++] = (CsChar){ 0, 0, 0, false, -1 };
        s_cs[i].ch = s_cc_n - 1;
    }
    if (!s_cs_prev_valid) return;                      /* nothing to match: all where the game put them */

    for (int c = 0; c < s_cc_n; ++c) {
        int mdx[64], mdy[64], mch[64], m = 0;
        for (int i = 0; i < s_cs_n; ++i) {
            if (s_cs[i].ch != c) continue;
            const CsSprite *a = &s_cs[i];
            int best = -1, bd = 1 << 30, bx = 0, by = 0;
            for (int j = 0; j < s_cs_prev_n; ++j) {
                const CsSprite *b = &s_cs_prev[j];
                if (b->tile != a->tile || b->attr != a->attr) continue;
                int ddx = (int)((a->x + s_wx) - (b->x + s_prev_wx));
                int ddy = (int)((a->y + s_wy) - (b->y + s_prev_wy));
                if (abs(ddx) > CS_REACH || abs(ddy) > CS_REACH) continue;
                int d = abs(ddx) + abs(ddy);
                if (d < bd) { bd = d; best = j; bx = ddx; by = ddy; }
            }
            if (best >= 0) { mdx[m] = bx; mdy[m] = by; mch[m] = s_cs_prev[best].ch; ++m; }
        }
        if (!m) continue;                              /* new or redrawn: where the game put it */
        int top = 0, topn = 0;
        for (int a = 0; a < m; ++a) {
            int n = 0;
            for (int b = 0; b < m; ++b) n += mdx[b] == mdx[a] && mdy[b] == mdy[a];
            if (n > topn) { topn = n; top = a; }
        }
        if (topn * 10 < m * 7) continue;               /* pieces disagree: two characters, or tearing */
        const CsChar *prev = &s_cc_prev[mch[top]];
        s_cc[c].from = mch[top];
        cs_step(&s_cc[c], prev, mdx[top], mdy[top]);
    }

    /* A character the split cut in two (a body lying down, a held weapon) is
     * two touching pieces next to each other in the list. If one glides and
     * the other is unsure, it would tear: neither glides this frame. */
    for (int c = 0; c + 1 < s_cc_n; ++c) {
        if (s_cc[c].ok == s_cc[c + 1].ok) continue;
        int a0 = 999, a1 = -1, ay0 = 999, ay1 = -1, b0 = 999, b1 = -1, by0 = 999, by1 = -1;
        for (int i = 0; i < s_cs_n; ++i) {
            const CsSprite *q = &s_cs[i];
            int *x0 = q->ch == c ? &a0 : q->ch == c + 1 ? &b0 : NULL;
            if (!x0) continue;
            int *x1 = q->ch == c ? &a1 : &b1, *y0 = q->ch == c ? &ay0 : &by0, *y1 = q->ch == c ? &ay1 : &by1;
            if (q->x < *x0) *x0 = q->x;
            if (q->x + 8 > *x1) *x1 = q->x + 8;
            if (q->y < *y0) *y0 = q->y;
            if (q->y + 16 > *y1) *y1 = q->y + 16;
        }
        if (a0 > b1 || b0 > a1 || ay0 > by1 || by0 > ay1) continue;
        s_cc[c].ok = s_cc[c + 1].ok = false;
        s_cc[c].gx = s_cc[c].gy = s_cc[c + 1].gx = s_cc[c + 1].gy = 0;
    }
}

/* Draw every sprite of the frame into the scaled picture, each at its
 * character's glided position moved with the camera (fx, fy: the camera's
 * shift in native px), in DD2's drawing order (the backward list's: last of
 * the forward list on top), over the background already in out. op: the
 * background's opacity per output pixel. Rows: native [ytop, ylast]. */
enum { SPRITE_OCCLUDED = 1 };
static uint8_t s_sprite_coverage[NES_W * 6 * NES_H * 6];
static void wide_char_frame(bool on)
{
    if (!on) {
        memset(s_wide_actors, 0, sizeof(s_wide_actors));
        memset(s_wide_chars, 0, sizeof(s_wide_chars));
        return;
    }

    const Dd2WideActorFrame *actors = dd2_wide_sprites_actors();
    for (unsigned i = 0; i < DD2_WIDE_SPRITE_ACTORS; ++i) {
        const Dd2WideActorFrame *next = &actors[i];
        const Dd2WideActorFrame *prev = &s_wide_actors[i];
        const int dx = next->world_x - prev->world_x;
        const int dy = next->world_y - prev->world_y;
        CsChar step = {0};
        if (next->active && prev->active && next->id == prev->id && abs(dx) <= CS_REACH && abs(dy) <= CS_REACH)
            cs_step(&step, &s_wide_chars[i], dx, dy);
        s_wide_chars[i] = step;
        s_wide_actors[i] = *next;
    }

    size_t count;
    const Dd2WideSprite *pieces = dd2_wide_sprites_visible(&count);
    bool shared_glide[DD2_WIDE_SPRITE_ACTORS];
    for (unsigned i = 0; i < DD2_WIDE_SPRITE_ACTORS; ++i)
        shared_glide[i] = actors[i].shared_glide;
    const int crop_pad = s_smooth == SMOOTH_OFF ? 0 : s_margin;
    for (size_t i = 0; i < count; ++i) {
        const Dd2WideSprite *piece = &pieces[i];
        if (piece->x < s_crop.left + crop_pad + 8 ||
            piece->x + 8 > NES_W - s_crop.right - crop_pad - 8)
            shared_glide[piece->actor] = true;
    }
    /* Match native pieces to the same actor that owns the extended pieces.
     * An ambiguous OAM piece keeps the original Character Glide path. */
    for (int i = 0; i < s_cs_n; ++i) {
        CsSprite *native = &s_cs[i];
        for (size_t j = 0; j < count; ++j) {
            const Dd2WideSprite *piece = &pieces[j];
            if (!shared_glide[piece->actor] || native->x != piece->x || native->y + 1 != piece->y ||
                native->tile != piece->tile ||
                ((native->attr ^ piece->attributes) & 0xe3)) continue;
            if (native->wide_actor >= 0 && native->wide_actor != piece->actor) {
                native->wide_actor = -1;
                break;
            }
            native->wide_actor = piece->actor;
        }
    }
}

static void char_draw(uint32_t *out, const uint8_t *op, int ow, int oh, int k, Crop c,
                      double fx, double fy, int ytop, int ylast, const Dd2WorldView *wide)
{
    memset(s_sprite_coverage, 0, (size_t)ow * (size_t)oh);
    bool tall = cyc_render_line_sprite16(ytop);
    uint16_t table = cyc_render_line_sprite_table(ytop);
    int rows = tall ? 16 : 8;
    int yclip0 = ytop * k - c.top * k, yclip1 = (ylast + 1) * k - c.top * k;   /* output rows */
    if (yclip0 < 0) yclip0 = 0;
    if (yclip1 > oh) yclip1 = oh;
    for (int i = s_cs_n - 1; i >= 0; --i) {
        const CsSprite *sp = &s_cs[i];
        const CsChar *ch = &s_cc[sp->ch];
        double left = cs_left(ch, ch->t + s_phase);
        const int actor = sp->wide_actor;
        const int shift_x = wide && actor >= 0 ? wide->sprite_shift_x[actor] :
                            (int)lround((fx - ch->gx * left) * k);
        const int shift_y = wide && actor >= 0 ? wide->sprite_shift_y[actor] :
                            (int)lround((fy - ch->gy * left) * k);
        int x0 = sp->x * k + shift_x - c.left * k;
        int y0 = (sp->y + 1) * k + shift_y - c.top * k;
        unsigned attr = (unsigned)sp->attr;
        for (int r = 0; r < rows; ++r) {
            int row = (attr & 0x80) ? rows - 1 - r : r;
            uint16_t pattern = tall ? (uint16_t)(((sp->tile & 1) ? 0x1000 : 0) + (sp->tile & 0xFE) * 16 + (row >= 8 ? 16 : 0))
                                    : (uint16_t)(table + sp->tile * 16);
            uint8_t lo = dd2_character_sprite_byte((unsigned)sp->slot, (uint16_t)(pattern + (row & 7)));
            uint8_t hi = dd2_character_sprite_byte((unsigned)sp->slot, (uint16_t)(pattern + (row & 7) + 8));
            if (!(lo | hi)) continue;
            for (int cc = 0; cc < 8; ++cc) {
                int bit = (attr & 0x40) ? cc : 7 - cc;
                int v = ((lo >> bit) & 1) | (((hi >> bit) & 1) << 1);
                if (!v) continue;
                uint32_t colour = dd2_character_color((unsigned)sp->slot, attr & 3, v,
                                                    (unsigned)row, (unsigned)(7 - bit));
                for (int yy = y0 + r * k; yy < y0 + (r + 1) * k; ++yy) {
                    if (yy < yclip0 || yy >= yclip1) continue;
                    for (int xx = x0 + cc * k; xx < x0 + (cc + 1) * k; ++xx) {
                        if (xx < 0 || xx >= ow) continue;
                        size_t at = (size_t)yy * (size_t)ow + (size_t)xx;
                        if (s_sprite_coverage[at]) continue;
                        const bool occluded = (attr & 0x20) && op[at];
                        s_sprite_coverage[at] = occluded ? SPRITE_OCCLUDED : DD2_SPRITE_VISIBLE;
                        if (!occluded) out[at] = colour;
                    }
                }
            }
        }
    }
}

/* ---- picture ----
 * One renderer for every setting. Once per machine frame (prepare) it takes
 * the background alone (the engine's background capture) and a sprite layer:
 * every sprite in one fixed order with NoSpriteLimit, else the sprites the
 * NES drew, read from the native picture. Each picture (present) then draws
 * the playfield rows from those at the camera position for its moment,
 * scaled by s_scale so the camera can move in fractions of a native pixel;
 * other rows (the HUD) are the native picture. */
static long   s_prepared = -1;    /* s_frame the layers were made for */
static bool   s_have_layers;

static void prepare(const uint32_t *native)
{
    s_prepared = s_frame;
    s_have_layers = s_top >= 0 && s_hud - s_top >= 8 && cyc_render_background(s_bg);
    if (!s_have_layers) return;
    int last = s_hud - 2;
    if (s_unlimit || dd2_character_has_sprites()) {
        sprite_layer_all(s_top, last + 1, !s_unlimit);
        return;
    }
    sprite_layers(s_top, last + 1, false);
    for (int y = s_top; y <= last; ++y)
        for (int x = 0; x < NES_W; ++x) {
            size_t i = (size_t)y * NES_W + (size_t)x;
            s_layer_at[i] = s_sprite[i];
            s_layer[i] = native[i];
        }
}

static int floordiv(int a, int k) { return a >= 0 ? a / k : -((-a + k - 1) / k); }

enum { SCALE_MAX = 6 };
static uint8_t s_big_op[NES_W * SCALE_MAX * NES_H * SCALE_MAX];
static uint32_t s_big[NES_W * SCALE_MAX * NES_H * SCALE_MAX];
static int s_col_native[NES_W * SCALE_MAX], s_col_bg[NES_W * SCALE_MAX], s_col_moved[NES_W * SCALE_MAX];

/* Optional in-engine visual regression for the six player palettes. The
 * scripted run holds each P1 identity for several frames on the first street.
 * Wait for the sprite pipeline to settle before drawing each column. */
enum { PANEL_W = 56, PANEL_H = 75, ROSTER_W = PANEL_W * (DD2_CHARACTER_COUNT - 1) };
_Static_assert(ROSTER_W * PANEL_H <= NES_W * NES_H, "Gallery must fit the presentation buffer");
static bool s_roster;
static unsigned s_roster_seen, s_roster_id, s_roster_ticks;
static uint32_t s_roster_pixels[ROSTER_W * PANEL_H];

static void roster_frame(void)
{
    unsigned id = dd2_character_selected(0);
    if (id != s_roster_id) {
        s_roster_id = id;
        s_roster_ticks = 0;
    }
    if (!id || (s_roster_seen & (1u << id)) || ++s_roster_ticks < 7 ||
        !dd2_character_has_sprites() || s_top < 0 || !cyc_render_background(s_bg)) return;
    sprite_layer_all(102, 102 + PANEL_H, false);
    const uint8_t *opaque = cyc_frame_bg_opaque();
    for (int y = 0; y < PANEL_H; ++y) {
        for (int x = 0; x < PANEL_W; ++x) {
            int i = (102 + y) * NES_W + 20 + x;
            bool sprite = s_layer_at[i] == 1 || (s_layer_at[i] == 2 && !opaque[i]);
            s_roster_pixels[y * ROSTER_W + (id - 1) * PANEL_W + x] = sprite ? s_layer[i] : s_bg[i];
        }
    }
    s_roster_seen |= 1u << id;
}

static const uint32_t *present_dd2(int *width, int *height, bool wide, Dd2WorldView *view)
{
    if (s_roster && s_roster_seen == (1u << DD2_CHARACTER_COUNT) - 2u) {
        *width = ROSTER_W * s_scale;
        *height = PANEL_H * s_scale;
        for (int y = 0; y < *height; ++y)
            for (int x = 0; x < *width; ++x)
                s_big[y * (*width) + x] = s_roster_pixels[y / s_scale * ROSTER_W + x / s_scale];
        return s_big;
    }
    int w = NES_W, h = NES_H;
    const uint32_t *native = wide ? cyc_frame_argb() : cyc_render_present(&w, &h);
    if (!native || w != NES_W || h != NES_H) return NULL;              /* a wider/HD picture: leave it */
    if (s_prepared != s_frame) prepare(native);
    const uint32_t *intro = dd2_story_intro_picture(native);
    if (!intro) intro = dd2_story_transition_picture();
    if (intro) native = intro;

    int k = s_scale;
    bool smooth = s_smooth != SMOOTH_OFF;
    Crop c = s_crop;
    if (smooth) { c.left += s_margin; c.right += s_margin; c.top += s_margin; }
    double fx = 0, fy = 0;
    if (smooth) {
        fx = s_smx.off - s_smx.vel * s_phase;
        fy = s_smy.off - s_smy.vel * s_phase;
        fx = fx < -s_margin ? -s_margin : fx > s_margin ? s_margin : fx;
        fy = fy < -s_margin ? -s_margin : fy > s_margin ? s_margin : fy;
    }
    int kx = (int)lround(fx * k), ky = (int)lround(fy * k);
    bool fix = s_split && s_hud_steady >= s_hud;
    bool glide = !intro && s_charsmooth && s_cs_valid && s_have_layers;
    bool layers = !intro && s_have_layers && (kx || ky || fix || s_unlimit || glide || dd2_character_has_sprites());
    if (wide && s_have_layers && !intro && !dd2_story_active_card()) {
        *view = (Dd2WorldView){
            .band = s_wide_band,
            .camera = s_wide_camera, .camera_y = s_wide_camera_y,
            .top = s_wide_top, .bottom = s_hud,
            .scale = k, .crop_left = c.left, .crop_right = c.right, .crop_top = c.top,
            .shift_x = kx, .shift_y = ky,
            .sprite_glide = glide,
            .sprite_native_palette = !glide && !s_unlimit && !dd2_character_has_sprites(),
            .repair_seams = s_wide_returning,
            .reverse_sprite_priority = !glide && !s_unlimit && !s_oam_backwards,
        };
        for (unsigned actor = 0; actor < DD2_WIDE_SPRITE_ACTORS; ++actor) {
            const bool moves = glide || s_smooth == SMOOTH_PLAYFIELD;
            view->sprite_shift_x[actor] = moves ? kx : 0;
            view->sprite_shift_y[actor] = moves ? ky : 0;
            if (glide && view->camera >= 0 && s_wide_actors[actor].active) {
                const CsChar *ch = &s_wide_chars[actor];
                const double left = cs_left(ch, ch->t + s_phase);
                /* The CPU projected this OAM batch with its own camera
                 * sample. Express it in the captured raster's coordinates. */
                const Dd2WideActorFrame *projected = &s_wide_actors[actor];
                const int camera_dx = projected->camera_x - view->camera;
                /* The heliport camera rises as terrain enters at the top;
                 * its raster and the DMA sprite batch can be a step apart. */
                const int camera_dy = view->band->area == DD2_HELIPORT_AREA ?
                                      view->camera_y - projected->camera_y : 0;
                view->sprite_shift_x[actor] = (int)lround((fx + camera_dx - ch->gx * left) * k);
                view->sprite_shift_y[actor] = (int)lround((fy + camera_dy - ch->gy * left) * k);
            }
        }
    }
    const bool keep_overscan = wide && view->camera >= 0;
    if (keep_overscan) {
        view->sprite_coverage = s_sprite_coverage;
        c.left = c.right = 0;
    }
    if (!keep_overscan && !layers && k == 1 && !c.top && !c.bottom && !c.left && !c.right &&
        !intro && !dd2_story_active_card()) return NULL;   /* host default */

    int ow = (NES_W - c.left - c.right) * k, oh = (NES_H - c.top - c.bottom) * k;
    if (ow <= 0 || oh <= 0) return NULL;
    bool move = s_smooth == SMOOTH_PLAYFIELD;
    int last = s_hud - 2, y1 = fix ? s_hud_steady : s_hud;
    const uint8_t *opaque = cyc_frame_bg_opaque();
    for (int x = 0; x < ow; ++x) {
        int gx = c.left * k + x;
        s_col_native[x] = gx / k;
        s_col_moved[x] = floordiv(gx - kx, k);
        s_col_bg[x] = clampi(s_col_moved[x], 0, NES_W - 1);
    }
    int previous_native_y = -1, previous_moved_y = -1;
    for (int y = 0; y < oh; ++y) {
        int gy = c.top * k + y, yn = gy / k;
        const bool layered_row = layers && yn >= s_top && yn < y1;
        const int moved = layered_row ? floordiv(gy - ky, k) : yn;
        const size_t row_start = (size_t)y * (size_t)ow;
        uint32_t *out = s_big + row_start;
        uint8_t *coverage = s_sprite_coverage + row_start;
        /* Integer scaling repeats rows when both raster samples stay the same.
         * Character glide is applied after this pass at output resolution. */
        if (keep_overscan && yn == previous_native_y && moved == previous_moved_y) {
            memcpy(out, out - ow, (size_t)ow * sizeof(*out));
            if (!glide) {
                memcpy(coverage, coverage - ow, (size_t)ow);
            } else if (layered_row) {
                memcpy(s_big_op + row_start, s_big_op + row_start - ow, (size_t)ow);
            }
            continue;
        }
        previous_native_y = yn;
        previous_moved_y = moved;
        if (keep_overscan && !glide) memset(coverage, 0, (size_t)ow);
        if (!layered_row) {
            const uint32_t *row = native + yn * NES_W;
            for (int x = 0; x < ow; ++x) out[x] = row[s_col_native[x]];
            if (keep_overscan && yn >= s_top && yn <= last) {
                const uint8_t *at = s_layer_at + yn * NES_W;
                const uint8_t *op = opaque + yn * NES_W;
                for (int x = 0; x < ow; ++x) {
                    const int sx = s_col_native[x];
                    if (at[sx] == 1 || (at[sx] == 2 && !op[sx])) coverage[x] = DD2_SPRITE_VISIBLE;
                }
            }
            continue;
        }
        int by = clampi(moved, s_top, last);
        const uint32_t *bg = s_bg + by * NES_W;
        const uint8_t *op = opaque + by * NES_W;
        int sy = move ? moved : yn;
        bool sprites = !glide && yn <= last && sy >= s_top && sy <= last;
        if (glide) {
            uint8_t *o = s_big_op + (size_t)y * (size_t)ow;
            for (int x = 0; x < ow; ++x) o[x] = op[s_col_bg[x]];
        }
        const uint8_t *at = s_layer_at + (sprites ? sy : 0) * NES_W;
        const uint32_t *sc = s_layer + (sprites ? sy : 0) * NES_W;
        for (int x = 0; x < ow; ++x) {
            int bx = s_col_bg[x];
            uint32_t px = bg[bx];
            if (sprites) {
                int sx = move ? s_col_moved[x] : s_col_native[x];
                if (sx >= 0 && sx < NES_W && (at[sx] == 1 || (at[sx] == 2 && !op[bx]))) {
                    px = sc[sx];
                    if (keep_overscan) coverage[x] = DD2_SPRITE_VISIBLE;
                }
            }
            out[x] = px;
        }
    }
    if (glide)
        char_draw(s_big, s_big_op, ow, oh, k, c, fx, fy, s_top, last, keep_overscan ? view : NULL);
    if (!intro) dd2_story_draw_card(s_big, ow, oh, k);
    *width = ow;
    *height = oh;
    return s_big;
}

static const uint32_t *present(void *ctx, int *width, int *height)
{
    (void)ctx;
    const bool wide = dd2_widescreen_active();
    Dd2WorldView view = { .camera = -1 };
    const uint32_t *pixels = present_dd2(width, height, wide, &view);
    if (!wide || (s_roster && s_roster_seen == (1u << DD2_CHARACTER_COUNT) - 2u))
        return pixels;

    if (!pixels) {
        pixels = cyc_frame_argb();
        *width = NES_W;
        *height = NES_H;
    }
    const int pitch = *width;
    const uint32_t *composed = dd2_widescreen_compose(pixels, width, *height, s_scale, &view, s_bg);
    if (composed == pixels && view.sprite_coverage) {
        const int crop_left = view.crop_left * view.scale;
        *width = pitch - crop_left - view.crop_right * view.scale;
        for (int y = 0; y < *height; ++y)
            memmove(s_big + (size_t)y * *width, s_big + (size_t)y * pitch + crop_left,
                    (size_t)*width * sizeof(*s_big));
    }
    return composed;
}

static void present_phase(void *ctx, double phase)
{
    (void)ctx;
    s_phase = phase;
}

/* ---- settings ---- */
static bool parse_crop(const char *s, Crop *out)
{
    int t, b, l, r;
    char tail;
    if (!s || sscanf(s, "%d,%d,%d,%d%c", &t, &b, &l, &r, &tail) != 4) return false;
    if (t < 0 || b < 0 || l < 0 || r < 0 || t > CROP_MAX || b > CROP_MAX || l > CROP_MAX || r > CROP_MAX)
        return false;
    out->top = t; out->bottom = b; out->left = l; out->right = r;
    return true;
}

static void load_setting(void *ctx, const char *key, const char *value)
{
    (void)ctx;
    int v = atoi(value);
    if      (!strcmp(key, "OverscanTop"))    s_crop_saved.top = clampi(v, 0, CROP_MAX);
    else if (!strcmp(key, "OverscanBottom")) s_crop_saved.bottom = clampi(v, 0, CROP_MAX);
    else if (!strcmp(key, "OverscanLeft"))   s_crop_saved.left = clampi(v, 0, CROP_MAX);
    else if (!strcmp(key, "OverscanRight"))  s_crop_saved.right = clampi(v, 0, CROP_MAX);
    else if (!strcmp(key, "SmoothCamera"))   s_smooth = s_smooth_saved = clampi(v, 0, SMOOTH_MODES - 1);
    else if (!strcmp(key, "HudSplitFix"))    s_split = s_split_saved = v != 0;
    else if (!strcmp(key, "PresentRate"))    s_present_rate = s_rate_saved = clampi(v, 0, 1000);
    else if (!strcmp(key, "PresentScale"))   s_scale = s_scale_saved = clampi(v, 1, 6);
    else if (!strcmp(key, "CharSmooth"))     s_charsmooth = s_charsmooth_saved = v != 0;
    else if (!strcmp(key, "NoSpriteLimit"))  s_unlimit = s_unlimit_saved = v != 0;
    else if (!strcmp(key, "SmoothEase"))     s_ease = s_ease_saved = v != 0;
    else if (!strcmp(key, "SmoothMargin"))   s_margin = s_margin_saved = clampi(v, 1, DD2_SMOOTH_MARGIN_MAX);
    s_crop = s_crop_saved;
}

static void save_settings(void *ctx, FILE *f)
{
    (void)ctx;
    fprintf(f, "OverscanTop = %d\n", s_crop_saved.top);
    fprintf(f, "OverscanBottom = %d\n", s_crop_saved.bottom);
    fprintf(f, "OverscanLeft = %d\n", s_crop_saved.left);
    fprintf(f, "OverscanRight = %d\n", s_crop_saved.right);
    fprintf(f, "SmoothCamera = %d\n", s_smooth_saved);
    fprintf(f, "HudSplitFix = %d\n", s_split_saved);
    fprintf(f, "SmoothMargin = %d\n", s_margin_saved);
    fprintf(f, "SmoothEase = %d\n", s_ease_saved);
    fprintf(f, "NoSpriteLimit = %d\n", s_unlimit_saved);
    fprintf(f, "CharSmooth = %d\n", s_charsmooth_saved);
    fprintf(f, "PresentRate = %d\n", s_rate_saved);
    fprintf(f, "PresentScale = %d\n", s_scale_saved);
}

/* ---- per frame ---- */
static FILE *s_log;
static FILE *s_oam_log;   /* --oam-log: the frame's 64 OAM entries */

static void restart(void)
{
    s_wide_camera = s_wide_previous = -1;
    s_wide_band = NULL;
    s_wide_returning = false;
    dd2_wide_sprites_clear();
    wide_char_frame(false);
    s_prev_x = s_prev_y = -1;
    dd2_smooth_set_margin(&s_smx, s_margin, s_ease);
    dd2_smooth_set_margin(&s_smy, s_margin, s_ease);
    dd2_smooth_reset(&s_smx);
    dd2_smooth_reset(&s_smy);
    s_ox = s_oy = 0;
    s_hud_n = s_hud_head = 0;
    s_hud_steady = -1;
}

static void power_on(void *ctx)
{
    (void)ctx;
    s_frame = 0;
    s_roster_seen = s_roster_id = s_roster_ticks = 0;
    restart();
    if (s_log) { fprintf(s_log, "# power on\n"); fflush(s_log); }
}

static void state_loaded(void *ctx)
{
    (void)ctx;
    restart();
    dd2_character_restore_sprites();
    dd2_story_restore_intro();
    if (s_log) { fprintf(s_log, "# state loaded at frame %ld\n", s_frame); fflush(s_log); }
}

static int wrap_step(int d, int span) { d %= span; if (d < 0) d += span; return d >= span / 2 ? d - span : d; }

static void frame_end(void *ctx)
{
    (void)ctx;
    dd2_story_sync_intro();
    dd2_story_tick_card();
    long f = s_frame++;

    static bool capture_on;
    s_phase = 0;
    s_extras.present_rate = (unsigned)s_present_rate;
    oam_direction();
    if (!capture_on) {
        cyc_render_capture_background(true);   /* whole from the next frame */
        capture_on = true;
    }

    find_playfield();
    steady_hud();
    bool on = s_top >= 0;
    int x = cyc_render_line_scroll_x(s_line);
    int y = cyc_render_line_scroll_y(s_line) - (s_line - s_top);   /* the playfield's top row */
    if (on) y = ((y % SCROLL_H) + SCROLL_H) % SCROLL_H;

    /* Frame-end RAM anchors the world page, but can lead the rendered PPU
     * scroll while a new column is queued. Use the raster's nearest position
     * on that page and reject jumps before admitting terrain. */
    enum { MAX_CAMERA_STEP = 8 };
    const uint8_t *ram = cyc_cpu_ram();
    const int world_camera = ram[0xd0] | ram[0xd1] << 8;
    const int world_step = world_camera - s_wide_previous;
    const int raster_offset = wrap_step(x - s_wide_previous, NES_W);
    const int world_y = ram[0xd2] | ram[0xd3] << 8;
    const int area = ram[0x422];
    const bool wide = dd2_widescreen_active();
    const bool heliport = wide && area == DD2_HELIPORT_AREA;
    const uint8_t wave = ram[0x423];
    enum { FLIGHT_FIRST_WAVE = 8, FLIGHT_LAST_WAVE = 12, FLIGHT_GROUND_TOP = 74,
           TAKEOFF_FIRST_WAVE = 21 };
    const bool heliport_roof = heliport && world_y == NES_H;
    const bool flight = heliport_roof && wave >= FLIGHT_FIRST_WAVE && wave <= FLIGHT_LAST_WAVE;
    const bool takeoff = heliport_roof && wave >= TAKEOFF_FIRST_WAVE;
    /* The helicopter scene scrolls the sky separately. Remove the line
     * where the ground starts before interpreting its raster position. */
    const int ground_y = on && heliport ? (y - s_top + SCROLL_H) % SCROLL_H : y;
    s_wide_top = flight && s_top < FLIGHT_GROUND_TOP ? FLIGHT_GROUND_TOP : s_top;
    const bool vertical = dd2_world_view_scrolls_vertically(area);
    const int raster_y = (NES_H + SCROLL_H - world_y % SCROLL_H) % SCROLL_H;
    /* Unwrap the displayed Y around the camera in RAM. The elevator spans
     * a full PPU wrap and RAM can be a step ahead of the picture. */
    const int vertical_offset = wrap_step(raster_y - ground_y, SCROLL_H);
    const int camera_y = vertical ? world_y + vertical_offset : world_y;
    const bool y_aligned = vertical ? abs(vertical_offset) <= MAX_CAMERA_STEP : y == raster_y;
    const Dd2WorldBand *band = NULL;
    /* The takeoff scroll is scripted independently of the world camera.
     * Keep the whole native shot in place through the end of that scene. */
    if (wide && on && x >= 0 && x < NES_W && y_aligned && s_hud == 186 && !takeoff)
        band = dd2_world_view_band(area, camera_y);
    const bool same_scene = band && s_wide_band &&
                            (band == s_wide_band || (vertical && s_wide_band->area == area));
    const bool continuous = same_scene && s_wide_previous >= 0 &&
                            world_step >= -MAX_CAMERA_STEP && world_step <= MAX_CAMERA_STEP &&
                            raster_offset >= -MAX_CAMERA_STEP && raster_offset <= MAX_CAMERA_STEP;
    s_wide_camera = continuous ? s_wide_previous + raster_offset : -1;
    s_wide_previous = band ? world_camera : -1;
    s_wide_camera_y = camera_y;

    int dx = on && s_prev_x >= 0 ? wrap_step(x - s_prev_x, 256) : 0;
    if (!same_scene) s_wide_returning = false;
    else {
        const int ground_step = heliport ? world_step : dx;
        if (ground_step) s_wide_returning = ground_step < 0;
    }
    s_wide_band = band;
    int dy = on && s_prev_y >= 0 ? wrap_step(y - s_prev_y, SCROLL_H) : 0;
    s_prev_x = on ? x : -1;
    s_prev_y = on ? y : -1;
    s_ox = dd2_smooth_frame(&s_smx, on, dx);
    s_oy = dd2_smooth_frame(&s_smy, on, dy);
    char_frame(on, dx, dy);
    wide_char_frame(s_wide_camera >= 0 && s_charsmooth);
    if (s_roster) roster_frame();

    if (s_oam_log) {
        const uint8_t *oam = cyc_render_oam();
        fprintf(s_oam_log, "%ld", f);
        for (int i = 0; i < 64; ++i)
            fprintf(s_oam_log, " %02x%02x%02x%02x", oam[i * 4], oam[i * 4 + 1], oam[i * 4 + 2], oam[i * 4 + 3]);
        fputc('\n', s_oam_log);
    }
    if (!s_log) return;
    if (!on) { fprintf(s_log, "%6ld  off\n", f); fflush(s_log); return; }

    /* OAM extent, as billy_x.lua: Y < $EF counts as on screen. */
    const uint8_t *oam = cyc_render_oam();
    int n = 0, minx = 255, maxx = 0;
    for (int i = 0; i < 64; ++i) {
        if (oam[i * 4] >= 0xEF) continue;
        int sx = oam[i * 4 + 3];
        ++n;
        if (sx < minx) minx = sx;
        if (sx > maxx) maxx = sx;
    }
    if (!n) { minx = -1; maxx = -1; }
    /* Pixels of sprites the 8-per-line limit dropped this frame (what
     * NoSpriteLimit draws back). */
    int dropped = s_hud - s_top >= 8 ? sprite_layers(s_top, s_hud - 1, true) : 0;
    fprintf(s_log, "%6ld  %4d  %+3d  %4d  %3d  %4d  %4d  %+2d  %3d  %+3d  %+2d  %3d  %4d  %d\n",
            f, x, dx, cyc_render_line_scroll_x(HUD_SAMPLE_LINE), n, minx, maxx, s_ox, y, dy, s_oy, s_hud,
            dropped, s_unlimit);
    fflush(s_log);
}

/* ---- options ---- */
static const CycHostOption s_options[] = {
    { "--scroll-log",    true, "FILE: log the playfield scroll and sprite extent every frame" },
    { "--character-gallery", false, "Capture the six P1 palettes using tools/test_characters.py" },
    { "--oam-log",       true, "FILE: the frame's 64 sprite entries (Y tile attr X, hex) every frame" },
    { "--scroll-line",   true, "N: playfield line the scroll log samples (default 100)" },
    { "--overscan",      true, "T,B,L,R: crop this many pixels for this run (overrides config.ini)" },
    { "--smooth",        true, "0|1|2: camera smoothing off / background / playfield for this run" },
    { "--hud-split-fix", true, "0|1: steady the HUD split line for this run" },
    { "--smooth-margin", true, "N: smoothing margin in px, 1-12 (default 3; crops this much more)" },
    { "--smooth-ease",   true, "0|1: ease the camera's speed in and out (default 0)" },
    { "--present-rate",  true, "N: pictures per second, e.g. 120 or 240 (0: one per machine frame)" },
    { "--present-scale", true, "K: picture scale 1-6 (default 4; 1 = the NES size, whole-pixel motion only)" },
    { "--char-smooth",   true, "0|1: glide characters between the game's 30 Hz positions" },
    { "--no-sprite-limit", true, "0|1: also draw the sprites the 8-per-line limit drops (no flicker)" },
};

static bool option(void *ctx, const char *name, const char *value)
{
    (void)ctx;
    if (!strcmp(name, "--character-gallery")) { s_roster = true; return true; }
    if (!strcmp(name, "--scroll-log")) {
        if (s_log) fclose(s_log);
        s_log = fopen(value, "w");
        if (!s_log) { perror(value); return false; }
        fprintf(s_log, "# frame  scrollX  dx  hudX  sprites  left  right  shiftX  scrollY  dy  shiftY  hudLine  droppedPx  noLimit\n");
        fflush(s_log);
        return true;
    }
    if (!strcmp(name, "--oam-log")) {
        if (s_oam_log) fclose(s_oam_log);
        s_oam_log = fopen(value, "w");
        if (!s_oam_log) { perror(value); return false; }
        return true;
    }
    if (!strcmp(name, "--scroll-line")) {
        char *end;
        long v = strtol(value, &end, 10);
        if (*end || v < 1 || v >= NES_H - 1) return false;
        s_line = (int)v;
        return true;
    }
    if (!strcmp(name, "--overscan")) return parse_crop(value, &s_crop);
    if (!strcmp(name, "--present-rate") || !strcmp(name, "--present-scale")) {
        char *end;
        long v = strtol(value, &end, 10);
        bool rate = name[10] == 'r';
        if (*end || v < (rate ? 0 : 1) || v > (rate ? 1000 : 6)) return false;
        if (rate) s_present_rate = (int)v;
        else s_scale = (int)v;
        s_extras.present_rate = (unsigned)s_present_rate;
        return true;
    }
    if (!strcmp(name, "--smooth-margin")) {
        char *end;
        long v = strtol(value, &end, 10);
        if (*end || v < 1 || v > DD2_SMOOTH_MARGIN_MAX) return false;
        s_margin = (int)v;
        return true;
    }
    if (!strcmp(name, "--char-smooth")) {
        if (strcmp(value, "0") && strcmp(value, "1")) return false;
        s_charsmooth = value[0] == '1';
        return true;
    }
    if (!strcmp(name, "--smooth-ease") || !strcmp(name, "--no-sprite-limit")) {
        if (strcmp(value, "0") && strcmp(value, "1")) return false;
        if (name[2] == 's') s_ease = value[0] == '1';
        else s_unlimit = value[0] == '1';
        return true;
    }
    if (!strcmp(name, "--smooth") || !strcmp(name, "--hud-split-fix")) {
        bool smooth = name[2] == 's';
        int max = smooth ? SMOOTH_MODES - 1 : 1;
        if (strlen(value) != 1 || value[0] < '0' || value[0] > '0' + max) return false;
        if (smooth) s_smooth = value[0] - '0';
        else s_split = value[0] - '0';
        return true;
    }
    return false;
}

/* ---- the in-game menu (recomp-ui runtime menu, when the build has it) ----
 * Rows in two sections of their own. A change applies at once and is saved
 * to config.ini [Game] like the keys above (it also replaces a value given
 * on the command line for this run). */
#ifdef CYC_WITH_RECOMP_UI
#include "recomp_runtime_ui.h"

static const char *const SMOOTH_CHOICES[] = { "Off", "Scenery only", "Scenery and characters" };
static const char *const RATE_CHOICES[] = { "60 (off)", "120", "180", "240" };
static const int RATE_VALUES[] = { 0, 120, 180, 240 };
static const char *const CROP_CHOICES[] = { "Off", "Standard", "More", "Custom (config.ini)" };
static const Crop CROP_PRESETS[] = { { 0, 0, 0, 0 }, { 8, 10, 8, 8 }, { 12, 12, 12, 12 } };

static const RecompRuntimeUiItem s_menu[] = {
    { "dd2.smooth", "Smooth scrolling", "Camera smoothing",
      "Glides the scenery between the game's 2-pixel camera steps. 'Scenery and characters' moves the sprites "
      "with the camera too (best with Character glide on).",
      RECOMP_RUNTIME_UI_CHOICE, 0, 2, 1, SMOOTH_CHOICES, 3, NULL },
    { "dd2.glide", "Smooth scrolling", "Character glide",
      "Characters glide between the game's 30 Hz positions instead of hopping. Never ahead of the game, at most "
      "1/30 s behind. Also removes sprite flicker.",
      RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, NULL, 0, NULL },
    { "dd2.rate", "Smooth scrolling", "Pictures per second",
      "Extra pictures between the NES's 60 frames: the camera and characters move a fraction of a pixel in each. "
      "Pick your monitor's refresh rate or lower (180 suits 240 Hz FreeSync).",
      RECOMP_RUNTIME_UI_CHOICE, 0, 3, 1, RATE_CHOICES, 4, RATE_VALUES },
    { "dd2.unlimit", "Picture", "No sprite flicker",
      "Draws every sprite every frame instead of the NES's 8 per line, in one fixed order.",
      RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, NULL, 0, NULL },
    { "dd2.hudfix", "Picture", "Steady HUD line",
      "Stops the black notch above the HUD from shaking.",
      RECOMP_RUNTIME_UI_BOOL, 0, 1, 1, NULL, 0, NULL },
    { "dd2.crop", "Picture", "Edge crop",
      "Hides the screen edges where the NES draws scrolling garbage. Standard: 8 pixels (10 at the bottom).",
      RECOMP_RUNTIME_UI_CHOICE, 0, 3, 1, CROP_CHOICES, 4, NULL },
};

static bool key_is(const RecompRuntimeUiItem *it, const char *k) { return it->key && !strcmp(it->key, k); }

static int crop_preset(void)
{
    for (int i = 0; i < 3; ++i) {
        const Crop *c = &CROP_PRESETS[i];
        if (s_crop.top == c->top && s_crop.bottom == c->bottom && s_crop.left == c->left && s_crop.right == c->right)
            return i;
    }
    return 3;
}

static int menu_get(void *ctx, const RecompRuntimeUiItem *it, int *out)
{
    (void)ctx;
    if (key_is(it, "dd2.smooth")) *out = s_smooth;
    else if (key_is(it, "dd2.glide")) *out = s_charsmooth;
    else if (key_is(it, "dd2.rate")) {
        *out = 0;
        for (int i = 0; i < 4; ++i) if (RATE_VALUES[i] == s_present_rate) *out = RATE_VALUES[i];
    }
    else if (key_is(it, "dd2.unlimit")) *out = s_unlimit || s_charsmooth;
    else if (key_is(it, "dd2.hudfix")) *out = s_split;
    else if (key_is(it, "dd2.crop")) *out = crop_preset();
    else return 0;
    return 1;
}

static int menu_set(void *ctx, const RecompRuntimeUiItem *it, int v)
{
    (void)ctx;
    if (key_is(it, "dd2.smooth")) s_smooth = s_smooth_saved = clampi(v, 0, SMOOTH_MODES - 1);
    else if (key_is(it, "dd2.glide")) s_charsmooth = s_charsmooth_saved = v != 0;
    else if (key_is(it, "dd2.rate")) {
        s_present_rate = s_rate_saved = clampi(v, 0, 1000);
        s_extras.present_rate = (unsigned)s_present_rate;
    }
    else if (key_is(it, "dd2.unlimit")) s_unlimit = s_unlimit_saved = v != 0;
    else if (key_is(it, "dd2.hudfix")) s_split = s_split_saved = v != 0;
    else if (key_is(it, "dd2.crop")) {
        if (v < 0 || v > 2) return 0;              /* Custom: edit config.ini */
        s_crop = s_crop_saved = CROP_PRESETS[v];
    }
    else return 0;
    return 1;
}

static int menu_enabled(void *ctx, const RecompRuntimeUiItem *it)
{
    (void)ctx;
    if (key_is(it, "dd2.unlimit")) return !s_charsmooth;  /* glide always draws every sprite */
    return 1;
}

static const RecompRuntimeUiCallbacks s_menu_callbacks = {
    .get_value = menu_get, .set_value = menu_set, .is_enabled = menu_enabled,
};
#define DD2_MENU_ITEMS     s_menu
#define DD2_MENU_COUNT     (sizeof(s_menu) / sizeof(s_menu[0]))
#define DD2_MENU_CALLBACKS (&s_menu_callbacks)
#else
#define DD2_MENU_ITEMS     NULL
#define DD2_MENU_COUNT     0
#define DD2_MENU_CALLBACKS NULL
#endif

static CycHostExtras s_extras = {
    .present       = present,
    .load_setting  = load_setting,
    .save_settings = save_settings,
    .power_on      = power_on,
    .frame_end     = frame_end,
    .options       = s_options,
    .option_count  = sizeof(s_options) / sizeof(s_options[0]),
    .option        = option,
    .state_loaded  = state_loaded,
    .present_phase = present_phase,
    .menu_items      = DD2_MENU_ITEMS,
    .menu_item_count = DD2_MENU_COUNT,
    .menu_callbacks  = DD2_MENU_CALLBACKS,
};

const CycHostExtras *cyc_host_extras(void)
{
#if defined(_WIN32) && defined(CYC_WITH_SDL)
    /* Set the process default before the launcher opens controllers. Keep it
     * across SDL shutdown and reinitialization when entering the game. On the
     * bundled SDL2, Raw Input can lose Xbox Bluetooth buttons. */
    SDL_setenv(SDL_HINT_JOYSTICK_RAWINPUT, "0", 0);
#endif
    return &s_extras;
}
