#ifndef STRATEGIES_H
#define STRATEGIES_H

#include "Strategy.h"
#include <random>

class RandomStrategy : public Strategy {
private:
    std::mt19937 rng;

public:
    RandomStrategy();
    std::pair<int, int> chooseMove(const Board& board, char computerSymbol) override;
    std::string getName() const override { return "Easy (Random)"; }
};

class MediumStrategy : public Strategy {
private:
    std::mt19937 rng;
    std::pair<int, int> findWinningMove(const Board& board, char symbol) const;

public:
    MediumStrategy();
    std::pair<int, int> chooseMove(const Board& board, char computerSymbol) override;
    std::string getName() const override { return "Medium (Win/Block)"; }
};

class MinimaxStrategy : public Strategy {
private:
    int minimax(Board board, int depth, bool isMaximizing, char aiSymbol, char humanSymbol) const;

public:
    std::pair<int, int> chooseMove(const Board& board, char computerSymbol) override;
    std::string getName() const override { return "Hard (Minimax)"; }
};

#endif // STRATEGIES_H
