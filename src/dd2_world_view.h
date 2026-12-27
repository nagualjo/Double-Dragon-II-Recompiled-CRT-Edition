#pragma once

#include "dd2_wide_sprites.h"

#include <stdbool.h>
#include <stdint.h>

enum { DD2_TURF_AREA = 0, DD2_HELIPORT_AREA = 1, DD2_UNDERSEA_AREA = 3,
       DD2_FOREST_AREA = 5, DD2_MANSION_AREA = 6, DD2_ILLUSION_AREA = 12, DD2_SPRITE_VISIBLE = 2 };

typedef struct {
    int area, camera_y, first_page, pages;
} Dd2WorldBand;

typedef struct {
    const Dd2WorldBand *band;
    int camera, camera_y, top, bottom;
    int scale, crop_left, crop_right, crop_top;
    int shift_x, shift_y;
    const uint8_t *sprite_coverage;
    int sprite_shift_x[DD2_WIDE_SPRITE_ACTORS], sprite_shift_y[DD2_WIDE_SPRITE_ACTORS];
    bool sprite_glide, sprite_native_palette, reverse_sprite_priority, repair_seams;
} Dd2WorldView;

static inline bool dd2_world_view_scrolls_vertically(int area)
{
    return area == DD2_TURF_AREA || area == DD2_HELIPORT_AREA ||
           area == DD2_UNDERSEA_AREA || area == DD2_FOREST_AREA || area == DD2_ILLUSION_AREA;
}

const Dd2WorldBand *dd2_world_view_band(int area, int camera_y);
int dd2_world_view_left(int centered_world_left, int world_width, int width);

/* Anchor verified playfield rows and join them to the decoded terrain.
 * The native source includes the horizontal overscan. */
bool dd2_world_view_expand(uint32_t *picture, int width, int height, int center_width,
                          const Dd2WorldView *view, const uint32_t *background,
                          const uint32_t *native);
