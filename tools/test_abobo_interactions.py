"""Check Abobo's projectile release and Burnov's grab through the game engine."""
import argparse
from pathlib import Path
import tempfile

from test_character_frames import Pose, capture, compare, records, signature, spawn
from test_character_palettes import CASES
from test_character_pairs import encounter, pokes
from test_characters import FIGHT, harness
from test_fixed_attacks import ROOT, expect


def check(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    case = CASES[3]
    scene = spawn(case, select, play)
    poses = [(Pose(0, i, i, "native"), flip) for i in (7, 0x0D)
             for flip in (0, 128)]
    native = capture(case, scene, poses, 2, 0, play, tmp)
    stagger = {signature(pieces) for pieces, _, _ in native[:2]}
    punch = {signature(pieces) for pieces, _, _ in native[2:]}
    for player in (0, 1):
        select(4 if player == 0 else 0, 4 if player == 1 else 0)
        play(FIGHT, 1035, 1035, "--save-state", "1035:interaction.state")
        pad = "2:" if player else ""
        for left in (False, True):
            label = f"P{player+1} facing {'left' if left else 'right'}"
            for obj, projectile in ((0x12, 0x6D), (0x17, 0x77)):
                route = encounter(player, left, obj)
                if obj == 0x17:
                    swing, throw = ("B", "A") if left else ("A", "B")
                    route = route.replace(f"1085 {pad}{swing}", f"1085 {pad}{throw}")
                play(route, 1040, 1160, "--load-state", "interaction.state")
                shown = []
                for n, _, oam, ram in records(tmp, 1040, 1160):
                    if (ram[0x47] & 127) != projectile or (ram[0xC7+player] & 127) != 0x11:
                        continue
                    lo, hi = ram[0x43E+2*player:0x440+2*player]
                    if lo < hi:
                        shown.append(signature(oam[lo:hi]))
                expect(any(s in punch for s in shown), True, label + f" release {obj:02X}")
            # Set up contact, then the native grab and punch execute normally.
            scene = {0x3F: 0, 0xC1: 7, 0x3E: 0x81, 0x45: 0x54, 0x44C: player,
                     0x77+player: 110, 0x92+player: 64, 0x79: 125 if left else 98,
                     0x81: 0, 0x94: 64, 0x9D: 0, 0x65: 0 if left else 128, 0x499: 0x50}
            route = FIGHT + pokes(1040, scene)
            play(route, 1040, 1190, "--load-state", "interaction.state")
            seen = 0
            for n, _, oam, ram in records(tmp, 1040, 1190):
                if n < 1046 or (ram[0x43+player] & 127) != 127 or ram[0x44C] != 128 | player:
                    continue
                lo, hi = ram[0x43E+2*player:0x440+2*player]
                expect(bool(lo & 0x40), True, label + " authored held pose")
                lo &= 0x3F
                expect(lo < hi <= 64, True, label + " held Abobo owns visible sprites")
                expect(all(p[1] < 48 for p in oam[lo:hi]), True, label + " held tiles")
                seen += 1
            expect(seen >= 10, True, label + " grab duration")
            print("PASS", label, "knife, baton and", seen, "held frames", flush=True)

    scene = spawn(case, select, play)
    compare(case, scene, [Pose(0x5C, 0x12, 0x0C, "prepare baton"),
                          Pose(0x5C, 0x11, 0x0D, "release baton"),
                          Pose(0x5C, 0x14, 0x0F, "recover")], 0, play, tmp)
    print("PASS native colors for the three baton throw poses")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-abobo-") as folder:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
