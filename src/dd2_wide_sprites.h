#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { DD2_WIDE_SPRITE_ACTORS = 6 };

typedef struct {
    int16_t x;
    uint8_t y, tile, attributes, actor, fighter;
} Dd2WideSprite;

typedef struct {
    int world_x, world_y, camera_x, camera_y;
    uint8_t id;
    bool active, shared_glide;
} Dd2WideActorFrame;

void dd2_wide_sprites_enable(bool enabled);
void dd2_wide_sprites_clear(void);
void dd2_wide_sprites_grab_piece(unsigned holder, int x, int y, uint8_t tile, uint8_t attributes);
const Dd2WideSprite *dd2_wide_sprites_visible(size_t *count);
const Dd2WideActorFrame *dd2_wide_sprites_actors(void);
