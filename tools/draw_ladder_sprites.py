"""Build the new hold and ladder animations from hand-placed, indexed pixel art."""
import argparse
from pathlib import Path
import struct
import zlib

from ladder_sprite_source import palette_picture
from ninja_ladder_sprite import ninja_ladder_picture

ROOT = Path(__file__).resolve().parents[1]
WIDTH, HEIGHT = 32, 48
ABOBO_LADDER_HEIGHT = 56
ABOBO_LADDER_BASE = 0x40

ABOBO_LADDER_SOURCE = ROOT / "assets/sprites/abobo-ladder"
ABOBO_HELD_SOURCE = ROOT / "assets/sprites/abobo-held"
ABOBO_INKS = {
    (0x00, 0x00, 0x00): 1,   # $0F, outline
    (0xC6, 0x35, 0x00): 2,   # $16, skin shadow
    (0xFF, 0xCC, 0xAB): 3,   # $36, skin
    (0x36, 0xC9, 0xFF): 14,  # $2C, cyan cloth and boots
    (0xFF, 0xFF, 0xFF): 15,  # $20, cloth and boot highlights
}

RIGHT_ARM_LADDER_SOURCE = ROOT / "assets/sprites/right-arm-ladder"
RIGHT_ARM_INKS = {
    (0x00, 0x00, 0x00): 1,   # $0F, outline and hair
    (0xC6, 0x35, 0x00): 2,   # $16, skin shade
    (0x00, 0x20, 0xB9): 10,  # $01, dark blue
    (0x57, 0x2B, 0xFF): 11,  # $12, blue
    (0xFF, 0xCC, 0xAB): 14,  # $36, skin
    (0x66, 0x66, 0x66): 15,  # $00, grey
}

# Cartridge palette order. The host reads these from the loaded cartridge.
PALETTES = (
    (),
    (15,15,22,54, 15,15,18,34, 15,15,20,37, 15,15,22,55),
    (15,15,22,54, 15,15,18,34, 15,15,25,38, 15,15,25,41),
    (15,15,22,54, 15,15,18,34, 15,15,23,40, 15,15,19,35),
    (15,15,22,54, 15,15,18,34, 15,15,32,22, 15,15,44,32),
    (15,15,22,54, 15,15,18,34, 15,15,0,38,  15,15,22,38),
    (15,15,22,54, 15,15,18,34, 15,15,1,18,  15,15,54,0),
)
# Each drawing assigns palette indices to material, including the same hue
# on both sides of a tile boundary. The preview RGB values are illustrative.
ROLES = "#sShdcCbBkKpP"
MATERIALS = (
    (),
    (1,14,15,15, 10,11,11, 14,15, 10,11, 2,3),  # Linda
    (1,2,3,3,    10,15,15, 1,10,  2,11,  2,3),  # Chin
    (1,10,11,11, 14,15,15, 1,14,  10,11, 10,11), # Ninja
    (1,2,3,3,    14,15,15, 14,15, 1,3,   1,2),  # Abobo
    (1,2,3,3,    14,15,15, 6,7,   10,11, 1,11), # Burnov
    (1,2,14,14,  10,11,11, 10,11, 1,15,  1,15), # Right Arm
)
RGB = {
    15:(0,0,0), 0:(100,100,100), 1:(0,32,162), 18:(58,68,239),
    34:(105,146,255), 22:(172,47,9), 54:(255,189,146), 55:(247,227,155),
    20:(146,0,133), 37:(236,107,237), 25:(13,151,20), 38:(255,139,55),
    41:(92,222,58), 23:(135,76,0), 40:(174,155,0), 19:(109,30,195),
    35:(172,96,253), 32:(249,249,249), 44:(45,201,246),
}

