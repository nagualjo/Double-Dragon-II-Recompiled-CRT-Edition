"""Read the two user-edited Ninja ladder sprites into native palette indices."""
from functools import lru_cache
from pathlib import Path

from ladder_sprite_source import palette_picture, rgba_rows

SOURCE = Path(__file__).resolve().parents[1] / "assets/sprites/ninja-ladder"

# RGB output of the host's native Ninja palette, matched exactly.
NATIVE_INKS = {
    (0x00, 0x00, 0x00): 1,   # $0F, black
    (0x97, 0x5D, 0x00): 10,  # $17, ochre
    (0xA7, 0xD4, 0x00): 11,  # $28, green
    (0x97, 0x10, 0xFF): 14,  # $13, purple
    (0xE8, 0x5F, 0xFF): 15,  # $23, light purple
}


@lru_cache(maxsize=2)
def ninja_ladder_picture(phase):
    return palette_picture(SOURCE / f"Ninja-fase-{phase + 1}.png", NATIVE_INKS)
