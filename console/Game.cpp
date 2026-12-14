#include "Game.h"
#include "ComputerPlayer.h"
#include "HumanPlayer.h"
#include "Strategies.h"
#include <cctype>
#include <iostream>
#include <limits>

Game::Game() : scoreX(0), scoreO(0), draws(0) {}

int Game::readIntInRange(const std::string& prompt, int minVal, int maxVal) const {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> value)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        if (value < minVal || value > maxVal) {
            std::cout << "Please enter a value between " << minVal
                      << " and " << maxVal << ".\n";
            continue;
        }
        return value;
    }
}

char Game::readSymbolChoice() const {
    char sym = ' ';
    while (true) {
        std::cout << "Choose your symbol (X or O): ";
        std::cin >> sym;
        sym = static_cast<char>(std::toupper(static_cast<unsigned char>(sym)));
        if (sym == 'X' || sym == 'O') {
            return sym;
        }
        std::cout << "Invalid symbol. Please enter X or O.\n";
    }
}

void Game::setupMatch() {
    std::cout << "\n==============================\n";
    std::cout << "   Tic-Tac-Toe (X-O) Console  \n";
    std::cout << "==============================\n";
    std::cout << "Select Game Mode:\n";
    std::cout << "  1. Player vs Player\n";
    std::cout << "  2. Player vs Computer\n";

    int mode = readIntInRange("Choice (1-2): ", 1, 2);

    if (mode == 1) {
        char p1Symbol = readSymbolChoice();
        char p2Symbol = (p1Symbol == 'X') ? 'O' : 'X';
        player1 = std::make_unique<HumanPlayer>(p1Symbol, "Player 1");
        player2 = std::make_unique<HumanPlayer>(p2Symbol, "Player 2");
    } else {
        std::cout << "\nSelect Computer Difficulty:\n";
        std::cout << "  1. Easy (Random)\n";
        std::cout << "  2. Medium (Win / Block)\n";
        std::cout << "  3. Hard (Minimax - Unbeatable)\n";
        int diff = readIntInRange("Difficulty (1-3): ", 1, 3);

        std::unique_ptr<Strategy> strategy;
        if (diff == 1) {
            strategy = std::make_unique<RandomStrategy>();
        } else if (diff == 2) {
            strategy = std::make_unique<MediumStrategy>();
        } else {
            strategy = std::make_unique<MinimaxStrategy>();
        }

        char humanSymbol = readSymbolChoice();
        char aiSymbol = (humanSymbol == 'X') ? 'O' : 'X';
        player1 = std::make_unique<HumanPlayer>(humanSymbol, "You");
        player2 = std::make_unique<ComputerPlayer>(aiSymbol, std::move(strategy), "Computer");
    }
}

void Game::printScoreboard() const {
    std::cout << "------------------------------\n";
    std::cout << "Scoreboard -> X: " << scoreX
              << " | O: " << scoreO
              << " | Draws: " << draws << "\n";
    std::cout << "------------------------------\n";
}

void Game::playRound(bool player1Starts) {
    board.reset();
    Player* current = player1Starts ? player1.get() : player2.get();
    Player* other = player1Starts ? player2.get() : player1.get();

    while (true) {
        board.printBoard();
        auto move = current->chooseMove(board);
        board.placeMove(move.first, move.second, current->getSymbol());

        char winner = board.checkWinner();
        if (winner != ' ') {
            board.printBoard();
            std::cout << ">>> " << current->getName() << " (" << winner << ") wins! <<<\n";
            if (winner == 'X') {
                ++scoreX;
            } else {
                ++scoreO;
            }
            break;
        }

        if (board.isFull()) {
            board.printBoard();
            std::cout << ">>> It's a draw! <<<\n";
            ++draws;
            break;
        }

        std::swap(current, other);
    }

    printScoreboard();
}

void Game::run() {
    setupMatch();

    while (true) {
        std::cout << "\nWho should move first?\n";
        std::cout << "  1. " << player1->getName() << " (" << player1->getSymbol() << ")\n";
        std::cout << "  2. " << player2->getName() << " (" << player2->getSymbol() << ")\n";
        int starter = readIntInRange("Choice (1-2): ", 1, 2);

        playRound(starter == 1);

        std::cout << "\nWhat next?\n";
        std::cout << "  1. Play New Round (same setup)\n";
        std::cout << "  2. Change Mode / Difficulty\n";
        std::cout << "  3. Reset Score & Play New Round\n";
        std::cout << "  4. Exit\n";
        int action = readIntInRange("Choice (1-4): ", 1, 4);

        if (action == 1) {
            continue;
        } else if (action == 2) {
            setupMatch();
        } else if (action == 3) {
            scoreX = 0;
            scoreO = 0;
            draws = 0;
            std::cout << "Scoreboard reset to 0.\n";
        } else {
            std::cout << "Thanks for playing!\n";
            break;
        }
    }
}
