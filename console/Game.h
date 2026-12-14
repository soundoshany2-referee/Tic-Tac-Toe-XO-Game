#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"
#include <memory>

class Game {
private:
    Board board;
    std::unique_ptr<Player> player1;
    std::unique_ptr<Player> player2;
    int scoreX;
    int scoreO;
    int draws;

    void setupMatch();
    void playRound(bool player1Starts);
    void printScoreboard() const;
    int readIntInRange(const std::string& prompt, int minVal, int maxVal) const;
    char readSymbolChoice() const;

public:
    Game();
    void run();
};

#endif // GAME_H
