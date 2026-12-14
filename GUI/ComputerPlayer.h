#ifndef COMPUTER_PLAYER_H
#define COMPUTER_PLAYER_H

#include "Player.h"
#include "Strategy.h"
#include <memory>

class ComputerPlayer : public Player {
private:
    std::unique_ptr<Strategy> strategy;

public:
    ComputerPlayer(char symbol, std::unique_ptr<Strategy> strategy,
                   const std::string& name = "Computer");

    void setStrategy(std::unique_ptr<Strategy> newStrategy);
    std::string getStrategyName() const;
    std::pair<int, int> chooseMove(const Board& board) override;
};

#endif // COMPUTER_PLAYER_H
