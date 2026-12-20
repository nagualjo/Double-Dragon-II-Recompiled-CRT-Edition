"""Check the optional story feature in the Windows Mods menu."""

import argparse
from pathlib import Path
import shutil
import sys
import tempfile
import tomllib

from test_fixed_attacks import ROOT, expect

sys.path.insert(0, str(ROOT))
from nesrecomp.tools.cyc.test_cyc_replay import Window


def check_menu(exe, rom, tmp):
    catalog = tmp / "mods"
    package = Path("packages/dd2.story/1.0.0/manifest.toml")
    (catalog / package).parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / "mods" / package, catalog / package)

    def enabled():
        state = catalog / "state.toml"
        if not state.exists():
            return True
        rows = tomllib.loads(state.read_text(encoding="utf-8")).get("feature", [])
        return next((row["enabled"] for row in rows if row["package_id"] == "dd2.story"), True)

    args = ["--mods-root", str(catalog), "--ram-init", "zeros", "--paused",
            "--window-input", str(ROOT / "route.txt"), "--uncapped", "--exit-after", "1100"]
    for run in ("disable", "restart"):
        window = Window(exe, rom, tmp, run, env_extra={"NESRECOMP_REPLAY_RECORD": "0"}, args=args)
        window.sock.settimeout(60)

        def keys(*names):
            for name in names:
                window.cmd("key", name=name, frames=2)
                window.cmd("ping")
                window.cmd("ping")

        try:
            window.cmd("step", frames=760)
            if run == "disable":
                expect(enabled(), True, "default on")
                keys("Escape", "Up", "Return", "Down", "Return")
                expect(enabled(), False, "story routes disabled")
                keys("Escape")
            else:
                expect(enabled(), False, "story routes remain disabled after restart")
                keys("Escape", "Up", "Return", "Down", "Return")
                expect(enabled(), True, "story routes enabled")
        finally:
            window.quit()
    print("PASS story menu toggle and persistence")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path)
    parser.add_argument("--rom", type=Path, default=ROOT / "dd2.nes")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="dd2-story-menu-") as work:
        check_menu(args.exe.resolve(strict=True), args.rom.resolve(strict=True), Path(work))
