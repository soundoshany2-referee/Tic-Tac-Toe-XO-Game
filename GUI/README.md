# Tic-Tac-Toe (X-O) GUI Game — C++17 (Windows / CLion)

Native Windows GUI (Win32 API) implementation of the OOP Tic-Tac-Toe project—requires **zero external libraries** and builds directly in CLion on Windows.

## Features
- **Game Modes**: Player vs Player and Player vs Computer
- **Difficulty Levels**: Easy (Random), Medium (Win/Block), Hard (Minimax - Unbeatable)
- **Options**: Choose X or O, choose who moves first, New Round, and Reset Score
- **OOP Design**: `Board`, `Player` (abstract), `HumanPlayer` (mouse clicks), `ComputerPlayer`, `Strategy` interface, and `GameGUI`

## How to Run in CLion
1. Extract this `.zip` folder.
2. Open the extracted folder in **CLion** (`File -> Open`).
3. Right-click `CMakeLists.txt` -> **Load CMake Project** (if not loaded automatically).
4. Select **`tictactoe_gui`** at the top right and click **Run ▶**.
