#ifndef HUMAN_PLAYER_H
#define HUMAN_PLAYER_H

#include "Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(char symbol, const std::string& name = "Human");
    std::pair<int, int> chooseMove(const Board& board) override;
};

#endif // HUMAN_PLAYER_H
