# Tic-Tac-Toe (X-O) Console Game — C++ OOP Project

## Project Structure
- `Board.h` / `Board.cpp`: Encapsulated 3x3 grid, move validation, win/draw detection, and console display.
- `Player.h`: Abstract base class with `chooseMove(const Board&)`.
- `HumanPlayer.h` / `HumanPlayer.cpp`: Console user input with range and occupancy validation.
- `Strategy.h`: Interface for AI move-selection algorithms.
- `Strategies.h` / `Strategies.cpp`: `RandomStrategy` (Easy), `MediumStrategy` (Win/Block), `MinimaxStrategy` (Hard, unbeatable).
- `ComputerPlayer.h` / `ComputerPlayer.cpp`: Uses `Strategy` via composition (Strategy Pattern).
- `Game.h` / `Game.cpp`: Manages game loop, PvP/PvC modes, X/O selection, first-player choice, and scoreboard.
- `main.cpp`: Application entry point.
- `tests.cpp`: Automated test suite covering all win/draw conditions, validation, and AI strategies.

## Build & Run
```bash
# Using g++ directly:
g++ -std=c++17 -Wall -Wextra -O2 main.cpp Board.cpp HumanPlayer.cpp Strategies.cpp ComputerPlayer.cpp Game.cpp -o tictactoe
./tictactoe

# Run automated tests:
g++ -std=c++17 -Wall -Wextra -O2 tests.cpp Board.cpp Strategies.cpp ComputerPlayer.cpp -o tests
./tests
```
