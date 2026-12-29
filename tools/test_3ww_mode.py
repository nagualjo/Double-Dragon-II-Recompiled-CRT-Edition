"""Regression checks for 3WW Mode on DD2 USA Rev 1."""

import argparse
from hashlib import sha256
from pathlib import Path
import shutil
import tempfile
import tomllib

from test_character_pairs import pokes
from test_characters import harness
from test_fixed_attacks import ROOT, START, STOCK_SHA256, TWO_PLAYERS, expect
from test_ninja_encounter_sprites import BANK_BASE, MISSION_TABLE, area_seeds, encounters, prepare
from test_widescreen_fallback import Window, feature_state, stage


AREA, WAVE, SCRIPT, REMAINING, CURSOR = range(0x422, 0x427)
SAVED_AREA, SAVED_WAVE, BATCH_SIZE, BATCHES_LEFT = range(0x493, 0x497)
ENEMY_FLAGS = (0x3E, 0x3F)
PACKAGE = Path("mods/packages/dd2.3ww/1.0.0/manifest.toml")


def install(exe, rom, tmp):
    select, play = harness(exe, rom, tmp)
    (tmp / PACKAGE).parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / PACKAGE, tmp / PACKAGE)
    stage(exe, tmp / "mods")

    def profile(enabled, wide=False, mission=1, p1=0, p2=0):
        select(p1, p2, mission=mission, enabled=bool(p1 or p2))
        with (tmp / "mods/state.toml").open("a", encoding="ascii") as out:
            out.write('\n[[package]]\nid = "dd2.3ww"\nversion = "1.0.0"\n'
                      '[[feature]]\npackage_id = "dd2.3ww"\nid = "3ww-mode"\n'
                      f'enabled = {str(enabled).lower()}\n')
            out.write(feature_state(wide))

    return profile, play


def active(ram):
    return sum(bool(ram[flag] & 0x80) for flag in ENEMY_FLAGS)


def defeats(first, end, interval):
    """Substitute the retirement of a defeated enemy. Never adjust the quota."""
    return "".join(pokes(n, {0x3E: 0, 0x3F: 0}) for n in range(first, end+1, interval))


def quota(frames, area, wave):
    return {n: (r[BATCH_SIZE], r[BATCHES_LEFT], r[REMAINING], r[CURSOR], active(r))
            for n, r in frames.items() if (r[AREA], r[WAVE], r[SAVED_AREA], r[SAVED_WAVE]) ==
            (area, wave, area, wave) and r[BATCH_SIZE]}


def counted_wave(frames, area, wave, label):
    rows = quota(frames, area, wave)
    expect(bool(rows), True, label + " armed a quota")
    sizes = {group for group, _, _, _, _ in rows.values()}
    expect(len(sizes), 1, label + " fixed native batch")
    size = sizes.pop()
    by_batch = {left: [] for left in (2, 1, 0)}
    for _, left, pending, cursor, actors in rows.values():
        by_batch[left].append((pending, cursor, actors))
    for left, batch in by_batch.items():
        expect(any(pending == 0 for pending, _, _ in batch), True, f"{label} exhausted batch {left}")
        expect(any(actors for _, _, actors in batch), True, f"{label} visible enemies in batch {left}")

    # Whenever two batches have consumed the same number of entries, their
    # native cursor must agree. This detects reading a following script record.
    tables = [{pending: cursor for pending, cursor, actors in batch if actors and pending < size}
              for batch in by_batch.values()]
    common = set(tables[0]) & set(tables[1]) & set(tables[2])
    expect(bool(common), True, label + " reached a common record boundary")
    for pending in common:
        expect(len({table[pending] for table in tables}), 1, label + " reused native record bounds")
    expect(any(r[AREA] != area or r[WAVE] != wave for n, r in frames.items() if n > max(rows)),
           True, label + " releases after the last batch")
    return size * 3


def pilot(profile, play, tmp):
    profile(False)
    play((ROOT / "route.txt").read_text(encoding="ascii"), 2999, 2999, "--hash-out", "stock.txt")
    digest = sha256((tmp / "stock.txt").read_bytes().replace(b"\r\n", b"\n")).hexdigest()
    expect(digest, STOCK_SHA256, "disabled catalog preserves Original")

    baseline = play(START, 1020, 1120)
    for wide, pads in ((False, START), (True, TWO_PLAYERS)):
        profile(True, wide)
        route = pads + defeats(1140, 1660, 44)
        frames = play(route, 1020, 1660)
        waves = quota(frames, 0, 0)
        count = counted_wave(frames, 0, 0, f"opening Williams {wide=}")
        expect(max(row[-1] for row in waves.values()), 2, "two native enemy slots")
        if not wide:
            opening = [n for n, r in baseline.items() if r[0xC1] == 2 and active(r)]
            expanded = [n for n, r in frames.items() if r[0xC1] == 2 and active(r)]
            expect(expanded[0], opening[0], "first enemies enter at the original moment")
            checkpoint = next(n for n, row in waves.items() if row[1] == 1 and row[-1] != 0)
            play(route, checkpoint, checkpoint, "--save-state", f"{checkpoint}:mid-wave.state")
            resumed = play(route, checkpoint+1, 1660, "--load-state", "mid-wave.state")
            expect(resumed, {n: frames[n] for n in resumed}, "save restores the same reinforcement cursor")
            profile(False)
            disabled = play(route, checkpoint+1, 1660, "--load-state", "mid-wave.state")
            expect(any(r[WAVE] != 0 for r in disabled.values()), True, "disabling after loading releases the wave")
        print(f"PASS opening Williams {wide=}: {count} arrivals, peak 2", flush=True)


