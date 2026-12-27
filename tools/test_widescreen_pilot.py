"""Verify observed Mission 1 world columns against the 16:9 display."""
import argparse
from collections import Counter
from pathlib import Path
import struct
import subprocess
import tempfile

from test_abobo_intro import read_rgb
from test_character_pairs import pokes
from test_characters import harness
from test_fixed_attacks import ROOT, START, TWO_PLAYERS, expect
from test_level_select import NEW_GAME
from test_ninja_speed import clear_street
from test_widescreen_fallback import UNCROPPED, compare_center, feature_state, stage


def capture(exe, rom, work, name, frame, catalog, geometry, *options):
    args = [exe, rom, "--ram-init", "zeros", "--mods-root", catalog, "--input",
            "scroll.txt", "--frames", str(frame + 1), "--hash-out", f"{name}.txt",
            "--screenshot", f"{name}-native.png", "--present-out", f"{name}.png",
            "--frame-log", f"{name}.bin", "--frame-log-frames", f"{frame}:{frame}",
            *geometry, *options]
    result = subprocess.run(args, cwd=work, capture_output=True, timeout=90)
    if result.returncode:
        raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-3000:])
    return work / f"{name}.png"


def actor_ram(log, frame):
    with log.open("rb") as stream:
        expect(stream.read(12), b"CYCFRAME\x02\0\0\0", "frame log version")
        header = struct.unpack("<9I", stream.read(36))
        expect(header[0], frame, "fixture frame")
        stream.seek(32 + 256, 1)
        return stream.read(header[3])


def enemy_x(ram):
    return tuple((ram[0x80 + actor] << 8) | ram[0x77 + actor] for actor in (2, 3))


def sprites(log, frame):
    with log.open("rb") as stream:
        expect(stream.read(12), b"CYCFRAME\x02\0\0\0", "frame log version")
        header = struct.unpack("<9I", stream.read(36))
        expect(header[0], frame, "fixture frame")
        stream.seek(32, 1)
        raw = stream.read(256)
    return [(raw[i] + 1, raw[i + 3]) for i in range(0, 256, 4) if raw[i] < 239]


def compare_margin(wide, stock, oam, camera_delta, interval):
    totals = Counter()
    for y in range(10, 150):
        for x in interval:
            ref = x - 85 + camera_delta
            expect(0 <= ref < 256, True, "reference coverage")
            # Conservatively mask a 16-line rectangle for each OAM entry.
            if any(top <= y < top + 16 and left <= ref < left + 8 for top, left in oam):
                continue
            totals["samples"] += 1
            totals["errors"] += wide[y][x] != stock[y][ref]
    expect(totals["samples"] >= 10500, True, "unoccluded samples")
    expect(totals["errors"], 0, "terrain pixels")
    return totals["samples"]


def check_scroll_continuity(exe, rom, work):
    stage(exe, work / "on", True)
    (work / "scroll.txt").write_text(START + "1040 RIGHT\n" + clear_street(1040, 1430),
                                      encoding="ascii")
    seed = 1410
    capture(exe, rom, work, "seed", seed, "on", UNCROPPED, "--save-state", f"{seed}:scroll.state")
    capture(exe, rom, work, "moving", seed + 18, "on", UNCROPPED,
            "--load-state", "scroll.state", "--present-every", "1")

    # At 1418 and 1426 the game camera leads the captured raster. Both
    # margins must keep drawing while the terrain streamer catches up.
    for frame in range(seed + 2, seed + 19):
        rows = read_rgb(work / f"moving_{frame:05}.png", (426, 240))
        for side, interval in (("left", slice(0, 85)), ("right", slice(341, 426))):
            visible = any(pixel != bytes(3) for row in rows[20:140] for pixel in row[interval])
            expect(visible, True, f"{side} terrain at frame {frame}")
    print("PASS both margins stay visible during short scroll")


