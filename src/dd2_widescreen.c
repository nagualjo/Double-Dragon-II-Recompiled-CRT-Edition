#include "dd2_widescreen.h"
#include "dd2_wide_sprites.h"

#include "cyc_host_extras.h"
#include "cyc_mod.h"
#include "cyc_video.h"
#include "mod_runtime.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLUGIN_ID "dd2.widescreen"
#define WAVE_SPAWN_ID "dd2.widescreen.street-spawn"

enum {
    WAVE_SPAWN = 0x93b4, AREA = 0x0422, WAVE = 0x0423, CAMERA_X = 0xd0, CAMERA_Y = 0xd2,
    CAMERA_MIN_X = 0x04a8, CAMERA_MAX_X = 0x04aa, ACTOR_ID = 0xbf,
    ACTOR_STATE = 0x43, X_LOW = 0x77, X_HIGH = 0x80, Z_LOW = 0xad, Z_HIGH = 0xb6,
    WILLIAMS = 0x02, ROPER = 0x03, LINDA = 0x04, CHIN = 0x09, NINJA = 0x0f,
    NATIVE_W = 256, NATIVE_H = 240
};

static bool enabled;
static uint32_t *canvas;
static size_t capacity;

static int wide_width(int height)
{
    return 2 * ((height * 8 + 4) / 9);
}

static int ram_word(uint16_t lo, uint16_t hi)
{
    return cyc_mod_peek(lo) | cyc_mod_peek(hi) << 8;
}

static int place_wave_enemy(uint16_t pc)
{
    if (!dd2_widescreen_active() || cyc_mod_prg_offset(pc) != 0x193b4) return 0;
    const int area = cyc_mod_peek(AREA);

    CycModRegs regs;
    cyc_mod_regs(&regs);
    if (regs.x >= 2) return 0;
    const int actor = regs.x + 2;
    const unsigned wave = cyc_mod_peek(WAVE);
    const unsigned id = cyc_mod_peek(ACTOR_ID + actor);
    const int z = ram_word(Z_LOW + actor, Z_HIGH + actor);
    const bool street_wave = area == 0 && z == 0 &&
                             (((wave == 0 || wave == 7) && id == WILLIAMS) || (wave == 3 && id == ROPER));
    const bool undersea_wave = area == DD2_UNDERSEA_AREA && wave == 0 && id == ROPER && z == 496;
    const bool forest_wave = area == DD2_FOREST_AREA && wave == 0 && id == LINDA && z == 224;
    const bool chin_wave = area == DD2_ILLUSION_AREA && wave == 0 && id == CHIN && z == 256;
    const bool ninja_wave = area == DD2_ILLUSION_AREA && wave == 16 && id == NINJA && z == 64;
    if ((!street_wave && !undersea_wave && !forest_wave && !chin_wave && !ninja_wave) ||
        cyc_mod_peek(ACTOR_STATE + actor)) return 0;

    const int camera_y = ram_word(CAMERA_Y, CAMERA_Y + 1);
    if ((street_wave && camera_y != 0) || (undersea_wave && camera_y != 2 * NATIVE_H) ||
        (forest_wave && camera_y != NATIVE_H) || (ninja_wave && camera_y != 0)) return 0;
    const Dd2WorldBand *band = dd2_world_view_band(area, camera_y);
    if (!band) return 0;
    const int world_start = band->first_page * NATIVE_W;
    const int world_end = world_start + band->pages * NATIVE_W;

    /* The opening camera can still be sliding toward the bounds its script
     * just installed. Use the intended arena, including its level edges. */
    const int minimum = ram_word(CAMERA_MIN_X, CAMERA_MIN_X + 1);
    const int maximum = ram_word(CAMERA_MAX_X, CAMERA_MAX_X + 1);
    if (minimum > maximum || maximum > world_end - NATIVE_W) return 0;
    int camera = ram_word(CAMERA_X, CAMERA_X + 1);
    if (camera < minimum) camera = minimum;
    if (camera > maximum) camera = maximum;

    const int native_x = ram_word(X_LOW + actor, X_HIGH + actor);
    const bool enter_left = native_x < camera + NATIVE_W / 2;
    const int width = wide_width(NATIVE_H);
    const int edge = dd2_world_view_left(camera - (width - NATIVE_W) / 2, world_end, width);
    /* Spawn past the uncropped canvas so reducing overscan cannot reveal
     * a whole enemy at once. The Ninja pair keeps its native spacing. */
    const int clearance = 16 + regs.x * (ninja_wave ? 24 : 32);
    int x = enter_left ? edge - clearance : edge + width + clearance;
    if (x < world_start + 16) x = world_start + 16;
    if (x > world_end - 16) x = world_end - 16;
    /* The first forest floor clamps this lane before the next ledge.
     * Preserve the script's 24-pixel separation within the walkable span. */
    if (forest_wave) x = 302 - (1 - regs.x) * 24;
    if (enter_left ? x >= native_x : x <= native_x) return 0;

    cyc_mod_poke((uint16_t)(X_LOW + actor), (uint8_t)x);
    cyc_mod_poke((uint16_t)(X_HIGH + actor), (uint8_t)(x >> 8));
    return 0;
}

