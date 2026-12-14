#ifndef HUMAN_PLAYER_H
#define HUMAN_PLAYER_H

#include "Player.h"

class HumanPlayer : public Player {
private:
    std::pair<int, int> pendingMove;

public:
    HumanPlayer(char symbol, const std::string& name = "Human");

    void setPendingMove(int row, int col);
    std::pair<int, int> chooseMove(const Board& board) override;
};

#endif // HUMAN_PLAYER_H
