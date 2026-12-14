#include "Board.h"
#include <iostream>

Board::Board() {
    reset();
}

void Board::reset() {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            grid[r][c] = ' ';
        }
    }
}

bool Board::isCellEmpty(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return false;
    }
    return grid[row][col] == ' ';
}

bool Board::placeMove(int row, int col, char symbol) {
    if (!isCellEmpty(row, col)) {
        return false;
    }
    if (symbol != 'X' && symbol != 'O') {
        return false;
    }
    grid[row][col] = symbol;
    return true;
}

char Board::getCell(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) {
        return ' ';
    }
    return grid[row][col];
}

char Board::checkWinner() const {
    // Check rows
    for (int r = 0; r < 3; ++r) {
        if (grid[r][0] != ' ' &&
            grid[r][0] == grid[r][1] &&
            grid[r][1] == grid[r][2]) {
            return grid[r][0];
        }
    }

    // Check columns
    for (int c = 0; c < 3; ++c) {
        if (grid[0][c] != ' ' &&
            grid[0][c] == grid[1][c] &&
            grid[1][c] == grid[2][c]) {
            return grid[0][c];
        }
    }

    // Check main diagonal
    if (grid[0][0] != ' ' &&
        grid[0][0] == grid[1][1] &&
        grid[1][1] == grid[2][2]) {
        return grid[0][0];
    }

    // Check anti-diagonal
    if (grid[0][2] != ' ' &&
        grid[0][2] == grid[1][1] &&
        grid[1][1] == grid[2][0]) {
        return grid[0][2];
    }

    return ' ';
}

bool Board::isFull() const {
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[r][c] == ' ') {
                return false;
            }
        }
    }
    return true;
}

std::vector<std::pair<int, int>> Board::getAvailableMoves() const {
    std::vector<std::pair<int, int>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (grid[r][c] == ' ') {
                moves.emplace_back(r, c);
            }
        }
    }
    return moves;
}

void Board::printBoard() const {
    std::cout << "\n";
    for (int r = 0; r < 3; ++r) {
        std::cout << " ";
        for (int c = 0; c < 3; ++c) {
            char cell = grid[r][c];
            if (cell == ' ') {
                int cellNum = r * 3 + c + 1;
                std::cout << " " << cellNum << " ";
            } else {
                std::cout << " " << cell << " ";
            }
            if (c < 2) {
                std::cout << "|";
            }
        }
        std::cout << "\n";
        if (r < 2) {
            std::cout << " ---+---+---\n";
        }
    }
    std::cout << "\n";
}