static void reset_widescreen(void)
{
    if (enabled) cyc_video_set_mode(NES_VIDEO_STOCK);
    enabled = false;
    dd2_wide_sprites_enable(false);
    nes_mod_set_function_hook_enabled(WAVE_SPAWN_ID, 0);
    free(canvas);
    canvas = NULL;
    capacity = 0;
}

static void enable_widescreen(void)
{
    enabled = true;
    dd2_wide_sprites_enable(true);
    nes_mod_set_function_hook_enabled(WAVE_SPAWN_ID, 1);
    cyc_video_set_mode(NES_VIDEO_16_9);
}

NES_MOD_CONSTRUCTOR(register_dd2_widescreen)
{
    if (!nes_mod_register_function_entry_plugin(WAVE_SPAWN_ID, WAVE_SPAWN, place_wave_enemy) ||
        !nes_mod_register_reset_callback(reset_widescreen) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "DD2 widescreen wave entries are local to this session.") ||
        !nes_mod_register_activation_plugin(PLUGIN_ID, enable_widescreen)) {
        fprintf(stderr, "[DD2] Could not register %s. Widescreen unavailable.\n", PLUGIN_ID);
    }
}

bool dd2_widescreen_active(void)
{
    return enabled && cyc_video_width() > 256;
}

const uint32_t *dd2_widescreen_compose(const uint32_t *pixels, int *width,
                                      int height, int scale, const Dd2WorldView *view,
                                      const uint32_t *background)
{
    if (!pixels || *width <= 0 || height <= 0 || scale <= 0 || height % scale ||
        height > CYC_PRESENT_MAX_DIMENSION || *width > CYC_PRESENT_MAX_DIMENSION) {
        return pixels;
    }

    /* Round the 16:9 width to an even logical pixel count before scaling.
     * Cropping the height changes the canvas width, not the pixel shape. */
    const int logical_height = height / scale;
    const int canvas_width = wide_width(logical_height) * scale;
    const int crop_left = view->sprite_coverage ? view->crop_left * scale : 0;
    const int crop_right = view->sprite_coverage ? view->crop_right * scale : 0;
    const int stock_width = *width - crop_left - crop_right;
    if (stock_width <= 0 || canvas_width <= stock_width ||
        canvas_width > CYC_PRESENT_MAX_DIMENSION) return pixels;

    const size_t pitch = (size_t)canvas_width;
    const size_t needed = pitch * (size_t)height;
    if (needed > capacity) {
        uint32_t *next = realloc(canvas, needed * sizeof(*canvas));
        if (!next) return pixels;
        canvas = next;
        capacity = needed;
    }

    const size_t left = (pitch - (size_t)stock_width) / 2;
    for (int y = 0; y < height; ++y) {
        uint32_t *row = canvas + (size_t)y * pitch;
        for (size_t x = 0; x < left; ++x) row[x] = 0xff000000u;
        memcpy(row + left, pixels + (size_t)y * *width + crop_left, (size_t)stock_width * sizeof(*pixels));
        for (size_t x = left + stock_width; x < pitch; ++x) row[x] = 0xff000000u;
    }

    if (view->sprite_coverage)
        dd2_world_view_expand(canvas, canvas_width, height, stock_width, view, background, pixels);

    *width = canvas_width;
    return canvas;
}
