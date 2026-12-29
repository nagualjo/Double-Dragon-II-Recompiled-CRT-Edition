"""Check DD2's opt-in 16:9 fallback against a stock Windows baseline."""
import argparse
import configparser
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import tomllib

from test_abobo_intro import read_rgb
from test_characters import harness
from test_level_select import NEW_GAME
from test_fixed_attacks import ROOT, expect

sys.path.insert(0, str(ROOT))
from nesrecomp.tools.cyc.test_cyc_replay import Window


PACKAGE = "dd2.widescreen"
FEATURE = "widescreen"
MANIFEST = Path("packages") / PACKAGE / "1.0.0" / "manifest.toml"
BLACK = bytes(3)
UNCROPPED = ("--overscan", "0,0,0,0", "--smooth", "0", "--present-scale", "1")
CROPPED = ("--overscan", "8,10,8,8", "--smooth", "0", "--present-scale", "1")


def feature_state(enabled):
    return (
        f'[[package]]\nid = "{PACKAGE}"\nversion = "1.0.0"\n'
        f'[[feature]]\npackage_id = "{PACKAGE}"\nid = "{FEATURE}"\n'
        f'enabled = {str(enabled).lower()}\n'
    )


def stage(exe, path, enabled=None):
    manifest = path / MANIFEST
    manifest.parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / "mods" / MANIFEST, manifest)
    if enabled is not None:
        (path / "state.toml").write_text(
            "format_version = 1\n" + feature_state(enabled), encoding="ascii",
        )

def headless(exe, rom, work, tag, catalog, geometry, frames=3000):
    files = tuple(work / f"{tag}-{name}" for name in ("hash.txt", "native.png", "present.png"))
    args = [exe, rom, "--ram-init", "zeros", "--mods-root", catalog, "--input",
            ROOT / "route.txt", "--frames", str(frames), "--hash-out", files[0],
            "--screenshot", files[1], "--present-out", files[2], *geometry]
    result = subprocess.run(args, cwd=work, capture_output=True, timeout=90)
    if result.returncode:
        raise RuntimeError((result.stdout + result.stderr).decode(errors="replace")[-3000:])
    return files


def compare_center(stock, wide, stock_size, wide_size):
    off = read_rgb(stock, stock_size)
    on = read_rgb(wide, wide_size)
    center = (wide_size[0] - stock_size[0]) // 2
    left = [BLACK] * center
    right = [BLACK] * (wide_size[0] - stock_size[0] - center)
    for y, row in enumerate(on):
        expect(row, left + off[y] + right, f"fallback row {y}")


def compare_abobo(exe, rom, work):
    scene = work / "abobo"
    scene.mkdir()
    select, play = harness(exe, rom, scene)
    select(4, 0)
    route = NEW_GAME + "1000 A\n1008 -\n"
    stock = play(route, 1100, 1100, *UNCROPPED, "--present-out", "stock.png")
    expect((stock[1100][0xFC], stock[1100][0x444]), (1, 74), "Abobo introduction fixture")
    catalog = scene / "mods"
    stage(exe, catalog)
    with (catalog / "state.toml").open("a", encoding="ascii") as state:
        state.write(feature_state(True))
    wide = play(route, 1100, 1100, *UNCROPPED, "--present-out", "wide.png")
    expect(wide, stock, "Abobo introduction machine state")
    compare_center(scene / "stock.png", scene / "wide.png", (256, 240), (426, 240))
    print("PASS Abobo introduction is preserved in the 16:9 fallback")