# The centre and equipment differ for each character. Back-facing heads
# stay independent of the mirrored stepping limbs. Coordinates are in
# native pixels on a 32-by-48 canvas.
BACK_HEADS = (
    "",
    """
    ....##.....
    .###PP##...
    #pPPpPPp#..
    .#pppPPp#..
    ..###ppp#..
    ....#pps#..
    ....##SS##.
    ....#dC#...
    ...#dC#....
    ...#c#.....
    ..#c#......
    ..##.......
    """,
    """
    ..####....
    .#pPPp#...
    #pPppPp#..
    #PpppPp##.
    #ppPPpPp#.
    .#pPpppp#.
    .##pPpp#..
    ..#ppS#...
    ...#sS#...
    ....##....
    """,
    """
    ..#####...
    .#kKKkk#..
    #kKkKKkk#.
    #KKKkkKK##
    #KkkKkKkk#
    .#kkKKk##.
    ..##kk#...
    ...#dd##..
    ...##dCc#.
    .....####.
    """,
    """
    ....####....
    ..##pppp##..
    .#pppppppp#.
    #ppp#####pp#
    #pp#SSSss#p#
    #pp#SSSSs#p#
    #pp#SSSss#p#
    .#p##sS###p#
    ..#p#####p#.
    ...##SSs##..
    ....#sS#....
    """,
    """
    ...#######...
    ..#kkkkkkK#..
    .#kk####kkK#.
    .#k#kkkk#kK#.
    #kk#kkkk#kkK#
    #kk######kkK#
    #kkkkkkkkkkK#
    .#kkk##kkkK#.
    ..##kkkkK##..
    ...#sSSs#....
    ....####.....
    """,
    """
    ..#######..
    .#pppPppp#.
    #ppppppppp#
    #ppppppppp#
    #ppppppppp#
    .#ppppppp#.
    ..###p##s#.
    ...#SSss#..
    ...#sSS#...
    ....###....
    """,
)

BACKS = (
    "",
    """
    ..#######....
    .#SSsSSs##...
    #SSSSSSSss#..
    #sSSssSSs#...
    .#Ss#sSS#....
    ..#s#Ss#.....
    ..#c#cc#.....
    ..#dcdC#.....
    ..#ccCd#.....
    ...#cc#......
    ...#dc#......
    ..#dcCd#.....
    ..#dCdcd#....
    ...#####.....
    """,
    """
    ..########...
    .#dc##dcc##..
    #dcC##dcCc##.
    #dCc##cCCc#..
    #dCcdCcCdc#..
    .#cdCCcCd#...
    ..#ccdcCd#...
    ..#dCcCdc#...
    ..#dCddcC#...
    ..#dCcCdc#...
    ..#ddCcd#....
    ..#sKKss#....
    ..#ddddd#....
    ...#####.....
    """,
    """
    ...#########...
    ..#kk##kkkK#...
    .#kKKkkKkkKk#..
    #kkKkkkkKkKkk#.
    .#kKkkkkKkKk#..
    ..#k#kkk##k#...
    ..#kk##kkk#....
    ..#kk#kkKk#....
    ..#k#kkKKk#....
    ...#kkkKk#.....
    ...#kkKkk#.....
    ..#dcdccdd#....
    ..#dddcddd#....
    ...#######.....
    """,
    """
    .....##########.....
    ..###SsSSSSSsss##...
    .#SSSSSssSSSSSSss#..
    #SSsSSSsSsSSSSSsss#.
    #sSSsSSsSsSSsSSSss#.
    .#sSSssSSSSssSSss#..
    .#sSssSSSSSSssSss#..
    ..#sSSSssSSSSsss#...
    ...#sSSSsssSss##....
    ...#sSSSSSSsss#.....
    ....#sSSSSSs##......
    ....#ssSSSss#.......
    ...#kKkkkKkkk#......
    ...#kKkKkkkKk#......
    ...#ddccccddd#......
    ....#########.......
    """,
    """
    ..################...
    .#kKk##SSss##kKkkk#..
    #kKkk#sSSSss#kkKkkk#.
    #kkKkk#SSSSs#KkkkKk#.
    .#kkkks#SSs#KkkkKk#..
    .#sSSss##s#KkKkKs#...
    ..#sSSss##KkkKKs#....
    ...#sSSs##kKSSs#.....
    ...#SSsss##SSss#.....
    ...#sSSS##SSsss#.....
    ...#SSs#K#SSSss#.....
    ...#sS#K#SSSsss#.....
    ....#kkkKkkkkk#......
    ...#kKkKkKkKkkk#.....
    ...#dccCccCccdd#.....
    ....###########......
    """,
    """
    ..###########..
    .#kKkkkkkkKk##.
    #SS##kkk##sSs#.
    #sS#KKkKK#Sss#.
    .##kKkkkKk###..
    ..#kKkkkkKk#...
    ..#kkkkKkKk#...
    ..#kKkKkkKk#...
    ...#KkkkKk#....
    ...#kkkKkk#....
    ...#KkkkKk#....
    ..#kKkKkkKk#...
    ..#ddccdcdd#...
    ...#######.....
    """,
)

