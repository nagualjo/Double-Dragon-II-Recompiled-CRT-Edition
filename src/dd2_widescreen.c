#include "dd2_widescreen.h"
#include "dd2_wide_sprites.h"

#include "cyc_host_extras.h"
#include "cyc_video.h"
#include "mod_runtime.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLUGIN_ID "dd2.widescreen"

static bool enabled;
static uint32_t *canvas;
static size_t capacity;

static void reset_widescreen(void)
{
    if (enabled) cyc_video_set_mode(NES_VIDEO_STOCK);
    enabled = false;
    dd2_wide_sprites_enable(false);
    free(canvas);
    canvas = NULL;
    capacity = 0;
}

static void enable_widescreen(void)
{
    enabled = true;
    dd2_wide_sprites_enable(true);
    cyc_video_set_mode(NES_VIDEO_16_9);
}

NES_MOD_CONSTRUCTOR(register_dd2_widescreen)
{
    if (!nes_mod_register_reset_callback(reset_widescreen) ||
        !nes_mod_register_local_only_plugin(PLUGIN_ID, "DD2 widescreen is a local display option.") ||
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
    const int wide_width = 2 * ((logical_height * 8 + 4) / 9) * scale;
    if (wide_width <= *width || wide_width > CYC_PRESENT_MAX_DIMENSION) return pixels;

    const size_t pitch = (size_t)wide_width;
    const size_t needed = pitch * (size_t)height;
    if (needed > capacity) {
        uint32_t *next = realloc(canvas, needed * sizeof(*canvas));
        if (!next) return pixels;
        canvas = next;
        capacity = needed;
    }

    const size_t stock_width = (size_t)*width;
    const size_t left = (pitch - stock_width) / 2;
    for (int y = 0; y < height; ++y) {
        uint32_t *row = canvas + (size_t)y * pitch;
        for (size_t x = 0; x < left; ++x) row[x] = 0xff000000u;
        memcpy(row + left, pixels + (size_t)y * stock_width, stock_width * sizeof(*pixels));
        for (size_t x = left + stock_width; x < pitch; ++x) row[x] = 0xff000000u;
    }

    if (view->camera >= 0)
        dd2_world_view_expand(canvas, wide_width, height, *width, view, background);

    *width = wide_width;
    return canvas;
}