def test_menu(exe, rom, work):
    mods = work / "menu-mods"
    stage(exe, mods)
    args = ("--mods-root", str(mods), "--ram-init", "zeros", "--paused",
            "--window-input", str(ROOT / "route.txt"))
    scaled = ("--overscan", "2,7,5,9", "--smooth", "2", "--present-scale", "4")

    def enabled():
        state = mods / "state.toml"
        features = tomllib.loads(state.read_text()).get("feature", []) if state.exists() else []
        return next((item["enabled"] for item in features
                     if item["package_id"] == PACKAGE and item["id"] == FEATURE), False)

    for tag, expected, geometry, before, after in (
        ("toggle-on", False, UNCROPPED, [256, 240], [426, 240]),
        ("restart", True, scaled, [1624, 912], [944, 912]),
    ):
        window = Window(exe, rom, work, tag, env_extra={"NESRECOMP_REPLAY_RECORD": "0"},
                        args=(*args, *geometry))
        window.sock.settimeout(60)
        try:
            window.cmd("step", frames=760)
            expect(enabled(), expected, tag + " saved state")
            expect(window.cmd("state")["picture"], before, tag + " initial picture")
            height = 450 if expected else 240
            window.cmd("window_size", w=round(height * before[0] / before[1]), h=height)
            for key in ("Escape", "Up", "Return", "Down", "Return", "Escape"):
                window.cmd("key", name=key, frames=2)
                window.cmd("ping")
                window.cmd("ping")
            expect(enabled(), not expected, tag + " toggle")
            window.cmd("step", frames=4)
            expect(window.cmd("state")["picture"], after, tag + " toggled picture")
            drawable = [round(height * after[0] / after[1]), height]
            expect(window.cmd("video")["drawable"], drawable, tag + " window size")
        finally:
            window.quit()
    print("PASS opt-in menu, live toggle, startup persistence and return to stock")


def test_window_settings(exe, rom, work):
    mods = work / "window-settings-mods"
    stage(exe, mods, False)
    ini = work / "window-settings.ini"
    ini.write_text("[Display]\nFullscreen = 0\nWindowScale = 2\n[Audio]\nVolume = 100\n")
    window = Window(exe, rom, work, "window-settings", env_extra={"NESRECOMP_REPLAY_RECORD": "0"},
                    args=("--config", str(ini), "--paused", "--mods-root", str(mods), *UNCROPPED))
    window.sock.settimeout(60)

    def navigate(*steps):
        for step in steps:
            window.cmd("menu", nav=step)

    try:
        window.cmd("window_size", w=320, h=300)
        window.cmd("mod_feature", package=PACKAGE, feature=FEATURE, enabled=True)
        window.cmd("step", frames=4)
        expect(window.cmd("video")["drawable"], [533, 300], "window after enabling Widescreen")

        navigate("toggle", "down", "down", "accept", "down", "left", "back")
        settings = configparser.ConfigParser()
        settings.read(ini)
        expect(settings.getint("Audio", "Volume"), 95, "audio settings applied")
        expect(window.cmd("video")["drawable"], [533, 300], "window preserved after volume change")

        navigate("up", "up", "accept", "down", "left", "back", "back")
        settings.read(ini)
        expect(settings.getint("Display", "WindowScale"), 1, "window scale applied")
        expect(window.cmd("video")["drawable"], [426, 240], "explicit change of window scale")
    finally:
        window.quit()
    print("PASS Widescreen window retains size on volume change and honors explicit scale")


def check(exe, baseline, rom, work):
    empty = work / "stock-mods"
    empty.mkdir()
    default = work / "default-mods"
    on = work / "panoramic-mods"
    stage(exe, default)
    stage(exe, on, True)

    stock = headless(baseline, rom, work, "stock", empty, UNCROPPED)
    off = headless(exe, rom, work, "default", default, UNCROPPED)
    for expected, got in zip(stock, off, strict=True):
        expect(got.read_bytes() == expected.read_bytes(), True, f"default Off {got.name}")
    off_menu = headless(exe, rom, work, "menu-stock", default, UNCROPPED, frames=760)
    wide_menu = headless(exe, rom, work, "menu-wide", on, UNCROPPED, frames=760)
    for expected, got in zip(off_menu[:2], wide_menu[:2], strict=True):
        expect(got.read_bytes() == expected.read_bytes(), True, f"16:9 native menu {got.name}")
    compare_center(off_menu[2], wide_menu[2], (256, 240), (426, 240))

    off_crop = headless(exe, rom, work, "crop-stock", default, CROPPED, frames=760)
    on_crop = headless(exe, rom, work, "crop-wide", on, CROPPED, frames=760)
    compare_center(off_crop[2], on_crop[2], (240, 222), (394, 222))
    print("PASS 3000-frame Original baseline and 16:9 menu fallback with and without overscan")
    compare_abobo(exe, rom, work)
    test_menu(exe, rom, work)
    test_window_settings(exe, rom, work)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-widescreen-") as work:
        check(args.exe.resolve(strict=True), args.baseline.resolve(strict=True),
              args.rom.resolve(strict=True), Path(work))
