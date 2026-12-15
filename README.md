# Tic-Tac-Toe (XO) Game 🎮

A Tic-Tac-Toe game written in **C++17** using **Object-Oriented Programming**.
It comes in two versions: a **Console** version and a **Windows GUI** version.

## 📸 Screenshots

### GUI Version
<img src="screenshots/gui.png" alt="GUI version" width="350">

### Console Version
<img src="screenshots/console.png" alt="Console version" width="600">

## ✨ Features
- Player vs Player and Player vs Computer
- 3 difficulty levels: Easy (Random), Medium (Win/Block), Hard (Minimax - unbeatable)
- Choose your symbol (X or O) and who moves first
- Scoreboard with wins and draws
- Automated test suite

## 🗂️ Project Structure
- `console/` : terminal version (`Game`, `HumanPlayer`, `main.cpp`)
- `GUI/` : Windows version using the Win32 API (`GameGUI`, `main_gui.cpp`)
- Shared in both: `Board`, `Player`, `ComputerPlayer`, `Strategy`, `Strategies`, `tests.cpp`

## 🧠 OOP Concepts Used
- **Encapsulation**: the board grid is private inside `Board`
- **Abstraction**: `Player` and `Strategy` are abstract classes
- **Inheritance**: `HumanPlayer` and `ComputerPlayer` inherit from `Player`
- **Polymorphism**: the game calls `chooseMove()` without knowing the player type
- **Strategy Pattern**: the computer's AI can be swapped at runtime

## ▶️ How to Run

Requires a C++17 compiler (g++ / MinGW).

### Console
​```bash
cd console
g++ -std=c++17 main.cpp Board.cpp HumanPlayer.cpp Strategies.cpp ComputerPlayer.cpp Game.cpp -o tictactoe
./tictactoe
​```

### GUI (Windows only)
​```bash
cd GUI
g++ -std=c++17 -mwindows main_gui.cpp GameGUI.cpp Board.cpp HumanPlayer.cpp Strategies.cpp ComputerPlayer.cpp -o tictactoe_gui.exe -luser32 -lgdi32
./tictactoe_gui.exe
​```

### Tests
​```bash
cd console
g++ -std=c++17 tests.cpp Board.cpp Strategies.cpp ComputerPlayer.cpp -o tests
./tests
​```
