# Fixed attack buttons for DD2

## A. Goal

We want the optional **Fixed attack buttons** mod to make NES A the punch
and NES B the original back kick for both local players. The character still
faces the same way and kicks behind them. With the feature off, the original
directional controls remain the default.

## B. Evidence from the original game and host

We compared the [NES manual](https://www.digitpress.com/library/manuals/nes/Double%20Dragon%20II.pdf#page=5)
and the [annotated button routine](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L1398-L1419)
with the local USA Rev 1 image, the generated bank 18 (hex) and frame logs.
The reference uses 16 KiB banks. Its bank 06 starts at PRG offset `0x18000`.
The host identifies this game as `double-dragon-2` and the cartridge payload
as CRC32 `8a640aef`. No ROM bytes, generated code or save files belong in Git.

We measured these transitions on the original Windows host using `--ram-init zeros`.
We pressed Start for ten frames at 600, 720, 840 and 1000. At each attack below
we held the button for six frames. The player walked left from 1110 to 1119.

| Input frame | Facing | NES button | Action frame | Action latch | State | Move |
|---|---|---|---|---|---|---|
| 1050 | Right | A | 1052 | 0x40 | 0x2D | Punch |
| 1080 | Right | B | 1082 | 0x80 | 0x33 | Back kick |
| 1130 | Left | A | 1132 | 0x80 | 0x33 | Back kick |
| 1160 | Left | B | 1162 | 0x40 | 0x2D | Punch |

- For player index X (0 or 1), the game reads facing at `$63+X`, new
  presses at `$E0+X` and held buttons at `$E2+X`. It writes a relative
  attack to `$042E+X`. The move is `$43+X & 0x7F`. Bit 7 of facing means left.
- To reproduce a jump, walk left or right at 1050, stop at 1060, press
  A+B at 1070 and release at 1076. The player enters state 0x06 at 1072
  and lands in 0x12 at 1112. We tried each new punch press from 1109
  through 1123. Only 1112–1117 produced the powerful uppercut (0x3B)
  on that route, with B facing left and A facing right. These are test
  frames, not a general timing constant. The [landing handler](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L542-L564)
  checks the action latch, equipment and animation timer.
- To reproduce recovery from a knockdown, walk left at 1050, release at 1060
  and let enemies attack. In separate runs, A at 1314 facing right and B
  at 1550 facing left produced 0x3B at 1316 and 1552 respectively.
- To select two players, also hold Down from 785 to 790. We observed
  `$34 & 0x80` set, both players active, and independent action latches.
- We exercised the stock runtime menu provider through its local
  `mod_feature` command. Replay capture changed off, on and off in an
  isolated catalog. Its saved `state.toml` agreed at every step. This
  verifies the host path only.

## C. Acceptance criteria

1. A fresh profile starts with the mod off. Both the launcher and the
   runtime menu use the existing feature selection. The choice persists.
2. With the mod on, either local player gets 0x2D with A and 0x33 with B
   in unobstructed ground combat, including when they face opposite ways.
   Movement, facing, held buttons and menu input remain under game control.
3. A+B jumps. Staggered A+B also works in the original input buffer.
   A triggers 0x3B inside the existing recovery window. Late input must
   not extend the window. The game retains contextual moves and pickups.
4. With the mod off, the same inputs must reproduce the stock frame hashes.
   For `--ram-init zeros --input route.txt --frames 3000 --hash-out result.txt`,
   the local pre-existing build and our reference build produced identical
   output on all 3,000 frames. SHA-256 after normalizing CRLF to LF was
   `ebc9818de85fe6941fb62c98402a09ce47ab05b4efca2f950672c6c2c4dc34e6`.

## D. Implemented architecture

The game already swaps A and B when it faces right. It skips that swap
when it faces left. We placed a guarded hook at `$86FF` on the left branch
to swap the two upper bits of the accumulator just before the game masks
them. The following original instruction computes the flags. No change
is needed to the pad, previous inputs, direction or game clocks. A+B and
neither button are invariant under the swap. We restrict the hook to the
two player slots and the expected PRG mapping. The six-byte signature at PRG
offset `0x186FF` has CRC32 `0x2c53eb49` and occurs once in this payload.

## E. Reuse and dependencies

We used the pinned [NESRecomp package format](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/docs/MOD_PACKAGES.md)
and [cycle hooks](https://github.com/mstan/nesrecomp/blob/3bf283f01dbe0de40785bea89d59ab568af5386d/runner/cyc/cyc_hooks.h).
The launcher selects a feature from a manifest. Its trusted C plugin must
already be linked into the host, as in [Mega Man 2](https://github.com/mstan/MegaMan2NESRecomp/blob/master/CMakeLists.txt).
An archive alone cannot add the behavior to an older executable. We retained
the existing CMake, C11, SDL2 and recomp-ui dependencies and project license.

The [manifest](../mods/packages/dd2.controls/1.0.0/manifest.toml) binds
`dd2.controls/fixed-attacks` to the [plugin](../mods/fixed_attacks.c).
On each activation pass the host resets this hook, then enables it if selected.
The plugin holds no input history or timer that could get out of sync on load.
We registered it as local-only to avoid changing online input semantics.

## F. Decisions and risks

- Prefer a guarded, reversible hook over remapping the pad on every frame.
  The latter could generate a false press on a turn. Replacing the entire
  routine would duplicate the game's direction logic and change its timing.
- We included the bundled manifests in both packaging jobs. The Linux
  AppImage merges them into the writable directory alongside the executable.
  The packages carry no saved preferences.
- On the original tree, Visual Studio applied the C++ `system_error` include
  to C files in the persistence library, causing STL1003. The
  [Windows CI job](https://github.com/nagualjo/Double-Dragon-II-Recompiled-CRT-Edition/actions/runs/47953726118/job/147098194619)
  failed the same way. We verified the reference build by removing that
  forced include in a disposable generated project. We then scoped the
  workaround to `worker.cpp` in CMake and rebuilt from scratch. See the
  [CMake language expression limitations](https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html#genex:COMPILE_LANGUAGE).

## Verification on Windows x64

We ran [the regression script](../tools/test_fixed_attacks.py) against the
executable extracted from the local ZIP. The script needs the USA Rev 1
image. It creates isolated profiles without changing the player's settings.

```powershell
python tools/test_fixed_attacks.py "build-fixed-mod/Release/Double Dragon II CRT.exe" --rom dd2.nes
```

| Test | Observed result |
|---|---|
| Fresh profile and explicit Off | Both matched all 3,000 baseline frames |
| P1 and P2 together, opposite directions, then reversed | All 16 player/button/facing/mode outcomes matched |
| Turning during a press or while holding A | Correct attack on turn, no extra press on hold |
| Jumping | Simultaneous and staggered A+B, moving jump and air attack passed |
| Landing from a saved jump | All 60 timing cases matched. A produced 0x3B only at 1112–1117 in each direction. B never did |
| Getting up after a hit | A produced 0x3B in both directions |

Separately, we drove the SDL runtime menu in a hidden window using the
host's loopback diagnostics, with a disposable copy of the package. We
opened Mods, selected **Fixed attack buttons**, changed it to On, quit,
restarted, turned it Off and restarted again. The hook was inactive, active
and inactive respectively on the three starts. For input checks we loaded
the same left-facing state before each case. The default keyboard Z and X
and virtual controller A and X produced the expected attacks in both modes.

We checked the launcher provider in source. We did not interact with the
pre-game launcher, test physical controllers or run Linux or online sessions.
We did not test every weapon, grapple or stage.
