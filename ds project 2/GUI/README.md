# GUI folder

This folder contains only the Raylib GUI source files. The graph implementation, algorithms, and validators stay in `../backend`.

## File layout

- `main.cpp` is the single game entry point. It starts Raylib and dispatches the active screen.
- `AppState.h` declares the shared GUI state and screen drawing functions.
- `UICommon.cpp` stores shared colors and provides buttons, panels, text wrapping, and the header.
- `MainMenu.cpp` draws the title screen.
- `CampaignScreen.cpp` draws the five-act, ten-mission campaign map.
- `InstructionsScreen.cpp` draws the controls and visual guide.
- `MissionScreen.cpp` draws mission controls and chooses BFS, DFS, or components for mission 2.
- `MissionController.cpp` calls the other person's existing graph algorithms and validators for the GUI screens.
- `GraphRenderer.cpp` draws and hit-tests graph vertices and streets.
- `StatePanel.cpp` displays graph representations and algorithm state.
- `ResultScreen.cpp` shows validation and reference outcomes.

## Build integration

The current Visual Studio project is configured as the GUI target. Build it with `Debug | x64`; that configuration uses the Raylib paths already set in the project. It compiles all GUI source files with the shared backend files `Graph.cpp`, `GraphAlgorithms.cpp`, `ReferenceGraphs.cpp`, and `Validator.cpp`.

The other person's `tests/AlgorithmTests.cpp` contains the console test runner's separate `main()`. Its file and the other test and benchmark files are still in the project folder, but are excluded from this GUI build. The GUI target therefore has one `main()`, in `GUI/main.cpp`.

The GUI does not implement another graph structure or another copy of the algorithms. It calls the project's backend API and uses Raylib for drawing and input.

## Controls

- Campaign: click the first available mission. Each successful result unlocks the next mission.
- Mission: `Run` computes a complete trace, `Step` advances through recorded states, `Restart` reruns from the beginning, and `Check` validates and opens the result.
- Mission graph: click a vertex or street to inspect it.
- Result: replay the mission, return to the campaign, or return to the menu.
