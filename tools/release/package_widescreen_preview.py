"""Build a portable Windows preview ZIP from a Release directory."""

import argparse
import hashlib
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import tomllib
from zipfile import ZIP_DEFLATED, ZipFile


ROOT = Path(__file__).resolve().parents[2]
TAG = "widescreen-preview-1"
ZIP_NAME = f"Double.Dragon.II.CRT-Windows-x64.{TAG}.zip"
REQUIRED_ASSET_TYPES = {".glsl", ".glslp", ".md", ".png", ".tga", ".ttf"}
TABLE = re.compile(r"^\[\[(feature|option)\]\]\n(.*?)(?=^\[\[|\Z)", re.M | re.S)
WIDESCREEN = ("dd2.widescreen", "widescreen")
THREE_WW_TAG = "3ww-preview-1"
THREE_WW_FEATURES = {
    ("dd2.3ww", "3ww-mode"),
    ("dd2.characters", "character-select"),
    ("dd2.story", "story-routes"),
    WIDESCREEN,
}


def package_manifest(source, destination, enabled_features, player_one):
    original = source.read_text(encoding="utf-8")
    package = tomllib.loads(original)["id"]

    def configure(match):
        kind = match[1]
        table = match[0]
        entry = tomllib.loads(table)[kind][0]
        if kind == "feature":
            enabled = str((package, entry["id"]) in enabled_features).lower()
            assignment = f"default_enabled = {enabled}"
            if "default_enabled" in entry:
                return re.sub(r"^default_enabled\s*=.*$", assignment, table, count=1, flags=re.M)
            return table.rstrip() + "\n" + assignment + "\n\n"
        if package == "dd2.characters" and entry["id"] == "player-1":
            return re.sub(r'^default\s*=.*$', f'default = "{player_one}"', table, count=1, flags=re.M)
        return table

    result = TABLE.sub(configure, original)
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_text(result, encoding="utf-8")
    return tomllib.loads(result)


def package(build, output, *, profile=TAG, license_root=None):
    three_ww = profile == THREE_WW_TAG
    zip_name = f"Double.Dragon.II.CRT-Windows-x64.{THREE_WW_TAG}.zip" if three_ww else ZIP_NAME
    enabled_features = THREE_WW_FEATURES if three_ww else {WIDESCREEN}
    player_one = "4" if three_ww else "0"
    output.mkdir(parents=True, exist_ok=True)
    target = output / zip_name
    with tempfile.TemporaryDirectory(prefix="dd2-preview-", dir=output) as tmp:
        stage = Path(tmp) / "Double Dragon II CRT"
        stage.mkdir()
        for source in [build / "Double Dragon II CRT.exe", *sorted(build.glob("*.dll"))]:
            shutil.copy2(source, stage / source.name)
        if not (stage / "SDL2.dll").is_file():
            raise RuntimeError("SDL2.dll is required in the portable Windows package.")

        for source in sorted((build / "assets").rglob("*")):
            if source.is_file():
                if source.suffix.lower() not in REQUIRED_ASSET_TYPES:
                    raise RuntimeError(f"Unexpected release asset type in {source.name}.")
                destination = stage / source.relative_to(build)
                destination.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(source, destination)
        if not (stage / "assets/shaders/crt-fast.glslp").is_file():
            raise RuntimeError("CRT Fast is missing from the release assets.")

        enabled = set()
        player = None
        for source in sorted((build / "mods/packages").rglob("manifest.toml")):
            manifest = package_manifest(source, stage / source.relative_to(build), enabled_features, player_one)
            enabled.update((manifest["id"], feature["id"])
                           for feature in manifest.get("feature", []) if feature["default_enabled"])
            if manifest["id"] == "dd2.characters":
                player = next(item["default"] for item in manifest["option"] if item["id"] == "player-1")
        if enabled != enabled_features or player != player_one:
            raise RuntimeError(f"Unexpected fresh profile. Enabled features {enabled!r}, P1 {player!r}.")

        windows = ROOT / "packaging/windows"
        shutil.copy2(windows / "widescreen-preview.ini", stage / "config.ini")
        if three_ww:
            shutil.copy2(ROOT / "packaging/RELEASE_NOTES_3WW_PREVIEW.md", stage / "README.md")
        else:
            shutil.copy2(windows / "README-widescreen-preview.txt", stage / "README.txt")
        git = shutil.which("git")
        git_bash = Path(git).resolve().parent.parent / "bin" / "bash.exe" if git else None
        bash = str(git_bash) if git_bash and git_bash.is_file() else "bash"
        collector = ROOT / "tools/release/collect_licenses.sh"
        subprocess.run([bash, collector.as_posix(), (stage / "licenses").as_posix()],
                       cwd=license_root or ROOT, check=True)

        partial = Path(tmp) / zip_name
        with ZipFile(partial, "w", compression=ZIP_DEFLATED, compresslevel=7) as archive:
            for path in sorted(stage.rglob("*")):
                if path.is_file():
                    archive.write(path, path.relative_to(stage.parent).as_posix())
        with ZipFile(partial) as archive:
            if archive.testzip() is not None:
                raise RuntimeError("ZIP integrity check failed.")
        partial.replace(target)

    with target.open("rb") as stream:
        digest = hashlib.file_digest(stream, "sha256").hexdigest()
    (output / "SHA256SUMS.txt").write_text(f"{digest}  {zip_name}\n", encoding="ascii")
    print(target)
    print(digest)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="Windows Release directory containing the executable")
    parser.add_argument("output", type=Path, help="Directory for the ZIP and SHA-256 file")
    parser.add_argument("--profile", choices=(TAG, THREE_WW_TAG), default=TAG)
    parser.add_argument("--license-root", type=Path, help="Checkout with the pinned dependency licenses")
    args = parser.parse_args()
    package(args.build.resolve(strict=True), args.output.resolve(),
            profile=args.profile, license_root=args.license_root)
