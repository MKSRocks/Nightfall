# NIGHTFALL / Blackwater Line
**MKS Entertainment | Unreal 5.9 | C++ | Combat prototype 0.1**

The last train carries the dead. Tonight your sister is on the manifest. She is still breathing.

## Run
Extract Nightfall-Source.zip first. The files displayed alongside the archive are review copies. Generate Visual Studio project files for Nightfall.uproject and build NightfallEditor (Development Editor, Win64). Launch the project with UnrealEditor.exe and the -game flag. The game draws its own skyline and battle interface on the engine Entry map. No asset packs required.

For a terminal run without Unreal, open an MSVC Developer Command Prompt in the extracted folder and run `cl /std:c++17 /EHsc Play.cpp` then `Play.exe`. Type a number and press Enter. The terminal version uses the same rules and has no persistent saves.

## Play
Board with 1. The mint stripe marks the active hero. Match the enemy weakness to the hero's name for double base damage and a chain charge. Read the projected targets before committing. A fallen ally or a guard can redirect a hit.

| Key | Action |
|---|---|
| 1 to 3 | Strike the indicated target or choose a weapon at camp |
| 4 | Move the party's single guard to the actor until the enemy phase ends |
| 5 | Restore 42 HP to the ally missing the most health, including fallen allies |
| 6 | Spend two or three charges for 19 damage per charge to every enemy |
| Left Shift + R | Erase the current Unreal run and return to the title |

Five encounters, three heroes, five regular enemies and one boss. Weapon upgrades last through the run. The ticket choice changes the next fight or the boss and determines the ending. The Ferryman cycles weaknesses every round.

## Technical notes
Run.h contains the deterministic turn model and encounter tables. NightMode.cpp handles keyboard input, Canvas drawing and replaying accepted commands from Saved/Nightfall-v1.txt. A balance change that alters outcomes requires a new save version.

From the extracted folder compile `cl /std:c++17 /EHsc Tests\RunTests.cpp` and run `RunTests.exe`. Checks cover invalid actions, revival, defeat and both winning paths including replay. The editor target compiled on Windows and a headless launch selected NightMode. Visual playtesting, timing, character art and audio remain pending.
