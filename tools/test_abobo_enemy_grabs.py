"""Verify the enemy grapples in the Abobo route through the native combat engine."""
import argparse
from pathlib import Path
import shutil
import tempfile

from test_abobo_interactions import check_held_contact
from test_abobo_intro import DISPLAY
from test_character_frames import records
from test_character_pairs import pokes
from test_characters import harness
from test_fixed_attacks import ROOT, expect
from test_level_select import NEW_GAME


def check(exe, rom, work, gallery):
    select, play = harness(exe, rom, work)
    package = Path("mods/packages/dd2.story/1.0.0/manifest.toml")
    (work / package).parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / package, work / package)
    cart = rom.read_bytes()[16:]
    stock = {}

    for mission, area, obj, bank, spawn in (
        (3, 2, 6, 0x46, 1060),
        (7, 8, 7, 0x50, 2660),
    ):
        for player in ((0, 4) if obj == 6 else (4,)):
            select(player, 0, mission)
            with (work / "mods/state.toml").open("a", encoding="ascii") as profile:
                profile.write(
                    '\n[[package]]\nid = "dd2.story"\nversion = "1.0.0"\n'
                    '[[feature]]\npackage_id = "dd2.story"\nid = "story-routes"\nenabled = true\n'
                )
            # Use the mission's original spawner. In Mission 7 enter its next room.
            start = NEW_GAME
            if obj == 7:
                start += "1040 POKE 0034 01\n"
            start += pokes(spawn, {0x423: 4 if obj == 6 else 0, 0x424: 0,
                                   0x425: 0, 0x426: 0, 0x34: 0, 0x3E: 0, 0x3F: 0})
            saved = spawn + (50 if obj == 6 else 40)
            ram = play(start, saved, saved, "--save-state", f"{saved}:grab.state")[saved]
            expect((ram[0x422], ram[0xC1], ram[0x499], ram[0x438]),
                   (area, obj, bank, player), f"mission {mission} native spawn and roster")
            x = int.from_bytes(ram[0xD0:0xD2], "little") + 110
            y = int.from_bytes(ram[0xD2:0xD4], "little") + 64
            z = 0
            if obj == 7:
                # This trap room defines the floor on the Z axis.
                y = int.from_bytes(ram[0x92:0x93] + ram[0x9B:0x9C], "little")
                z = ram[0xAD]
            first = saved + (10 if obj == 6 else 1)
            last = first + (45 if obj == 6 else 110)
            for left in (False, True):
                label = f"M{mission} {'Abobo' if player else 'Billy'} {'left' if left else 'right'}"
                # Seed the AI's chosen attack. The game controls the link, duration,
                # release, damage and sprite lists for the rest of the sequence.
                facing = 0x80 if left else 0
                scene = {0x3E: 0x81, 0x3F: 0, 0x40: 0, 0x41: 0, 0x42: 0,
                         0x45: 0x53 if obj == 6 else 0x54,
                         0x44C: 0, 0x6C: 0x86, 0x65: facing}
                for actor, px in ((0, x), (2, x + (12 if left else -12))):
                    scene.update({0x77+actor: px & 255, 0x80+actor: px >> 8,
                                  0x92+actor: y & 255, 0x9B+actor: y >> 8,
                                  0xAD+actor: z, 0xB6+actor: 0})
                route = start + pokes(first, scene)
                load = ("--load-state", "grab.state")
                play(route, first, last, *load)

                phases = {}
                physics = []
                for n, _, oam, ram in records(work, first, last):
                    victim = ram[0x43] & 0x7F
                    physics.append((victim, ram[0x45], ram[0x44C], ram[0x41E],
                                    ram[0x77], ram[0x80], ram[0x92], ram[0x9B],
                                    ram[0xAD], ram[0xB6]))
                    phase = ram[0xC9] & 0x7F
                    lo, hi = ram[0x43E:0x440]
                    start_tile = lo & 0x3F
                    pieces = oam[start_tile:hi]
                    others = [p for p in oam[:start_tile] + oam[hi:] if p[0] < 239]
                    if obj == 6 and victim == 0x1E and "release" not in phases and n > first + 25:
                        expect(ram[0x44C] & 0x80, 0, label + " native link released")
                        expect(physics[0][3] - ram[0x41E], 8, label + " native damage")
                        if player:
                            expect(bool(pieces) and not (lo & 0xC0)
                                   and all(p[1] >= 128 for p in pieces),
                                   True, label + " Abobo after release")
                        phases["release"] = n + 1
                    # RAM leads the displayed OAM at a change of phase.
                    if victim != 0x7F or ram[0x44C] != 0x80 or n < first + 5:
                        continue
                    if obj == 6:
                        if player:
                            expect(bool(pieces) and all(p[1] >= 128 for p in pieces)
                                   and not (lo & 0xC0), True, label + " Abobo owns native tiles")
                            expect(all(p[1] >= 128 for p in others), True, label + " no linked Billy")
                        else:
                            expect((lo, hi), (0, 0), label + " stock OAM ownership")
                            expect(any(p[1] < 128 for p in others), True, label + " linked Billy")
                        phases.setdefault(phase, n + 5)
                    elif n > first + 10:
                        expect(bool(lo & 0x40 and pieces), True, label + " authored Burnov poses")
                        pose = pieces[0][1] // 24
                        if pose not in phases:
                            check_held_contact(cart, pieces, others, bank, pose, label)
                            phases[pose] = n + 1
                if obj == 6:
                    expect(set(phases), {3, 4, "release"}, label + " full throw")
                    if not player:
                        stock[left] = physics
                    else:
                        expect(physics, stock[left], label + " stock combat timeline")
                else:
                    expect(set(phases), {0, 1}, label + " Burnov grab and punch")
                if gallery:
                    for phase, n in phases.items():
                        image = gallery / f"m{mission}-p{player}-{'izq' if left else 'der'}-{phase}.png"
                        play(route, n, n, *load, *DISPLAY, "--char-smooth", "0",
                             "--present-out", image)
                print("PASS", label, phases, flush=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--gallery", type=Path)
    args = parser.parse_args()
    gallery = args.gallery.resolve() if args.gallery else None
    if gallery:
        gallery.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="dd2-grab-") as tmp:
        check(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(tmp), gallery)
