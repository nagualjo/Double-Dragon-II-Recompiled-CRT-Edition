"""H14/H15: exercise authored poses through the game renderer on Windows."""
import argparse
from math import cos, pi, sin
import struct
import zlib
from pathlib import Path
import tempfile

from draw_ladder_sprites import (ABOBO_LADDER_BASE, MATERIALS, PALETTES,
                                 abobo_tall_ladder, draw, draw_held, encode)
from test_character_frames import records
from test_character_palettes import NATIVE_LADDER_FIGHTERS
from test_character_pairs import pokes
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, expect


def nes_rgb(code):
    """Decode the host's un-emphasized NTSC palette for pixel comparisons."""
    hue = code & 15
    level = 1 if hue > 13 else code >> 4
    low = (0.350, 0.518, 0.962, 1.550)[level]
    high = (1.094, 1.506, 1.962, 1.962)[level]
    if hue == 0:
        low = high
    if hue > 12:
        high = low
    samples = [((high if (hue+p) % 12 < 6 else low)-0.518)/1.444 for p in range(12)]
    angles = [pi * (p-0.5) / 6 for p in range(12)]
    y = sum(samples) / 12
    u = sum(a * cos(b) for a, b in zip(samples, angles)) / 6
    v = -sum(a * sin(b) for a, b in zip(samples, angles)) / 6
    rgb = (y+1.140*v, y-0.395*u-0.581*v, y+2.032*u)
    return bytes(max(0, min(255, int(c*255+0.5))) for c in rgb)


def rgb_atlas(path):
    """Read an unfiltered 256x240 RGB image from the diagnostic PNG writer."""
    data = path.read_bytes()
    expect(data[:8], b"\x89PNG\r\n\x1a\n", "PNG signature")
    expect(struct.unpack_from(">IIBBBBB", data, 16), (256, 240, 8, 2, 0, 0, 0), "PNG format")
    pos, compressed = 8, bytearray()
    while pos < len(data):
        size, tag = struct.unpack_from(">I4s", data, pos)
        if tag == b"IDAT":
            compressed.extend(data[pos+8:pos+8+size])
        pos += size+12
    rows = zlib.decompress(compressed)
    expect(set(rows[::769]), {0}, "unfiltered diagnostic PNG")
    return [rows[1+i*769:(i+1)*769] for i in range(240)]