def check(exe, rom, work):
    stage(exe, work / "off", False)
    stage(exe, work / "on", True)
    (work / "scroll.txt").write_text(START + "1040 RIGHT\n" + clear_street(1040, 1590), encoding="ascii")
    # The camera wraps to world X=256 at 1446. At 1330 and 1558 the
    # reference camera is at X=138 and X=367, covering the two outer strips.
    scene = 1446
    previous = capture(exe, rom, work, "left-stock", 1330, "off", UNCROPPED)
    # The new wave positions affect earlier gameplay. Compare the presentation
    # modes after loading the same state in the middle of the terrain fixture.
    capture(exe, rom, work, "terrain-seed", 1442, "off", UNCROPPED,
            "--save-state", "1442:terrain.state")
    load = ("--load-state", "terrain.state")
    stock = capture(exe, rom, work, "center-stock", scene, "off", UNCROPPED,
                    *load, "--save-state", "1445:pilot.state")
    composed = capture(exe, rom, work, "center-wide", scene, "on", UNCROPPED, *load)
    future = capture(exe, rom, work, "right-stock", 1558, "off", UNCROPPED)
    wide = read_rgb(composed, (426, 240))
    original = read_rgb(stock)
    # The left eight masked NES pixels are interior terrain in 16:9.
    expect([row[93:341] for row in wide] == [row[8:] for row in original],
           True, "center away from the repair")
    expect([row[85:93] for row in wide[:8] + wide[186:]] ==
           [row[:8] for row in original[:8] + original[186:]], True, "center outside the playfield")
    for suffix in ("txt", "native.png"):
        sep = "." if suffix == "txt" else "-"
        a = work / ("center-stock" + sep + suffix)
        b = work / ("center-wide" + sep + suffix)
        expect(a.read_bytes() == b.read_bytes(), True, f"equal simulation artifact {suffix}")
    left = compare_margin(wide, read_rgb(previous), sprites(work / "left-stock.bin", 1330),
                          256 - 138, range(93))
    right = compare_margin(wide, read_rgb(future), sprites(work / "right-stock.bin", 1558),
                           256 - 367, range(341, 426))
    print(f"PASS wrap and real terrain: {left} left and {right} right reference samples")

    smooth = ("--overscan", "8,10,8,8", "--smooth", "1", "--present-scale", "2")
    stock = read_rgb(capture(exe, rom, work, "smooth-stock", scene, "off", smooth, *load), (468, 438))
    wide = read_rgb(capture(exe, rom, work, "smooth-wide", scene, "on", smooth, *load), (780, 438))
    expect([row[156:624] for row in wide] == stock, True, "cropped smooth center")
    expect(any(pixel != bytes(3) for row in wide[:320] for pixel in row[:156]),
           True, "cropped smooth terrain")
    print("PASS smooth, cropped and scaled DD2 presentation")

    first = read_rgb(capture(exe, rom, work, "first-after-load", scene, "on", UNCROPPED,
                             "--load-state", "pilot.state"), (426, 240))
    expect(all(not any(pixel != bytes(3) for pixel in row[:85] + row[341:]) for row in first),
           True, "safe frame immediately after loading an Original state")
    resumed = read_rgb(capture(exe, rom, work, "resumed", scene + 3, "on", UNCROPPED,
                               "--load-state", "pilot.state"), (426, 240))
    running = read_rgb(capture(exe, rom, work, "uninterrupted", scene + 3, "on", UNCROPPED, *load),
                       (426, 240))
    expect(resumed == running, True, "terrain reconstructed after state load")
    print("PASS Original save compatibility, safe first frame and terrain revalidation")

    (work / "scroll.txt").write_text(TWO_PLAYERS, encoding="ascii")
    capture(exe, rom, work, "two-seed", 1056, "off", UNCROPPED,
            "--save-state", "1056:two.state")
    capture(exe, rom, work, "two-stock", 1060, "off", UNCROPPED, "--load-state", "two.state")
    capture(exe, rom, work, "two-wide", 1060, "on", UNCROPPED, "--load-state", "two.state")
    a = (work / "two-stock.bin").read_bytes()
    b = (work / "two-wide.bin").read_bytes()
    expect(a == b, True, "two player simulation")
    ram = a[12 + 36 + 32 + 256:]
    expect((ram[0x34] & 0x80, ram[0x3C], ram[0x3D]), (0x80, 0x80, 0x80),
           "two-player fixture")

    unsupported = work / "unsupported"
    unsupported.mkdir()
    select, play = harness(exe, rom, unsupported)
    select(0, 0, mission=3)
    initial = play(NEW_GAME, 1060, 1060, *UNCROPPED, "--present-out", "stock.png")
    expect(initial[1060][0x422], 2, "mission 3 fixture")
    catalog = unsupported / "mods"
    stage(exe, catalog)
    with (catalog / "state.toml").open("a", encoding="ascii") as state:
        state.write(feature_state(True))
    actual = play(NEW_GAME, 1060, 1060, *UNCROPPED, "--present-out", "wide.png")
    expect(actual, initial, "unsupported mission machine state")
    compare_center(unsupported / "stock.png", unsupported / "wide.png", (256, 240), (426, 240))
    print("PASS two-player simulation and Mission 3 fallback")