# New three-quarter heads for the lift. The victim faces the boss.
HELD_HEADS = (
    "",
    """
    .#####....
    #pPpPp##..
    .#PpPPp#..
    ..##ppPp#.
    ..#sSS#s#.
    ...#SSSs#.
    ...#s#Ss#.
    ....#SS#..
    ...#sS#...
    """,
    """
    ..######...
    .#PpPPpp#..
    #pPppPPpp#.
    #pPp###ps#.
    .#p#SSsSs#.
    ..##s#SSs#.
    ....#sSS#..
    ...##SS#...
    ...#ss#....
    """,
    """
    ..#####....
    .#KKKkk##..
    #KkKkkKkk#.
    #kKKkKKkK#.
    .#k##kK#K#.
    ..#kkKkkK#.
    ...#KkKk#..
    ..#ddkk#...
    .#dc###....
    """,
    """
    ..########..
    .#pppppPpp#.
    #ppppPsSsp#.
    #pppPSSspp#.
    #ppp#s#SSs#.
    #pppPSsS#s#.
    .#pp#SSSss#.
    ..##p#sSS#..
    ..#sSSs##...
    ...####.....
    """,
    """
    ..#######...
    .#kkkkkkK#..
    #k#kkkkkK#..
    #k#kk###K#..
    #k##kkkkK#..
    #kkkk###K#..
    .#kk#SSs#...
    ..#kkSs#....
    ..#ksS#.....
    ...###......
    """,
    """
    .#######...
    #ppppppp##.
    #ppppppppp#
    #pp###pSss#
    .#p#SS#SS#.
    ..##sSSSs#.
    ...#s#Ss#..
    ....#SS#...
    ...#ss#....
    """,
)

HELD_TORSOS = (
    "",
    """
    ...####...
    ..#SSSs#..
    .#SSSSss#.
    #sSSsSss#.
    #SSsccdc#.
    #SS#dcd#..
    #Ss#cc#...
    #ss#dd#...
    .###Ss#...
    ...#cd#...
    ..#ddcd#..
    ...####...
    """,
    """
    ...######...
    ..#dCSsss#..
    .#dCSsssSs#.
    #dCCSSSSSs#.
    #dcCSSSSss#.
    #dC#sSSss#..
    #dCc#ss##...
    .#dCddcc#...
    .#dCccdd#...
    .#dcdCdc#...
    ..#ssKss#...
    ..#ccdcc#...
    ...#####....
    """,
    """
    ....######....
    ...#kKKKkk#...
    ..#kKkkKkKk#..
    .#kKkkkKkKkk#.
    #kkKkkKkKkkK#.
    #kk#KkKkKkk#..
    .#kk##kKkk#...
    ..#kk#kkKk#...
    ...#kkkkKk#...
    ...#kKkkk#....
    ...#dCddd#....
    ...#ddCdd#....
    ....#####.....
    """,
    """
    .....########...
    ...##SSSSSsss#..
    .##SSssSSSSsss#.
    #sSSSSsSSSSSSss#
    #SSSSSSsSSSSsss#
    #sSSSssSSSssSs#.
    #sSSsSSSSSSsS#..
    #sSSsSssSSss#...
    .#ssSSSssSss#...
    ..#sSSsSSss#....
    ..#ssSSSss#.....
    ..#kKkkkKk#.....
    ..#kKkkKkk#.....
    ..#dccCddd#.....
    ...#######......
    """,
    """
    ..#############...
    .#kKkK#SSSskKkk#..
    #kkKkk#SSSss#Kkk#.
    #kKkk#SSSSss#KkK#.
    .#kK#sSSSSss#Kk#..
    .#sSSSSSsss#Kk#...
    .#sSSSSss###k#....
    ..#sSSss#KkSs#....
    ...##ss#KkSss#....
    ...#SS#KkSSss#....
    ...#S#KkSSsss#....
    ...#kKkkkKkkk#....
    ...#kKkKkKkkk#....
    ...#dcccCcddd#....
    ....#########.....
    """,
    """
    ...########...
    ..#kKkkkSSs#..
    .#kkKkkkSSss#.
    #kKkkKk#sSSs#.
    #KKkkKk#Sss#..
    #kkKkkk#ss#...
    .#kKkkkK##....
    ..#kKkKkK#....
    ..#kkKkkk#....
    ..#kKKkKk#....
    ..#dccccd#....
    ...######.....
    """,
)

