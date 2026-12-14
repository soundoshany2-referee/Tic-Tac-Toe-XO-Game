#ifndef STRATEGY_H
#define STRATEGY_H

#include "Board.h"
#include <string>
#include <utility>

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual std::pair<int, int> chooseMove(const Board& board, char computerSymbol) = 0;
    virtual std::string getName() const = 0;
};

#endif // STRATEGY_H