def check_street_entries(exe, rom, work):
    stage(exe, work / "off", False)
    stage(exe, work / "on", True)
    (work / "scroll.txt").write_text(START + "1040 RIGHT\n", encoding="ascii")
    born = 1016
    capture(exe, rom, work, "stock-street", born, "off", UNCROPPED)
    capture(exe, rom, work, "wide-street", born, "on", UNCROPPED)
    stock = actor_ram(work / "stock-street.bin", born)
    wide = actor_ram(work / "wide-street.bin", born)
    expect(enemy_x(stock), (240, 272), "original first wave")
    expect((wide[0xC1], wide[0xC2]), (2, 2), "first wave type")
    expect(enemy_x(wide), (442, 474), "wide first wave begins outside the canvas")
    expect(wide[0x92:0x96], stock[0x92:0x96], "native lanes")
    moving = 1060
    capture(exe, rom, work, "moving-street", moving, "on", UNCROPPED)
    moving_x = enemy_x(actor_ram(work / "moving-street.bin", moving))
    expect(256 < moving_x[0] < 426 < moving_x[1] < 474, True, "staggered native walk into the wide view")
    print("PASS first street wave spawns outside widescreen and approaches with native AI")


def check_street_grab(exe, rom, work):
    approach = START + "1040 RIGHT\n" + clear_street(1040, 1364)
    scene_frame, picture_frame = 1526, 1545
    geometry = (*UNCROPPED, "--char-smooth", "0")
    for fighter, name in ((0, "Billy"), (4, "Abobo")):
        scene = work / name
        scene.mkdir()
        select, play = harness(exe, rom, scene)
        catalog = scene / "mods"
        stage(exe, catalog)

        def mode(wide):
            select(fighter, 0)
            with (catalog / "state.toml").open("a", encoding="ascii") as state:
                state.write(feature_state(wide))

        def hold_at(x, tag):
            opponent = x + 14
            setup = {0x77: x & 255, 0x80: x >> 8, 0x92: 76, 0x9B: 0,
                     0xAD: 0, 0xB6: 0, 0x63: 0, 0x43: 0, 0x4A: 0,
                     0x79: opponent & 255, 0x82: opponent >> 8, 0x94: 76, 0x9D: 0,
                     0xAF: 0, 0xB8: 0, 0x65: 0x80, 0x3E: 0x80,
                     0x45: 0x16, 0x4C: 0, 0x420: 15}
            route = "1526 -\n1529 RIGHT\n1538 -\n" + pokes(scene_frame, setup)
            route += "".join(pokes(n, {0x45: 0x16, 0x4C: 0}) for n in range(1527, 1531))
            return play(route, picture_frame - 1, picture_frame, *geometry, "--load-state",
                        "roper.state", "--present-out", tag + ".png")

        mode(True)
        arena = play(approach, scene_frame - 1, scene_frame - 1, *geometry,
                     "--save-state", "1525:roper.state")[scene_frame - 1]
        expect((arena[0x423], arena[0xC1]), (3, 3), f"{name} first street Roper")
        center = hold_at(447, "center")[picture_frame - 1]
        edge = hold_at(494, "edge")
        held = edge[picture_frame - 1]
        expect((held[0x43] & 127, held[0x45] & 127, held[0xD0], held[0xD1]),
               (0x57, 0x7F, 255, 0), f"{name} native grip at the right camera limit")

        origin = (held[0x80] << 8) + held[0x77]
        expect(origin, 494, f"{name} player at right movement limit")
        delta = origin - ((center[0x80] << 8) + center[0x77])
        ref = read_rgb(scene / "center.png", (426, 240))
        output = read_rgb(scene / "edge.png", (426, 240))
        samples = [(x, y, ref[y][x - delta]) for y in range(120, 161) for x in range(341, 377)
                   if ref[y][x - delta] != ref[y][242]]
        expect(len(samples) > 250, True, f"{name} complete reference pose crosses the native edge")
        expect(sum(output[y][x] != color for x, y, color in samples), 0,
               f"{name} reference pose continued into the right margin")

        mode(False)
        expect(hold_at(494, "original"), edge, f"{name} grab machine state")
        print(f"PASS {name} street Roper held at the right edge ({len(samples)} sprite pixels)")