def menu(exe, rom, tmp):
    catalog = tmp / "menu-profile"
    manifest = catalog / PACKAGE.relative_to("mods")
    manifest.parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / PACKAGE, manifest)
    state = catalog / "state.toml"
    args = ("--mods-root", str(catalog), "--ram-init", "zeros", "--paused")
    for tag, enabled in (("choose", False), ("restart", True)):
        window = Window(exe, rom, tmp, tag, env_extra={"NESRECOMP_REPLAY_RECORD": "0"}, args=args)
        window.sock.settimeout(60)
        try:
            window.cmd("step", frames=30)
            features = tomllib.loads(state.read_text(encoding="utf-8")).get("feature", []) if state.exists() else []
            actual = next((f["enabled"] for f in features if f["id"] == "3ww-mode"), False)
            expect(actual, enabled, tag + " menu choice")
            if not enabled:
                for key in ("Escape", "Up", "Return", "Down", "Return", "Escape"):
                    window.cmd("key", name=key, frames=2)
                    window.cmd("ping")
                    window.cmd("ping")
                expect(window.cmd("state")["menu_open"], False, "return to game")
        finally:
            window.quit()
    print("PASS 3WW menu defaults off, enables and persists", flush=True)


def live_opening(profile, play):
    profile(True, wide=True)
    approach = TWO_PLAYERS + "1060 2:RIGHT\n1106 2:-\n1140 RIGHT\n1170 -\n"
    moves = []
    for i, n in enumerate(range(1320, 5300, 15)):
        attack = ("A", "B")[i % 2]
        moves.append(f"{n} {attack}\n{n+4} -\n{n+5} 2:{attack}\n{n+9} 2:-\n")
    end = play(approach + "".join(moves), 5300, 5300)[5300]
    expect(end[AREA], 0, "co-op starts in the first area")
    expect(end[WAVE] >= 1 and end[BATCHES_LEFT] == 0, True, "co-op clears 12 Williams with gamepads alone")
    expect(end[0x432:0x434], bytes((4, 4)), "co-op players did not lose a life")
    print("PASS 12 Williams cleared with local co-op input only", flush=True)


def scenario_data(cart, encounter):
    def word(offset):
        return int.from_bytes(cart[offset:offset+2], "little")

    table = BANK_BASE + word(MISSION_TABLE + 2*encounter.area)
    offset = BANK_BASE + word(table + 2*encounter.wave)
    script, count = cart[offset], cart[offset+12]
    if script != 9:
        return script, count, {}

    # Script $09 checks the next entrant's door against the camera before
    # opening it. Give the fixture a view of that door within its own bounds.
    record = offset + 14
    flags = cart[record]
    x_field = record + 2 + bool(flags & 0x80) + bool(flags & 0x40)
    x, y, z = (word(x_field+i) for i in (0, 2, 4))
    camera_x = max(word(offset+1), min(x-120, word(offset+3)))
    camera_y = max(word(offset+5), min(y+z-100, word(offset+7)))
    camera = {0xD0: camera_x & 255, 0xD1: camera_x >> 8, 0xD2: camera_y & 255, 0xD3: camera_y >> 8}
    return script, count, camera


def campaign(profile, play, rom):
    # prepare() skips the previous wave by clearing its native counter. Use
    # stock seeds so that this synthetic skip has no reinforcements to finish.
    seeds = area_seeds(lambda p1, p2: profile(False, p1=p1, p2=p2), play)
    profile(True, p1=3)
    cart = rom.read_bytes()[16:]
    areas = set()
    failures = []
    covered = 0
    for encounter in encounters(cart):
        script, native_count, camera = scenario_data(cart, encounter)
        if script not in (0, 9, 0x19):
            continue
        case = f"area {encounter.area:02X} encounter {encounter.wave:02X} script {script:02X}"
        try:
            frame, ram = prepare(encounter, seeds[encounter.area], play)
            if script == 0x19 or encounter.enemy in (0x0C, 0x11, 0x1E):
                expect(ram[BATCH_SIZE:BATCHES_LEFT+1], bytes(2), case + " unique native encounter")
                print(f"PASS {case}: native quota retained", flush=True)
                continue
            width = 1100 if camera else 550
            route = defeats(frame+90, frame+width-24, 64 if camera else 33)
            # The arena setup loads its real enemy bank and door scripts.
            # Keeping the fixture's camera on the entrance lets the native
            # door complete without driving a player up each staircase.
            route += "".join(pokes(n, camera) for n in range(frame+1, frame+width+1, 2))
            route = "".join(sorted(route.splitlines(keepends=True), key=lambda line: int(line.split()[0])))
            trace = play(route, frame+1, frame+width, "--load-state", "encounter.state")
            count = counted_wave(trace, encounter.area, encounter.wave, case)
            expect(count, native_count * 3, case + " full roster quota")
            areas.add(encounter.area)
            covered += 1
            print(f"PASS {case}: {count} arrivals", flush=True)
        except AssertionError as err:
            failures.append(str(err))
            print(f"FAIL {case}: {err}", flush=True)
    if failures:
        raise AssertionError(f"{len(failures)} campaign encounters failed")
    expect(covered, 55, "repeatable normal and door encounters")
    expect(len(areas), 10, "playable areas with repeatable battles")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    parser.add_argument("--campaign", action="store_true", help="exercise each regular and door encounter")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-3ww-") as folder:
        tmp = Path(folder)
        rom = args.rom.resolve(strict=True)
        exe = args.exe.resolve(strict=True)
        profile, play = install(exe, rom, tmp)
        pilot(profile, play, tmp)
        menu(exe, rom, tmp)
        live_opening(profile, play)
        if args.campaign:
            campaign(profile, play, rom)