REACH = """
.###.
#Sss#
#SSs#
#SSs#
#SSs#
#SSs#
#sSs#
.#sS#
.#Ss#
..###
"""
BEND = """
..###.
.#SSs#
.#Ss#.
.#Ss#.
#sSS#.
#SSs#.
#sSs#.
.###..
"""
WIDE_REACH = """
..###..
.#SSs#.
.#SSs#.
.#SSs#.
.#sSs#.
.#SSs#.
#sSSSs#
#SSSSs#
#SSSss#
.#sSss#
..####.
"""
WIDE_BEND = """
...###.
..#SSs#
..#SSs#
.#ssS#.
#sSSSs#
#SSSSs#
#SSSss#
.#SSss#
..####.
"""
# Lifted knees and boots stay in front of the ladder. The long leg extends
# only one rung lower. Width changes for the two heavy fighters.
HIGH_LEG = """
.####..
#dCcC#.
#cCCc#.
#dCcd#.
.#dCcd#
.#dcdd#
..#bB#.
..#bB#.
.##BB#.
.#bBB#.
..###..
"""
LOW_LEG = """
.####.
#dCCd#
#dCCd#
#dCcd#
.#dcd#
.#dcd#
.#dcd#
.#ddd#
.#bB#.
.#bB#.
.#bB#.
##BB#.
#bBB#.
.###..
"""
HEAVY_HIGH_LEG = """
.#####..
#dCCcd#.
#dCCCcd#
#dCCcdd#
.#dCcdd#
..#cddd#
..#bBB#.
..#bBB#.
..#bBB#.
.##bBB#.
.#bBBB#.
..####..
"""
HEAVY_LOW_LEG = """
.#####..
#dCCCcd#
#dCCCCd#
#dcCCcd#
.#dCccd#
.#dcCdd#
.#dCcdd#
..#cddd#
..#bBB#.
..#bBB#.
..#bBB#.
.##bBB#.
.#bBBB#.
..####..
"""
LOOSE_LEG = """
.#####..
#dCCcd#.
#dCcdd#.
.#dcCdd#
..#cddd#
..#bBB#.
...#bB#.
...#bB#.
...#bBB#
....###.
"""
FOLDED_LEG = """
..####..
.#dCCd#.
#dCCc#..
#dCc#...
#dcd#...
.#bB#...
.#bB#...
..#bBB#.
...###..
"""
HANGING_ARM = """
..####.
.#SSSs#
#SSSss#
#SSss#.
#SSss#.
.#Ss#..
.#Ss#..
.#Ss#..
.#ss#..
.#Ss#..
..##...
"""

def canvas():
    return [[0] * WIDTH for _ in range(HEIGHT)]


def stamp(picture, art, x, y, materials, *, mirror=False):
    rows = art.split()
    width = max(map(len, rows))
    for j, row in enumerate(rows, y):
        for i, symbol in enumerate(row):
            if symbol != ".":
                col = x + (width - 1 - i if mirror else i)
                if not (0 <= col < WIDTH and 0 <= j < HEIGHT):
                    raise ValueError(f"pixel outside canvas: {col}, {j}")
                picture[j][col] = materials[ROLES.index(symbol)]


def abobo_tall_ladder(phase):
    return palette_picture(ABOBO_LADDER_SOURCE / f"Abobo-fase-{phase + 1}-alta.png",
                           ABOBO_INKS, ABOBO_LADDER_HEIGHT)


def draw(fighter, phase):
    if fighter == 3:
        return ninja_ladder_picture(phase)
    if fighter == 4:
        return palette_picture(ABOBO_LADDER_SOURCE / f"Abobo-fase-{phase + 1}.png",
                               ABOBO_INKS)
    if fighter == 6:
        return palette_picture(RIGHT_ARM_LADDER_SOURCE / f"Right-Arm-fase-{phase + 1}.png",
                               RIGHT_ARM_INKS)
    picture = canvas()
    materials = MATERIALS[fighter]
    heavy = fighter in (4, 5)
    lift_x, plant_x = (10, 17) if phase == 0 else (16, 10)
    step_y = 28 if heavy else 26
    stamp(picture, HEAVY_LOW_LEG if heavy else LOW_LEG, plant_x, step_y,
          materials, mirror=phase == 0)
    stamp(picture, HEAVY_HIGH_LEG if heavy else HIGH_LEG, lift_x, step_y - 2,
          materials, mirror=phase == 1)
    arm_x = (7, 19) if heavy else (8, 19)
    # Locked rung positions in both phases. The shoulders move under the
    # stationary hands instead of swinging out past the rails.
    if phase:
        stamp(picture, WIDE_BEND if heavy else BEND, arm_x[0] - 1, 10, materials, mirror=True)
        stamp(picture, WIDE_REACH if heavy else REACH, arm_x[1], 4, materials, mirror=True)
    else:
        stamp(picture, WIDE_REACH if heavy else REACH, arm_x[0], 4, materials)
        stamp(picture, WIDE_BEND if heavy else BEND, arm_x[1], 10, materials)
    back_x = (0, 9, 9, 8, 6, 5, 8)[fighter]
    stamp(picture, BACKS[fighter], back_x, 14 if heavy else 13, materials)
    head_x = (0, 12, 11, 11, 10, 10, 10)[fighter]
    stamp(picture, BACK_HEADS[fighter], head_x + phase, 5 if heavy else 6, materials)
    return picture