def check_expanded_areas(exe, rom, work):
    for mission, area in ((2, 1), (4, 3), (5, 5), (8, 12), (9, 13)):
        scene = work / f"mission-{mission}"
        scene.mkdir()
        select, play = harness(exe, rom, scene)
        select(0, 0, mission=mission)
        frame = 1080
        off = play(NEW_GAME, frame, frame, *UNCROPPED, "--present-out", "original.png")
        catalog = scene / "mods"
        stage(exe, catalog)
        with (catalog / "state.toml").open("a", encoding="ascii") as state:
            state.write(feature_state(True))
        first = 850 if mission in (4, 5, 8) else frame
        on = play(NEW_GAME, first, frame, *UNCROPPED,
                  "--present-out", "wide.png")
        expect(on[frame][0x422], area, f"Mission {mission} active")
        wide = read_rgb(scene / "wide.png", (426, 240))
        original = read_rgb(scene / "original.png")
        expect(any(pixel != bytes(3) for row in wide[10:170] for pixel in row[256:]),
               True, f"Mission {mission} real terrain at the right")
        expect([row[85:341] for row in wide[188:]] == original[188:],
               True, f"Mission {mission} centered HUD")
        if mission in (4, 5, 8):
            enemy_id, name, spawn = {4: (3, "Roper", (442, 474)),
                                     5: (4, "Linda", (278, 302)),
                                     8: (9, "Chin", (442, 474))}[mission]
            expect(enemy_x(on[first]), spawn, f"{name} entrance position")
            expect(tuple(on[first][index] for index in (0xC1, 0xC2)), (enemy_id, enemy_id), f"{name} IDs")
        else:
            expect(off[frame] == on[frame], True, f"Mission {mission} machine state")
        print(f"PASS Mission {mission} real scenery and centered HUD")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    cases = parser.add_mutually_exclusive_group()
    cases.add_argument("--scroll-continuity", action="store_true", help="check margin stability")
    cases.add_argument("--street-entries", action="store_true", help="check the first enemy wave")
    cases.add_argument("--street-grab", action="store_true", help="check the first street Roper held at the edge")
    cases.add_argument("--expanded-areas", action="store_true", help="check other wide scenes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-widescreen-terrain-") as folder:
        run = check
        if args.scroll_continuity:
            run = check_scroll_continuity
        elif args.street_entries:
            run = check_street_entries
        elif args.street_grab:
            run = check_street_grab
        elif args.expanded_areas:
            run = check_expanded_areas
        run(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(folder))
