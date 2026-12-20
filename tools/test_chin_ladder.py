"""Compare Chin's recolour with the original ladder geometry and CHR."""
import argparse
from collections import defaultdict
from pathlib import Path
import tempfile

from test_character_frames import records
from test_character_pairs import pokes
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, expect
from test_held_ladder import nes_rgb, rgb_atlas

FRAME = 1055
POSE_MARK = 0xC0
CHIN_COLOURS = {
    "cloth": (0x0F, 0x19, 0x29),
    "boot": (0x0F, 0x0F, 0x19),
    "skin and hair": (0x0F, 0x16, 0x36),
}


def native_pixels(pieces, cart, first_bank, palette):
    # The two climbing poses only use the first 2 KiB sprite bank.
    expected = defaultdict(set)
    for y, tile, attr, x in pieces:
        expect(tile < 0x80, True, "original climbing tile")
        offset = 0x20000 + first_bank * 1024 + tile * 16
        if tile in (0x37, 0x3B, 0x6C, 0x7C):
            material = "cloth"
        elif tile == 0x43:
            material = "boot"
        else:
            material = "skin and hair"
        for row in range(8):
            base = offset + (7 - row if attr & 128 else row)
            for col in range(8):
                bit = col if attr & 64 else 7 - col
                value = ((cart[base] >> bit) & 1) | (((cart[base+8] >> bit) & 1) << 1)
                if value:
                    stock = palette[4*(attr & 3)+value]
                    recoloured = CHIN_COLOURS[material][value-1]
                    expected[x+col, y+1+row].add((stock, recoloured, material))
    return expected


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    cart = rom.read_bytes()[16:]
    visible_count = 0
    for player in (0, 1):
        for phase in (3, 4):
            scene = {
                0x43+player: 0x84, 0xC7+player: phase, 0x63+player: 0,
                0x77+player: 110, 0x80+player: 0, 0x92+player: 72, 0x9B+player: 0,
                0xAD+player: 0, 0xB6+player: 0, 0x3E: 0, 0x3F: 0,
                0x40: 0, 0x41: 0, 0x42: 0, 0x425: 0, 0x426: 0,
            }
            route = FIGHT + "".join(pokes(n, scene) for n in range(1040, FRAME+1))
            label = f"P{player+1}, ladder phase {phase}"
            samples = []
            for fighter in (0, 2):
                select(fighter if player == 0 else 0, fighter if player == 1 else 0)
                play(FIGHT, 1035, 1035, "--save-state", "1035:chin-ladder.state")
                play(route, FRAME, FRAME, "--load-state", "chin-ladder.state",
                     "--present-out", "ladder.png", "--present-scale", "1",
                     "--overscan", "0,0,0,0", "--smooth", "0", "--char-smooth", str(phase-3))
                _, palette, oam, ram = next(records(tmp, FRAME, FRAME))
                if fighter:
                    raw, end = ram[0x43E+2*player:0x440+2*player]
                    expect(raw & POSE_MARK, POSE_MARK, label + " Chin pose tag")
                    pieces = oam[raw & 63:end]
                else:
                    pieces = [p for p in oam if 92 <= p[3] <= 125 and 100 <= p[0] <= 175]
                samples.append((sorted(pieces), palette, ram[0x498], rgb_atlas(tmp / "ladder.png")))
            (stock, palette, bank, original), (chin, _, chin_bank, rendered) = samples
            expect(len(stock), 10, label + " original ladder pieces")
            expect(chin, stock, label + " identical OAM pieces, including coordinates")
            expect(chin_bank, bank, label + " original sprite bank")
            expected = native_pixels(stock, cart, bank, palette)
            seen = set()
            for (x, y), indices in expected.items():
                # Shared opaque pixels with different material depend on OAM priority.
                if len(indices) != 1:
                    continue
                old, new, material = next(iter(indices))
                expect(original[y][3*x:3*x+3], nes_rgb(old), label + f" original pixel {x},{y}")
                expect(rendered[y][3*x:3*x+3], nes_rgb(new), label + f" Chin pixel {x},{y}")
                visible_count += 1
                if new != 0x0F:
                    seen.add(material)
            expect(seen, set(CHIN_COLOURS), label + " visible green clothing, boot and natural skin/hair")
            print("PASS", label, "shape, skin, hair, boots and clothing", flush=True)
    print("PASS", visible_count, "opaque pixels match their intended palette colours")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-chin-ladder-") as folder:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
