"""Exercise the bundled Mods dropdown in a hidden SDL window on Windows."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile
import tomllib

from test_fixed_attacks import ROOT, expect

# Use the pinned host's loopback driver and its isolated SDL/diagnostic paths.
sys.path.insert(0, str(ROOT))
from nesrecomp.tools.cyc.test_cyc_replay import Window


def check_menu(exe, rom, tmp):
    catalog = tmp / "mods"
    for package in ("dd2.controls", "dd2.levels", "nesrecomp.developer.replay"):
        path = Path("packages") / package / "1.0.0/manifest.toml"
        (catalog / path).parent.mkdir(parents=True)
        shutil.copyfile(exe.parent / "mods" / path, catalog / path)

    def selected():
        state = tomllib.loads((catalog / "state.toml").read_text(encoding="utf-8"))
        row = next(f for f in state["feature"] if f["package_id"] == "dd2.levels")
        return row["enabled"], row.get("values", {}).get("mission", "1")

    def keys(*names):
        for name in names:
            # The first tick runs before SDL samples the held shortcut.
            window.cmd("key", name=name, frames=2)
            # Wait for the host to process both press and release while paused.
            window.cmd("ping")
            window.cmd("ping")

    args = ["--mods-root", str(catalog), "--ram-init", "zeros", "--paused",
            "--window-input", str(ROOT / "route.txt"), "--uncapped", "--exit-after", "1100"]
    for run in ("choose", "restart"):
        window = Window(exe, rom, tmp, run, env_extra={"NESRECOMP_REPLAY_RECORD": "0"}, args=args)
        window.sock.settimeout(60)
        try:
            window.cmd("step", frames=760)
            if run == "choose":
                expect(selected(), (False, "1"), "default")
                keys("Escape")
                expect(window.cmd("state")["menu_open"], True, "Escape opens settings")
                keys("Up", "Return", "Down", "Return", "Down")
                expect(selected(), (True, "1"), "Level select On")
                keys("Return", "Up", "Escape")
                expect(window.cmd("state")["menu_open"], True, "Escape cancels only the dropdown")
                expect(selected(), (True, "1"), "cancel without saving")
                keys("Return", "Up", "Return", "Escape")
                expect(window.cmd("state")["menu_open"], False, "return to game")
            expect(selected(), (True, "9"), "persisted choice")
            window.cmd("step", frames=205)
            expect(window.cmd("read_ram", addr=0x422, len=1)["hex"], "0D", "Mission 9")
        finally:
            window.quit()
    print("PASS Escape, Mods, cancel, confirm, new game and restart")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-menu-") as work:
        check_menu(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
