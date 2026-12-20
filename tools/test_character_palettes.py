"""Check the playable sprites against the native opponent in an identical scene."""

import argparse
from pathlib import Path
import tempfile

from test_characters import harness
from test_fixed_attacks import ROOT, START, expect
from test_level_select import NEW_GAME

NATIVE_LADDER_FIGHTERS = (1, 6)  # Linda and Right Arm

# Fighter, mission, native wave, object, graphics bank, palette, dash frame.
CASES = (
    (1, 1, 6, 4, 0x44, 2, None),
    (2, 8, None, 9, 0x4C, 7, None),
    (3, 8, 16, 15, 0x56, 13, 20),
    (4, 3, 5, 6, 0x46, 4, 21),
    (5, 1, 21, 7, 0x50, 5, None),
    (6, 3, None, 10, 0x54, 8, 37),
)


def fixed_pose(ram, player, pose, fighter):
    # Align the bodies, hide the other actor and let the game produce the OAM.
    x = int.from_bytes(ram[0xD0:0xD2], "little") + 128
    y = int.from_bytes(ram[0xD2:0xD4], "little") + 80
    values = {0x3C: 0x80, 0x3E: 0x81, 0x3F: 0, 0x43: 0x80, 0x45: 0x80,
              0x63: 0x80, 0x65: 0x80, 0xC7: pose if player else 127,
              0xC9: 127 if player else pose}
    if pose in (13, 15):
        values[0x43] = 0xBE if fighter == 2 else 0xAD
    if pose >= 20:
        values[0x43] = 0xC7
        if player:
            values[0xC7] = 0x10  # exercise the player's dash mapping
    for slot in (0, 2):
        for addr, value in ((0x77, x), (0x80, x >> 8), (0x92, y), (0x9B, y >> 8),
                            (0xAD, 0), (0xB6, 0)):
            values[addr + slot] = value & 255
    return "".join(f"{n} POKE {a:04X} {v:02X}\n" for n in range(1111, 1121)
                   for a, v in values.items())


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    for fighter, mission, wave, obj, bank, palette, dash in CASES:
        select(fighter, 0, mission)
        route = START if mission == 1 else NEW_GAME
        if wave is not None:
            # Let the game's own spawner select the object, CHR and colours.
            route += (f"1060 POKE 0423 {wave - 1:02X}\n1060 POKE 0424 00\n1060 POKE 0034 00\n"
                      "1060 POKE 0425 00\n1060 POKE 0426 00\n1060 POKE 003E 00\n1060 POKE 003F 00\n")
        ram = play(route, 1100, 1110, "--save-state", "1110:pair.state")[1110]
        expect((ram[0xC1], ram[0x499], ram[0x492]), (obj, bank, palette), "native spawn")
        poses = [2, 13, 15] + ([dash] if dash is not None else [])
        for pose in poses:
            label = f"fighter {fighter}, pose {pose:02X}"
            pictures = []
            pieces = []
            for player in (False, True):
                trace = route + fixed_pose(ram, player, pose, fighter)
                last = play(trace, 1120, 1120, "--load-state", "pair.state", "--char-smooth",
                            str(int(pose != 2)), "--present-out", "pose.png")[1120]
                expect(last[0x43E] < last[0x43F], player, label + " ownership")
                # CYCFRAME v2, one frame. Skip file header, frame header and palette.
                oam = (tmp / "frames.bin").read_bytes()[80:336]
                visible = [oam[i:i+4] for i in range(0, 256, 4)
                           if oam[i] < 239 and oam[i+1] >= 128]
                expect(bool(visible), True, label + " visible pieces")
                pieces.append(visible)
                pictures.append((tmp / "pose.png").read_bytes())
            expect(pieces[1], pieces[0], label + " tiles and attributes")
            expect(pictures[0] == pictures[1], True, label + " identical PNG")
        print(f"PASS {fighter} native enemy and P1 match for {len(poses)} poses", flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-palettes-") as work:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