def compare_pixels(path, pieces, fighter, picture, occluders=()):
    """Compare every opaque authored pixel, including cross-tile colours."""
    rows = rgb_atlas(path)
    palette = [nes_rgb(code) for code in PALETTES[fighter]]
    count = 0
    tiles_per_phase = 4 * (len(picture) // 8)
    for sy, tile, attr, sx in pieces:
        base = ABOBO_LADDER_BASE if fighter == 4 and tile >= ABOBO_LADDER_BASE else 0
        tile_y, tile_x = divmod((tile - base) % tiles_per_phase, 4)
        for y in range(8):
            for x in range(8):
                index = picture[tile_y*8+y][tile_x*8+(7-x if attr & 64 else x)]
                if not index:
                    continue
                px, py = sx+x, sy+1+y
                if any(ox <= px < ox+8 and oy < py <= oy+8 for oy, _, _, ox in occluders):
                    continue
                expect(rows[py][px*3:px*3+3], palette[index], f"fighter {fighter} pixel {px},{py}")
                count += 1
    minimum = 100 if occluders else 200
    expect(count > minimum, True, "enough unobstructed pixels")
    return count


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    cart = rom.read_bytes()[16:]
    objects = (4, 9, 15, 6, 7, 10)
    expected = {}
    for fighter, obj in enumerate(objects, 1):
        base = 0x1E360 + 2 * cart[0x19430 + obj]
        address = cart[base] | cart[base+1] << 8
        expect(tuple(cart[0x10000+address:0x10010+address]), PALETTES[fighter],
               f"{fighter} native palette")
        for kind, draw_fn in ((0x40, draw_held), (0x80, draw)):
            for phase in (0, 1):
                tall = fighter == 4 and kind == 0x80
                picture = abobo_tall_ladder(phase) if tall else draw_fn(fighter, phase)
                tiles = encode(picture)
                base = ABOBO_LADDER_BASE if tall else 0
                visible = {i + len(tiles) * phase + base for i, tile in enumerate(tiles) if any(tile)}
                expect(len(visible) >= 10, True, "complete artwork")
                expect({c for row in picture for c in row} <= {0, *MATERIALS[fighter]},
                       True, "native material indices")
                expected[fighter, kind, phase] = visible

    def inspect(oam, ram, player, fighter, kind, label):
        raw, hi = ram[0x43E+2*player:0x440+2*player]
        if raw & 0xC0 != kind:
            return False
        lo = raw & 0x3F
        expect(0 <= lo < hi <= 64, True, label + " range")
        ids = {p[1] for p in oam[lo:hi] if p[0] < 239}
        phases = [phase for phase in (0, 1) if ids == expected[fighter, kind, phase]]
        expect(len(phases), 1, label + " complete tile set")
        return True

    pixel_count = 0
    for fighter in range(1, 7):
        for player in (0, 1):
            select(fighter if not player else 0, fighter if player else 0)
            play(FIGHT, 1035, 1035, "--save-state", "1035:base.state")
            for left in (False, True):
                scene = {0x3F: 0, 0xC1: 7, 0x3E: 0x81, 0x45: 0x54,
                         0x44C: player, 0x77+player: 110, 0x92+player: 64,
                         0x79: 125 if left else 98, 0x81: 0, 0x94: 64,
                         0x9D: 0, 0x65: 0 if left else 128, 0x499: 0x50}
                route = FIGHT + pokes(1040, scene)
                play(route, 1040, 1140, "--load-state", "base.state",
                     "--save-state", "1060:held.state", "--present-out", "held.png",
                     "--present-every", "1060", "--present-scale", "1",
                     "--overscan", "0,0,0,0", "--smooth", "0", "--char-smooth", "0")
                baseline = list(records(tmp, 1040, 1140))
                seen = 0
                held_phases = set()
                for n, _, oam, ram in baseline:
                    if n < 1048 or ram[0x43+player] & 127 != 127:
                        continue
                    if inspect(oam, ram, player, fighter, 0x40, f"held {fighter}/{player}/{left}/{n}"):
                        lo, hi = ram[0x43E+2*player:0x440+2*player]
                        held_phases.update(p[1] // 24 for p in oam[lo & 63:hi] if p[0] < 239)
                        seen += 1
                expect(seen >= 10, True, "native grab shows authored body")
                expect(held_phases, {0, 1}, "hold and recoil")
                _, _, held_oam, held_ram = baseline[20]
                lo, hi = held_ram[0x43E+2*player:0x440+2*player]
                lo &= 63
                other_pieces = [piece for piece in (*held_oam[:lo], *held_oam[hi:]) if piece[0] < 239]
                pixel_count += compare_pixels(tmp / "held_01060.png", held_oam[lo:hi],
                                              fighter, draw_held(fighter, 0), other_pieces)
                _, _, _, final = baseline[-1]
                expect(final[0x44C] & 128, 0, "link released by game")
                expect(final[0x43E+2*player] & 0x40, 0, "normal player after release")
                play(route, 1061, 1140, "--load-state", "held.state")
                expect(list(records(tmp, 1061, 1140)) == baseline[21:], True,
                       "held state reload")
            if fighter == 2 or fighter in NATIVE_LADDER_FIGHTERS:
                # Stock and native ladder paths are covered by their own tests.
                print(f"PASS fighter {fighter}, P{player+1}: grab", flush=True)
                continue
            for state, phase in ((3, 3), (4, 3), (4, 4), (5, 4)):
                scene = {0x43+player: 0x80 | state, 0xC7+player: phase,
                         0x63+player: 0, 0x77+player: 110, 0x80+player: 0,
                         0x92+player: 72, 0x9B+player: 0,
                         0xAD+player: 0, 0xB6+player: 0,
                         0x3E: 0, 0x3F: 0, 0x40: 0, 0x41: 0, 0x42: 0,
                         0x425: 0, 0x426: 0}
                route = FIGHT + "".join(pokes(n, scene) for n in range(1040, 1056))
                play(route, 1040, 1055, "--load-state", "base.state",
                     "--save-state", "1048:ladder.state", "--present-out", "pixels.png",
                     "--present-scale", "1", "--overscan", "0,0,0,0", "--smooth", "0",
                     "--char-smooth", str(int(state == 4 and phase == 4)))
                baseline = list(records(tmp, 1040, 1055))
                seen = 0
                for n, _, oam, ram in baseline:
                    if n >= 1044:
                        seen += inspect(oam, ram, player, fighter, 0x80,
                                        f"ladder {fighter}/{player}/{state}/{phase}/{n}")
                expect(seen >= 5, True, "ladder pose visible")
                _, _, final_oam, final_ram = baseline[-1]
                lo, hi = final_ram[0x43E+2*player:0x440+2*player]
                picture = abobo_tall_ladder(phase-3) if fighter == 4 else draw(fighter, phase-3)
                pixel_count += compare_pixels(tmp / "pixels.png",
                                              final_oam[lo & 63:hi], fighter, picture)
                play(route, 1049, 1055, "--load-state", "ladder.state")
                expect(list(records(tmp, 1049, 1055)) == baseline[9:], True,
                       "ladder state reload")
            print(f"PASS fighter {fighter}, P{player+1}: grab and ladder", flush=True)
    print(f"PASS {pixel_count} opaque pixels use the exact expected cartridge colours", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-h14-h15-") as folder:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
