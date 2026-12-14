#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <utility>
#include <vector>

class Board {
private:
    std::array<std::array<char, 3>, 3> grid;

public:
    Board();

    void reset();
    bool placeMove(int row, int col, char symbol);
    bool isCellEmpty(int row, int col) const;
    char getCell(int row, int col) const;
    char checkWinner() const;
    bool isFull() const;
    std::vector<std::pair<int, int>> getAvailableMoves() const;
    void printBoard() const;
};

#endif // BOARD_H
