#pragma once

#include "dd2_wide_sprites.h"

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int camera, top, bottom;
    int scale, crop_left, crop_top;
    int shift_x, shift_y;
    int sprite_shift_x[DD2_WIDE_SPRITE_ACTORS], sprite_shift_y[DD2_WIDE_SPRITE_ACTORS];
    bool sprite_glide, reverse_sprite_priority;
} Dd2WorldView;

/* Anchor verified playfield rows and fill their margins. Other rows and
 * frames that fail validation retain the centered DD2 picture. */
bool dd2_world_view_expand(uint32_t *picture, int width, int height, int center_width,
                           const Dd2WorldView *view, const uint32_t *background);
