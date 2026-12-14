#include "ComputerPlayer.h"
#include <iostream>
#include <stdexcept>

ComputerPlayer::ComputerPlayer(char symbol, std::unique_ptr<Strategy> strategy,
                               const std::string& name)
    : Player(symbol, name), strategy(std::move(strategy)) {
    if (!this->strategy) {
        throw std::invalid_argument("ComputerPlayer requires a valid Strategy.");
    }
}

void ComputerPlayer::setStrategy(std::unique_ptr<Strategy> newStrategy) {
    if (!newStrategy) {
        throw std::invalid_argument("Strategy cannot be null.");
    }
    strategy = std::move(newStrategy);
}

std::string ComputerPlayer::getStrategyName() const {
    return strategy->getName();
}

std::pair<int, int> ComputerPlayer::chooseMove(const Board& board) {
    auto move = strategy->chooseMove(board, symbol);
    int cellNum = move.first * 3 + move.second + 1;
    std::cout << name << " (" << symbol << " - " << strategy->getName()
              << ") chose cell " << cellNum << ".\n";
    return move;
}
