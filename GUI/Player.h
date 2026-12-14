#ifndef PLAYER_H
#define PLAYER_H

#include "Board.h"
#include <string>
#include <utility>

class Player {
protected:
    char symbol;
    std::string name;

public:
    Player(char symbol, const std::string& name)
        : symbol(symbol), name(name) {}
    virtual ~Player() = default;

    char getSymbol() const { return symbol; }
    const std::string& getName() const { return name; }

    virtual std::pair<int, int> chooseMove(const Board& board) = 0;
};

#endif // PLAYER_H
