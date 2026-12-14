#include "HumanPlayer.h"
#include <iostream>
#include <limits>

HumanPlayer::HumanPlayer(char symbol, const std::string& name)
    : Player(symbol, name) {}

std::pair<int, int> HumanPlayer::chooseMove(const Board& board) {
    int choice = 0;
    while (true) {
        std::cout << name << " (" << symbol << "), enter a cell number (1-9): ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number between 1 and 9.\n";
            continue;
        }

        if (choice < 1 || choice > 9) {
            std::cout << "Out of range. Please choose a cell from 1 to 9.\n";
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;
        if (!board.isCellEmpty(row, col)) {
            std::cout << "Cell " << choice << " is already occupied. Try another.\n";
            continue;
        }

        return {row, col};
    }
}
