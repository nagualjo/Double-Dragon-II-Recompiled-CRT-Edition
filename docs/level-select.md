# Level select for DD2

## What a player should see

With a fresh profile, **Escape → Mods → Level select** is off and **Starting mission** is dimmed. Turn it on and press Enter on the mission field. The dot marks the saved value. Move the highlight and confirm with Enter, or cancel with Escape. The choice survives a restart. See the [player guide](../README.md#level-select).

The choice applies when a local player confirms 1P or 2P on the player selection screen. Opening the menu during gameplay does not reload the scene. Turning the feature off restores the normal start and keeps the previous choice available.

## Integration

We used a separate [package](../mods/packages/dd2.levels/1.0.0/manifest.toml) and a [compiled plugin](../mods/level_select.c) for the USA Rev 1 image. The host owns option validation, persistence and the local-only policy. Keep the rebuilt executable alongside its manifests. The old Windows v2.2 binary lacks the new hook.

The runtime menu normally steps through choice values when the player presses Enter. Our [ImGui adapter](../src/dd2_level_menu.cpp) adds a dropdown to the **Starting mission** mod option. We scope the CMake redirects to the ImGui row renderer and the cycle menu's input and close calls. The adapter reads the host's choice labels and delegates changes to its normal setter. This preserves its enabled checks and error reporting. The row key depends on catalog order, so the adapter checks the mod key prefix, type and label. When updating the pinned UI or changing the option label, rerun the window test and inspect the list.

## Why we select the first area

We checked the mission cards by triggering transitions on the original local build and compared the resulting scenes to direct starts. DD2 uses multiple internal areas for some missions.

| Mission | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|---|---|---|---|---|---|---|---|---|---|
| First area (decimal) | 0 | 1 | 2 | 3 | 5 | 6 | 7 | 12 | 13 |

Area 14 is a later part of Mission 9. We leave the original difficulty and progression logic in place.

At CPU `$ED7C` the player count has been chosen and the prologue has yet to start. The [hook signature](../game.toml) checks eight bytes (CRC32 `BFE88625`) and the plugin requires PRG offset `0x1ED7C`. A real Continue already has bit 6 of `$35` set and takes precedence. For a new game on missions 2–9 we set `$0422` and use that bit to retain the area through initialization. The game skips the Mission 1 prologue, consumes the bit at `$EE66` and loads its own map, actors, music and player state. Mission 1 and malformed choices leave the original path untouched. We store no per-frame override or extra save data.

## Local checks

Run these commands from the project root with the matching local dump and a Windows x64 build.

```powershell
$exe = "build-level-select/Release/Double Dragon II CRT.exe"
python -B tools/test_level_menu.py $exe
python -B tools/test_level_select.py $exe
python -B tools/test_fixed_attacks.py $exe
```

- The [hidden SDL test](../tools/test_level_menu.py) drives Escape, arrows and Enter through the host. It checks cancel, confirmation, persistence and the Mission 9 area after two starts. It uses the pinned host's loopback test driver, dummy audio/video and a temporary catalog.
- The [game test](../tools/test_level_select.py) checks the [original 3,000-frame reference](fixed-controls.md), all nine starts and distinct pictures, a changed preference on load, Game Over with and without a Continue, both players with fixed attacks and a malformed selection. The Mission 2 completion flag is injected to exercise the game's transition to Mission 3.
- For the visual check, open the list on a fresh 3× window, move to Mission 5, cancel and reopen. The saved dot stays at 1. Confirm 5, close the menu and start a game. The forest should appear. Smaller windows scroll the list. Check that changes while playing leave the current scene intact.
