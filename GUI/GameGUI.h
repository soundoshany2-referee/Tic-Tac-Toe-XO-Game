#ifndef GAME_GUI_H
#define GAME_GUI_H

#include "Board.h"
#include "Player.h"
#include <memory>
#include <string>
#include <windows.h>

class GameGUI {
private:
    HWND hwnd;
    HWND radioPvP;
    HWND radioPvC;
    HWND comboDifficulty;
    HWND radioSymX;
    HWND radioSymO;
    HWND radioFirstP1;
    HWND radioFirstP2;
    HWND labelStatus;
    HWND labelScore;
    HWND btnNewRound;
    HWND btnResetScore;
    HFONT uiFont;
    HFONT boldFont;

    Board board;
    std::unique_ptr<Player> player1;
    std::unique_ptr<Player> player2;
    Player* currentPlayer;

    bool isVsComputer;
    int difficultyIndex; // 0=Easy, 1=Medium, 2=Hard
    char p1Symbol;
    bool player1Starts;
    bool roundOver;

    int scoreP1;
    int scoreP2;
    int draws;

    static constexpr int BOARD_X = 60;
    static constexpr int BOARD_Y = 175;
    static constexpr int CELL_SIZE = 90;
    static constexpr int BOARD_SIZE = CELL_SIZE * 3;

    void createControls(HWND parent);
    void setupPlayers();
    void startNewRound();
    void handleBoardClick(int x, int y);
    void triggerComputerTurnIfNeeded();
    void finishMoveAndCheckState();
    void updateStatusAndScoreLabels(const std::string& customStatus = "");
    void drawBoard(HDC hdc);
    void drawX(HDC hdc, int row, int col);
    void drawO(HDC hdc, int row, int col);

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

public:
    GameGUI();
    ~GameGUI();

    bool init(HINSTANCE hInstance, int nCmdShow);
    int run();
};

#endif // GAME_GUI_H
