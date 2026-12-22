# Combat visual audit · H13–H15

[Español](combat-visual-audit.md) | [English](combat-visual-audit.en.md)

## Ninja · crouched run

Ground movement (state `$01`) requests poses `$00`, `$01`, `$02` and `$01`.
In Ninja's native table, `$02` is the upright stance. The mod uses `$00` on
that frame to alternate the two original crouched strides. The upright
stance returns when the character comes to rest. The change happens when
drawing the sprite and preserves the movement's rhythm and speed.

`tools/test_character_frames.py --fighter 3` compares the visible frames
with the enemy Ninja from the USA Rev 1 cartridge. Before the fix it detected
the upright pose while P1 was still holding Right, at frame 1056 of the
route. The corrected build passed 1,116 run checks and 198 idle checks for
P1 and P2. The route covers all eight directions and a reversal without
passing through idle between the two directions.

## Ninja · run speed

In USA Rev 1, Billy and Jimmy use the value `$04` to walk. The enemy Ninja
(object `$0F`, run state `$02`) uses `$08`. On an unobstructed horizontal
stretch, that is equivalent to `510/256` and `1020/256` pixels per movement
update, respectively. The enemy measurement uses its AI in mission 8, with
the wave advanced to set up the test. The [Japanese disassembly of bank 02](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_02.asm#L402-L419)
was used to locate the code that was checked in the USA Rev 1 cartridge.

The mod takes the native value from `$826C` and applies it at `$9E6A` to the
ground-movement calculation for the selected Ninja. The player remains in
state `$01`, with the crouched run, diagonal projection and original
collisions. The persistent value at `$0316` preserves the idle deceleration
and the parameters of the other actions.

`python -B tools/test_ninja_speed.py "build-characters/Release/Double Dragon II CRT.exe"`
measures world coordinates, including pixel fractions. The test uses all
eight directions in both slots, a classic partner, braking, reloading during
a run and the limits of mission 1. Before the change, the test measured
`510/256` on the playable Ninja where it expected `1020/256`.

## Ninja · star throw

With Ninja unarmed, **Up + A** or **Up + B** performs a throw from the
ground. The body uses poses `$06` and `$11` from the native ground throw.
The star travels in the direction the player faces and moves along the same
lane as it descends. The game draws the two spin phases of the original
object `$19` and applies the native hit from state `$78`.

The special uses the player sequence `$42` for the wind-up, sound, release
moment and recovery. The release looks for a free slot at positions 4 and 5.
If both are occupied, the gesture ends without spawning an object. The engine
records P1 or P2 as the owner and applies the original damage rules to
enemies and friendly fire. The direction adjustment only affects stars
owned by a player.

`tools/test_ninja_star.py` checks both directions and buttons with both
control schemes. It also checks the hit against a Williams from mission 1,
the difference between 2P A and 2P B, both throws at the same time, the
reload during the wind-up and occupied slots.

## H13 · Item throwing

**Implemented and verified locally.** All six fighters show a wind-up, an
extension and a recovery when throwing the baton. Full poses from their
native tables are used. The knife throw shares the pose selection. The
engine preserves the trajectory and timing.

The bug was reproduced with H12 on Chin and the other characters. The baton
throw state is 5C and uses indices 12, 13, 11 and 14 in hexadecimal. The
ordinary throw uses 42 and indices 10 and 11. The presentation may show the
previous OAM list during the transition between frames. The test expects to
observe each pose during its phase and rejects bodies that do not match the
allowed native references.

`tools/test_throw_poses.py` reproduces the actions with button presses, in
both slots and directions, for the baton and the knife. It compares pieces,
attributes and relative positions with the native enemy and checks the
object's release. Original pose sheets and before/after captures were
reviewed visually. The diagnostic sheets remain in `build-h13-analysis/`,
outside Git.

## H14 · Rival grab and lift

**Redrawn and reviewed locally.** Burnov, the boss of mission 1, keeps his
animation and timing. The mod draws the selected character in profile, with
one arm hanging down and legs bent. Each fighter has two phases. The figure
is positioned relative to Burnov's hand and switches sides with him. When
the player is released, the normal presentation returns.

The native link draws Billy or Jimmy while hiding the player. The mod
suppresses that drawing only when Burnov holds a valid link to a special
character. The visual position is adjusted without changing the combat
coordinates.

`tools/test_held_ladder.py` sets up contact with Burnov and lets the engine
advance the grab and the hit. It checks six characters, both slots, both
directions, all visible pieces and recovery from a saved game.
`tools/test_abobo_interactions.py` repeats Abobo's earlier interaction. The
initial contact for these tests is set up through memory.

## H15 · Climbing ladders

**Redrawn and reviewed locally.** Each character has two original back poses
with alternating hands and feet. Proportions, clothing, helmet or hair and
the palettes from the local cartridge are preserved. The drawing is enabled
in the climbing, idle and descending states. The engine keeps movement,
collisions and ladder entry.

The drawings are edited in `tools/draw_ladder_sprites.py` and converted into
8 × 8 pieces in `mods/ladder_sprites.h`. Run the generator with
`python -B tools/draw_ladder_sprites.py` after editing them. The colour
references are checked against the four native palettes of each character.
The renderer uses the colours from the loaded cartridge.

`tools/test_real_ladders.py` traverses mission 1 with button presses, enters
a real ladder and tests climbing, idle and descending. The route clears
enemies periodically to reach the ladder. Both slots and both phases were
verified with all six characters. The complementary test
`tools/test_held_ladder.py` covers controlled states and reloads.

The drawing requires space in the sprite list. If an exceptional scene
exhausts that space, the full native pose is kept to avoid showing a clipped
body. Validation with physical controllers and a full campaign without
assists remain pending.

## Closure criteria

Each milestone requires reproducing the bug, a visual review of the poses
and regression tests. Record limitations and keep the original campaign.


## H13 local delivery

The package `build-characters-dist/Double.Dragon.II.CRT-Windows-x64.H13-local.zip`
was verified from extraction. `Jugar-H13-y-grabar.cmd` opens the copy and
records a local session in `H13-partidas/`. The hash of the package and
executable is in `H13-SHA256.txt`. The ROM is supplied separately.

The build and the controls, menu, Abobo and 2,104 graphical comparisons
passed. H14 and H15 are documented above. The H13 delivery keeps its
historical state.

## H14–H15 review

The first review found out-of-order pieces on the ladder. The PPU uses 8 × 8
sprites and strips unused attribute bits. Piece order and pose tracking
through the saved ranges were fixed. The grab review adjusted the height of
the figure relative to the hand.

The specific tests, controls against the 3,000-frame reference, menus,
palettes, 2,104 pose comparisons and pair tests passed. The pair test
initially kept the pre-H13 throw reference. It was updated to the H13 phases
and passed again. The diagnostic captures remain in `build-h14-analysis/`,
outside Git.


## H15 prototype delivery

The Windows package was extracted to `build-characters-dist/validated-H15/`.
`build-characters-dist/Jugar-H15-y-grabar.cmd` starts the copy and saves
local recordings. The USA Rev 1 ROM is supplied separately.

ZIP SHA-256: `c5ada2123501ca4bacd460ac2f85ac756922c17dea88f38f87f09c86e88c61cf`.

H14, H15, the real ladder, controls and menu were verified from extraction.
The sheet `build-characters-dist/H15-escaleras.png` contains crops from real
captures of all six characters. The local source backup is stored in
`build-characters-dist/H15-fuentes.zip`.


## Prototype rejected in the visual audit

The H15 sheet does not meet the requested level of finish. The poses share
an overly uniform structure, the arms extend outward from the ladder and
details of volume, anatomy and clothing are missing. Billy's reference shows
a more compact silhouette with hands close to the rungs.

H14 also requires an artistic review of the contact between Burnov's hand
and each character's head. The piece, palette and state tests confirm
technical integration and leave drawing quality open.

The H15 package from that test remained a prototype. Its build and captures
were kept for comparison with the next revision.

## H14 and H15 review

Six different backs and six suspended compositions were prepared, each with
two phases. The grab follows Burnov's native poses 03, 04 and 10 and uses a
spacing adjusted per fighter. The character keeps its normal animation when
released. On the ladder, the movement alternates hands and knees within the
width of the rungs. The silhouettes were reviewed in captures at the same
scale with Billy and the original opponents as reference.

The prototype reduced each piece to three colours using an RGB approximation.
The revision stores a palette index per pixel. The renderer uses the piece's
opacity mask and reads the exact colour from the fighter's native palette.
Outline black and transparency are different values. The boss animation,
collisions and ladder states remain in the original engine.

| Criterion | Evidence on Windows x64 |
|---|---|
| H14. Figure visible during grab and hit, contact with the boss and return after release | 24 cases with six characters, two slots and two directions. Contact is set up through memory and the engine runs the sequence. Both poses and the reload were checked. |
| H15. Recognizable back, alternating hands and legs, entry, climb, idle and descent | 12 runs on the original ladder in mission 1. Enemies are cleared to isolate the test. Buttons trigger the ladder. Both poses were reviewed in captures. |
| Exact colours and complete drawing | 25,388 opaque pixels compared with the expected RGB for their native indices. H14 excludes overlaps with other sprites. For H15, complete poses are checked with and without smoothing. |
| Product state | Windows package extracted and menu checked. Visual self-review. Physical controllers, a full campaign and an independent visual review remain pending. |

During the self-review, the spacing between Burnov's hand and the victim's
body was fixed. Captures were repeated in both directions. The first colour
test reached into the lower area reserved for the HUD. Its diagnostic scene
was moved to the playable area and repeated with the same equality
requirement. The comparison was cropped again after noticing that Billy's
second phase lost the top edge of his head.

### Reproducing the checks

```powershell
$exe = "build-characters/Release/Double Dragon II CRT.exe"
python -B tools/draw_ladder_sprites.py --check
python -B tools/test_held_ladder.py $exe
python -B tools/test_real_ladders.py $exe
```

In the extracted ZIP, the two specific tests and the menu passed again. The
additional test `build-h15-rework/ladder-exit-both.py` verified that Abobo
(P1) and Linda (P2) return to the normal pose when exiting at the top. In
the two-player test, P2 stopped halfway up if P1 stayed below. The same
behaviour was reproduced with Jimmy. When P1 was also brought to the ladder,
P2 completed the climb.

The comparisons `H14-comparativa.png` and `H15-comparativa.png` are in
`build-h15-rework/`. The package `Double.Dragon.II.CRT-Windows-x64.H15-revision-visual.zip`
is in `build-characters-dist/`. The USA Rev 1 ROM is supplied separately.
The hash is stored in `H15-revision-visual-SHA256.txt`.

## H15 · Chin's ladder

The approved method is preserved in the [sprite modification guide](guia-modificacion-sprites.md).

After the general redraw was rejected, the work was narrowed to one
character. Andrés chose to keep Billy's silhouette and two frames. The mod
uses the original player's ladder pieces at game time and takes the colours
from the native Chin in the local cartridge.

Dark green and light green are used on the clothing, black and dark green on
the boots, and the native reddish and light tones on hair and skin. The first
review found that green worked in P1 and came out orange in P2. The game
assigns colour groups differently to each player. The per-piece selection
was fixed and both slots were reviewed.

`tools/test_chin_ladder.py` compares the original attributes and coordinates
of the ten pieces per phase and verifies the colours of 1,784 pixels in the
P1 and P2 captures. It includes normal drawing and smoothing. The comparison
`build-chin-ladder/Chin-escalera-comparativa.png` shows the native Chin, the
two blue references and their two green versions at the same scale. The real
ladder, the menu, the palettes outside the ladder and the controls with
their original 3,000-frame reference also passed.

```powershell
$exe = "build-characters/Release/Double Dragon II CRT.exe"
python -B tools/test_chin_ladder.py $exe
python -B tools/test_real_ladders.py $exe
```

The scope of this step is Chin's ladder. The rest of H14 and H15 remains a
draft for later review.

## H15 · Ninja's ladder

The local build uses the two phases Andrés edited in GIMP as its source.
The [source PNGs](../assets/sprites/ninja-ladder/) were copied byte for byte
and keep the 32 × 48 canvas and transparency. Phase 1 corresponds to
animation 03 and phase 2 to 04. `tools/ninja_ladder_sprite.py` converts the
five opaque colours to their exact native palette indices.

The vertical anchor preserves the origin of the poses the templates were
based on. It was measured with both players and both phases. The variation
affects only Ninja's presentation on the ladder.

In the previous edition, the mission 1 ladder capture matched 525 opaque
pixels per phase. Andrés's new edition has 446 opaque pixels per phase and
uses the same five native colours. The source PNGs and the regeneration of
the sprite table were verified. Andrés confirmed in a manual test that
climbing with this edition works correctly.
`tools/test_held_ladder.py` checks the poses and their colour in both slots.
`tools/test_real_ladders.py` reproduces entry, climbing and descent.

## H15 · Right Arm's ladder

The [two PNGs edited by Andrés](../assets/sprites/right-arm-ladder/) were
added unchanged. Phase 1 corresponds to animation 03 and phase 2 to 04.
They keep the bare torso, the grey details and the silhouette of their
32 × 48 pixel template.

`tools/ladder_sprite_source.py` reuses the RGBA PNG reader to generate the
geometry and translate the six opaque colours to their native indices. The
same ladder template anchor is preserved. The mission 1 capture matched the
**446 opaque pixels of each phase**. The comparison is at
`build-right-arm-ladder/edicion-andres/Right-Arm-edicion-Andres-en-juego.png`.
The `test_held_ladder.py` and `test_real_ladders.py` tests cover both slots,
the phases and the ladder transitions.

## H15 · Restoring the native poses of Linda and Right Arm

After Andrés's observation, the mission 1 ladder was reproduced in H13.
Poses 03 and 04 are present in Linda's and Right Arm's cartridge tables.
The test that isolates each native enemy confirmed that H13 shows the same
pieces, coordinates and colours in both slots.

The current build lets those two poses pass through the character's native
path during climbing, idle and descent. Replacement with the modified
silhouette is reserved for characters that have an active variant. Right
Arm's PNGs and Linda's previews are kept as design reference.

`tools/test_real_ladders.py` checks both phases against the original enemy
in P1 and P2. It then requires finding the two native phases on the mission 1
ladder. The controls for the rest of H15 keep their own cases.

The four real ladder captures, two per fighter, matched H13 pixel for pixel
on the same frames. The comparison is in
`build-ladder-natives/Linda-y-Right-Arm-escaleras-originales.png`.

## H15 · Abobo's ladder

The two ladder phases use the [final PNGs edited by Andrés](../assets/sprites/abobo-ladder/). The sources were saved byte for byte on a transparent 32 × 48 canvas. Phase 1 corresponds to animation 03 and phase 2 to 04. The generator reads skin, shadow, cyan, white and outline directly from those PNGs.

After comparing the size with the guard pose, the `*-alta.png` phases add eight rows above the previous canvas. The game shifts the drawing origin eight pixels upward. The tall PNGs were replaced with Andrés's final version, copied byte for byte. They include the dark palette and small touch-ups on the trousers and boots within the same anchor.

The mission 1 ladder capture verified 913 and 904 opaque pixels for the two phases in P1 and P2. In phase 1, the crown of the head is on row 61 and the blue stripe on row 62. Phase 2, captured five pixels earlier in the climb, is on row 66. The local sheet is at `build-abobo-intro/verification-abobo-paleta-final/Abobo-escalera-paleta-final.png`.

## H14 · Abobo in Burnov's grab

The [hold A](../assets/sprites/abobo-held/Abobo-agarre.png) uses Abobo's guard pose, the damage face and a visible knee. The [impact C](../assets/sprites/abobo-held/Abobo-impacto.png) uses the cropped recoil. On impact, the drawing shifts four pixels away from Burnov to keep the torso visible. The impact point and grab logic keep their coordinates.

`tools/test_abobo_interactions.py` verifies contact between the shoulder and glove pixels in the hold and on impact, for P1 and P2 and in both directions. The capture of the four views is at `build-abobo-intro/verification-abobo-burnov-contacto/Abobo-agarre-Burnov-en-juego.png`.

## H14 · Enemy grabs in Abobo in Love

| Enemy | Finding | Local check |
| --- | --- | --- |
| Burnov (`07`) | Grabs and hits in missions 1 and 7. | Phases A and C keep contact between the glove and Abobo, with the enemy on both sides of the player. |
| Bolo (`06`) | Holds and throws over his head. The wave tables for missions 3, 4, 5 and 8 include this object. | Mission 3 allows comparing the full throw of Billy and Abobo in P1 in both directions. |
| Abore (`08`) | His attack table contains hits and a charge. The linked-grab states belong to Bolo and Burnov. | Audit of states, attack table and linked-sprite code. |

The patch recognizes an active link between the enemy and P1. During Bolo's attack `53`, Abobo uses his native recoil pose when held and his falling pose when lifted. The sprite pieces are repositioned according to Bolo's hand and direction. In the same link, Billy's drawing is omitted. When released, the engine resumes native state `1E`. The drawing change works per object and state, regardless of the mission or wave number.

NES disassembly references for [the grab states](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_02.asm#L4018), [the attack table](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_04.asm#L12283) and [the spawn tables](https://github.com/cyneprepou4uk/NES-Games-Disassembly/blob/main/Double%20Dragon%20II/bank_06.asm#L4654).

```powershell
python tools/test_abobo_enemy_grabs.py "build-abobo-intro/Release/Double Dragon II CRT.exe" --gallery build-abobo-intro/verification-abobo-enemy-grabs
```

The test sets up a wave and the chosen attack. The engine runs the hold, the lift and the release. It checks Abobo's visible pieces and the absence of the linked Billy figure. The comparison with Billy preserves the 8 damage points, the coordinates and the throw duration. For Burnov in mission 7, the test opens the second room and checks both poses and glove contact in both directions. The previous version fails this test because of Bolo's linked Billy.

The mission 3 and mission 7 sheets are in `build-abobo-intro/verification-abobo-enemy-grabs/`. The tests cover controlled encounters and the audit of the other appearances. A full manual campaign playthrough remains pending.
