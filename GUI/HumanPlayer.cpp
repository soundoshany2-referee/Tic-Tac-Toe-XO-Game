#include "HumanPlayer.h"

HumanPlayer::HumanPlayer(char symbol, const std::string& name)
    : Player(symbol, name), pendingMove({-1, -1}) {}

void HumanPlayer::setPendingMove(int row, int col) {
    pendingMove = {row, col};
}

std::pair<int, int> HumanPlayer::chooseMove(const Board& board) {
    if (board.isCellEmpty(pendingMove.first, pendingMove.second)) {
        auto chosen = pendingMove;
        pendingMove = {-1, -1};
        return chosen;
    }
    return {-1, -1};
}