def draw_held(fighter, phase):
    if fighter == 4:
        sprite = ("Abobo-agarre.png", "Abobo-impacto.png")[phase]
        return palette_picture(ABOBO_HELD_SOURCE / sprite, ABOBO_INKS)
    picture = canvas()
    materials = MATERIALS[fighter]
    heavy = fighter in (4, 5)
    # The suspended torso stays under the grip while the knees recoil.
    stamp(picture, FOLDED_LEG, 14 + phase, 26 if heavy else 23, materials, mirror=True)
    stamp(picture, LOOSE_LEG, 10 - phase, (27 if heavy else 25) - phase, materials)
    stamp(picture, HELD_TORSOS[fighter], (0, 11, 10, 9, 7, 7, 9)[fighter], 13, materials)
    stamp(picture, HANGING_ARM, 8 if heavy else 9, 16 + phase, materials)
    stamp(picture, HELD_HEADS[fighter], (0, 12, 12, 12, 11, 11, 12)[fighter], 5, materials)
    return picture


def encode(picture):
    """Return one packed 4-bit palette index per pixel, in 8-by-8 tiles."""
    tiles = []
    for tile_y in range(0, len(picture), 8):
        for tile_x in range(0, WIDTH, 8):
            tile = []
            for row in picture[tile_y:tile_y + 8]:
                for x in range(tile_x, tile_x + 8, 2):
                    tile.append(row[x] << 4 | row[x + 1])
            tiles.append(tile)
    return tiles


def preview(path, pictures):
    scale = 5
    frame_height = max(len(picture) for picture in pictures.values())
    width, height = WIDTH * 6 * scale, frame_height * 2 * scale
    rows = []
    for y in range(height):
        row = bytearray([0])
        for x in range(width):
            fighter, phase = x // (WIDTH * scale) + 1, y // (frame_height * scale)
            picture = pictures[fighter, phase]
            row_y = y // scale % frame_height - (frame_height - len(picture))
            p = picture[row_y][x // scale % WIDTH] if row_y >= 0 else 0
            colour = RGB[PALETTES[fighter][p]] if p else (50, 55, 65)
            row.extend(colour)
        rows.append(row)

    def chunk(tag, data):
        return (struct.pack(">I", len(data)) + tag + data +
                struct.pack(">I", zlib.crc32(tag + data) & 0xffffffff))

    path.write_bytes(b"\x89PNG\r\n\x1a\n" +
                     chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)) +
                     chunk(b"IDAT", zlib.compress(b"".join(rows))) + chunk(b"IEND", b""))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--preview", type=Path)
    parser.add_argument("--preview-held", type=Path)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    out = ["/* Generated by tools/draw_ladder_sprites.py. */"]
    for name, draw_fn, image in (("ladder", draw, args.preview), ("held", draw_held, args.preview_held)):
        pictures = {(f, p): draw_fn(f, p) for f in range(1, 7) for p in range(2)}
        out.extend((f"static const uint8_t {name}_tiles[7][48][32] = {{", "{ {0} },"))
        for fighter in range(1, 7):
            out.append("{")
            for phase in range(2):
                for tile in encode(pictures[fighter, phase]):
                    out.append("{" + ",".join(f"0x{v:02x}" for v in tile) + "},")
            out.append("},")
        out.append("};")
        if image:
            if name == "ladder":
                for phase in range(2):
                    pictures[4, phase] = abobo_tall_ladder(phase)
            preview(image, pictures)
    tall = [tile for phase in range(2) for tile in encode(abobo_tall_ladder(phase))]
    out.append(f"enum {{ ABOBO_LADDER_BASE = {ABOBO_LADDER_BASE}, "
               f"ABOBO_LADDER_ROWS = {ABOBO_LADDER_HEIGHT // 8} }};")
    out.append(f"static const uint8_t abobo_tall_ladder_tiles[{len(tall)}][32] = {{")
    for tile in tall:
        out.append("{" + ",".join(f"0x{v:02x}" for v in tile) + "},")
    out.append("};")
    target = ROOT / "mods/ladder_sprites.h"
    generated = "\n".join(out) + "\n"
    if args.check:
        if target.read_text(encoding="ascii") != generated:
            raise SystemExit("Generated sprite data differs")
    else:
        target.write_text(generated, encoding="ascii")


if __name__ == "__main__":
    main()
