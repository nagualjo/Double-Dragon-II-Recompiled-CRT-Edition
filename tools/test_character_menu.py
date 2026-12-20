"""Exercise all three dropdowns together using the complete Windows catalog."""

import argparse
from pathlib import Path
import shutil
import tempfile
import tomllib

from test_fixed_attacks import ROOT, TWO_PLAYERS, expect
from test_level_menu import Window


def check_menu(exe, rom, tmp):
    catalog = tmp / "mods"
    shutil.copytree(exe.parent / "mods/packages", catalog / "packages")
    manifest = catalog / "packages/dd2.characters/1.0.0/manifest.toml"
    defaults = {row["id"]: row["default"]
                for row in tomllib.loads(manifest.read_text(encoding="utf-8"))["option"]}
    (tmp / "input.txt").write_text(TWO_PLAYERS, encoding="ascii")

    def selected():
        state = tomllib.loads((catalog / "state.toml").read_text(encoding="utf-8"))
        rows = {f["package_id"]: f for f in state["feature"]}
        characters = rows["dd2.characters"]
        players = characters.get("values", {})
        levels = rows["dd2.levels"]
        return (characters["enabled"], players.get("player-1", defaults["player-1"]),
                players.get("player-2", defaults["player-2"]),
                levels["enabled"], levels.get("values", {}).get("mission", "1"))

    def keys(*names):
        for name in names:
            window.cmd("key", name=name, frames=2)
            window.cmd("ping")
            window.cmd("ping")

    args = ["--mods-root", str(catalog), "--ram-init", "zeros", "--paused",
            "--window-input", str(tmp / "input.txt"), "--uncapped", "--exit-after", "1100"]
    for run in ("choose", "restart"):
        window = Window(exe, rom, tmp, run, env_extra={"NESRECOMP_REPLAY_RECORD": "0"}, args=args)
        window.sock.settimeout(60)
        try:
            window.cmd("step", frames=760)
            if run == "choose":
                initial = (True, "4", "0", False, "1")
                expect(selected(), initial, "default catalog")
                keys("Escape", "Up", "Return", "Down", "Return", "Up", "Escape")
                expect(window.cmd("state")["menu_open"], True, "cancel leaves menu open")
                expect(selected(), initial, "cancel leaves players unchanged")
                keys("Return", "Up", "Up", "Up", "Return", "Down", "Return", "Up", "Return")
                expect(selected(), (True, "1", "6", False, "1"), "independent players")
                keys("Down", "Down", "Return", "Down", "Return", "Up", "Return", "Escape")
                expect(window.cmd("state")["menu_open"], False, "back to game")
            expect(selected(), (True, "1", "6", True, "9"), "saved menu values")
            window.cmd("step", frames=205)
            expect(window.cmd("read_ram", addr=0x422, len=1)["hex"], "0D", "Mission 9")
            expect(window.cmd("read_ram", addr=0x435, len=5)["hex"], "02D22D0106",
                   "extreme, Linda and Right Arm")
        finally:
            window.quit()
    print("PASS full menu, cancel, two player choices, Mission 9, restart")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-player-menu-") as work:
        check_menu(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
