#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { DD2_WIDE_SPRITE_ACTORS = 2 };

typedef struct {
    int16_t x;
    uint8_t y, tile, attributes, actor;
} Dd2WideSprite;

void dd2_wide_sprites_enable(bool enabled);
void dd2_wide_sprites_clear(void);
const Dd2WideSprite *dd2_wide_sprites_visible(size_t *count);
