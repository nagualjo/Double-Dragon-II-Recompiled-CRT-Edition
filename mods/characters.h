#pragma once

#include <stdbool.h>
#include <stdint.h>

/* Stable IDs stored in CPU RAM and therefore in save states. */
enum {
    DD2_CHARACTER_ORIGINAL = 0,
    DD2_CHARACTER_LINDA,
    DD2_CHARACTER_CHIN,
    DD2_CHARACTER_NINJA,
    DD2_CHARACTER_ABOBO,
    DD2_CHARACTER_BURNOV,
    DD2_CHARACTER_RIGHT_ARM,
    DD2_CHARACTER_COUNT
};

#ifdef __cplusplus
extern "C" {
#endif

uint8_t dd2_character_selected(unsigned player);
bool dd2_character_ninja_projectile(unsigned slot);
bool dd2_character_has_sprites(void);
void dd2_character_restore_sprites(void);
uint8_t dd2_character_bank_byte(unsigned fighter, uint16_t pattern);
uint32_t dd2_character_palette_color(unsigned fighter, unsigned index);
uint8_t dd2_character_sprite_byte(unsigned slot, uint16_t pattern);
uint32_t dd2_character_color(unsigned slot, unsigned palette, unsigned value,
                             unsigned row, unsigned column);

#ifdef __cplusplus
}
#endif
