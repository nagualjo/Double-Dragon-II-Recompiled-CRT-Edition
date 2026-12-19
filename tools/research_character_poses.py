"""Observe original enemy state, animation and CHR bank combinations locally."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import shutil
import subprocess
import tempfile

from test_fixed_attacks import ROOT, read_frames
from test_level_select import NEW_GAME

CHARACTERS = {4: 'Linda', 9: 'Chin Taimei', 15: 'Ninja', 6: 'Abobo',
              7: 'Burnov', 10: 'Right Arm'}


def observe(exe, rom, tmp):
    package = Path('packages/dd2.levels/1.0.0/manifest.toml')
    (tmp / 'mods' / package).parent.mkdir(parents=True)
    shutil.copyfile(exe.parent / 'mods' / package, tmp / 'mods' / package)
    counts = defaultdict(Counter)
    for mission in range(1, 10):
        (tmp / 'mods/state.toml').write_text(
            'format_version = 1\n[[package]]\nid = "dd2.levels"\nversion = "1.0.0"\n'
            '[[feature]]\npackage_id = "dd2.levels"\nid = "level-select"\nenabled = true\n'
            f'[feature.values]\nmission = "{mission}"\n', encoding='ascii')
        actions = ''.join(f'{n} {button}\n{n+3} -\n'
                          for n, button in zip(range(1500, 4800, 30),
                                               ['A', 'B', 'A+B', 'RIGHT+A', 'LEFT+B'] * 22))
        (tmp / 'route.txt').write_text(NEW_GAME + actions, encoding='ascii')
        result = subprocess.run([exe, rom, '--ram-init', 'zeros', '--mods-root', 'mods',
                                 '--input', 'route.txt', '--frames', '4800',
                                 '--frame-log', 'frames.bin', '--frame-log-frames', '1200:4799'],
                                cwd=tmp, capture_output=True, timeout=150,
                                creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
        if result.returncode:
            raise RuntimeError((result.stdout + result.stderr).decode(errors='replace')[-2000:])
        for ram in read_frames(tmp / 'frames.bin').values():
            for slot in range(2, 7):
                if not ram[0x3c + slot] & 0x80:
                    continue
                obj = ram[0xbf + slot]
                if obj not in CHARACTERS:
                    continue
                counts[obj][(ram[0x43 + slot] & 0x7f, ram[0xc7 + slot] & 0x7f,
                             ram[0x499], ram[0x492])] += 1
    return {name: [{'state': f'{s:02X}', 'animation': f'{a:02X}',
                    'bank': f'{b:02X}', 'palette': f'{p:02X}', 'frames': n}
                   for (s, a, b, p), n in sorted(counts[obj].items())]
            for obj, name in CHARACTERS.items()}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('exe', type=Path)
    parser.add_argument('--rom', type=Path, default=ROOT / 'dd2.nes')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='dd2-poses-') as tmp:
        print(json.dumps(observe(args.exe.resolve(strict=True), args.rom.resolve(strict=True),
                                 Path(tmp)), indent=2, ensure_ascii=False))
