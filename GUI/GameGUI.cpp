#include "GameGUI.h"
#include "ComputerPlayer.h"
#include "HumanPlayer.h"
#include "Strategies.h"
#include <sstream>

namespace {
constexpr int ID_RADIO_PVP = 101;
constexpr int ID_RADIO_PVC = 102;
constexpr int ID_COMBO_DIFF = 103;
constexpr int ID_RADIO_SYMX = 104;
constexpr int ID_RADIO_SYMO = 105;
constexpr int ID_RADIO_FIRST1 = 106;
constexpr int ID_RADIO_FIRST2 = 107;
constexpr int ID_BTN_NEW_ROUND = 108;
constexpr int ID_BTN_RESET_SCORE = 109;
constexpr UINT_PTR TIMER_AI_MOVE = 1;
} // namespace

GameGUI::GameGUI()
    : hwnd(nullptr),
      radioPvP(nullptr),
      radioPvC(nullptr),
      comboDifficulty(nullptr),
      radioSymX(nullptr),
      radioSymO(nullptr),
      radioFirstP1(nullptr),
      radioFirstP2(nullptr),
      labelStatus(nullptr),
      labelScore(nullptr),
      btnNewRound(nullptr),
      btnResetScore(nullptr),
      uiFont(nullptr),
      boldFont(nullptr),
      currentPlayer(nullptr),
      isVsComputer(true),
      difficultyIndex(2),
      p1Symbol('X'),
      player1Starts(true),
      roundOver(false),
      scoreP1(0),
      scoreP2(0),
      draws(0) {}

GameGUI::~GameGUI() {
    if (uiFont) DeleteObject(uiFont);
    if (boldFont) DeleteObject(boldFont);
}

bool GameGUI::init(HINSTANCE hInstance, int nCmdShow) {
    const char CLASS_NAME[] = "TicTacToeWin32Class";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = GameGUI::WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);

    if (!RegisterClassA(&wc)) {
        return false;
    }

    uiFont = CreateFontA(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                         DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                         CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    boldFont = CreateFontA(17, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                           DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                           CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rc = {0, 0, 390, 565};
    AdjustWindowRect(&rc, style, FALSE);

    hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "Tic-Tac-Toe",
        style,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rc.right - rc.left, rc.bottom - rc.top,
        nullptr, nullptr, hInstance, this
    );

    if (!hwnd) {
        return false;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    return true;
}

int GameGUI::run() {
    MSG msg = {};
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK GameGUI::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    GameGUI* self = nullptr;
    if (uMsg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTA*>(lParam);
        self = static_cast<GameGUI*>(cs->lpCreateParams);
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        self->hwnd = hwnd;
    } else {
        self = reinterpret_cast<GameGUI*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
    }

    if (self) {
        return self->handleMessage(uMsg, wParam, lParam);
    }
    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}

void GameGUI::createControls(HWND parent) {
    auto applyFont = [this](HWND ctrl, HFONT f) {
        SendMessageA(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    };

    HWND lblMode = CreateWindowExA(0, "STATIC", "Game mode",
                                   WS_CHILD | WS_VISIBLE,
                                   24, 14, 150, 20, parent, nullptr, nullptr, nullptr);
    applyFont(lblMode, boldFont);

    radioPvP = CreateWindowExA(0, "BUTTON", "Player vs Player",
                               WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP,
                               24, 38, 155, 22, parent,
                               reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_RADIO_PVP)),
                               nullptr, nullptr);
    radioPvC = CreateWindowExA(0, "BUTTON", "Player vs Computer",
                               WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
                               24, 62, 165, 22, parent,
                               reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_RADIO_PVC)),
                               nullptr, nullptr);
    applyFont(radioPvP, uiFont);
    applyFont(radioPvC, uiFont);
    SendMessageA(radioPvC, BM_SETCHECK, BST_CHECKED, 0);

    HWND lblDiff = CreateWindowExA(0, "STATIC", "Difficulty:",
                                   WS_CHILD | WS_VISIBLE,
                                   24, 94, 70, 22, parent, nullptr, nullptr, nullptr);
    applyFont(lblDiff, uiFont);

    comboDifficulty = CreateWindowExA(0, "COMBOBOX", "",
                                      WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL,
                                      100, 90, 140, 110, parent,
                                      reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_COMBO_DIFF)),
                                      nullptr, nullptr);
    applyFont(comboDifficulty, uiFont);
    SendMessageA(comboDifficulty, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>("Easy (Random)"));
    SendMessageA(comboDifficulty, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>("Medium (Block)"));
    SendMessageA(comboDifficulty, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>("Hard (Minimax)"));
    SendMessageA(comboDifficulty, CB_SETCURSEL, 2, 0);

    // Right column: Symbol & First turn
    HWND lblSym = CreateWindowExA(0, "STATIC", "Your Symbol",
                                  WS_CHILD | WS_VISIBLE,
                                  230, 14, 120, 20, parent, nullptr, nullptr, nullptr);
    applyFont(lblSym, boldFont);

    radioSymX = CreateWindowExA(0, "BUTTON", "Play X",
                                WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP,
                                230, 38, 70, 22, parent,
                                reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_RADIO_SYMX)),
                                nullptr, nullptr);
    radioSymO = CreateWindowExA(0, "BUTTON", "Play O",
                                WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
                                302, 38, 70, 22, parent,
                                reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_RADIO_SYMO)),
                                nullptr, nullptr);
    applyFont(radioSymX, uiFont);
    applyFont(radioSymO, uiFont);
    SendMessageA(radioSymX, BM_SETCHECK, BST_CHECKED, 0);

    HWND lblFirst = CreateWindowExA(0, "STATIC", "First Move:",
                                    WS_CHILD | WS_VISIBLE,
                                    230, 66, 120, 20, parent, nullptr, nullptr, nullptr);
    applyFont(lblFirst, uiFont);

    radioFirstP1 = CreateWindowExA(0, "BUTTON", "You / P1",
                                   WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP,
                                   230, 88, 82, 22, parent,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_RADIO_FIRST1)),
                                   nullptr, nullptr);
    radioFirstP2 = CreateWindowExA(0, "BUTTON", "AI / P2",
                                   WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
                                   312, 88, 72, 22, parent,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_RADIO_FIRST2)),
                                   nullptr, nullptr);
    applyFont(radioFirstP1, uiFont);
    applyFont(radioFirstP2, uiFont);
    SendMessageA(radioFirstP1, BM_SETCHECK, BST_CHECKED, 0);

    // Status & Scoreboard below 3x3 board
    labelStatus = CreateWindowExA(0, "STATIC", "Your turn (X)",
                                  WS_CHILD | WS_VISIBLE | SS_CENTER,
                                  20, 460, 350, 24, parent, nullptr, nullptr, nullptr);
    applyFont(labelStatus, boldFont);

    labelScore = CreateWindowExA(0, "STATIC", "Score - You: 0   Computer: 0   Draws: 0",
                                 WS_CHILD | WS_VISIBLE | SS_CENTER,
                                 20, 486, 350, 22, parent, nullptr, nullptr, nullptr);
    applyFont(labelScore, uiFont);

    btnNewRound = CreateWindowExA(0, "BUTTON", "New Round",
                                  WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                  60, 518, 125, 32, parent,
                                  reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_NEW_ROUND)),
                                  nullptr, nullptr);
    btnResetScore = CreateWindowExA(0, "BUTTON", "Reset Score",
                                    WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                                    205, 518, 125, 32, parent,
                                    reinterpret_cast<HMENU>(static_cast<INT_PTR>(ID_BTN_RESET_SCORE)),
                                    nullptr, nullptr);
    applyFont(btnNewRound, uiFont);
    applyFont(btnResetScore, uiFont);
}

void GameGUI::setupPlayers() {
    char p2Symbol = (p1Symbol == 'X') ? 'O' : 'X';
    if (isVsComputer) {
        std::unique_ptr<Strategy> strat;
        if (difficultyIndex == 0) {
            strat = std::make_unique<RandomStrategy>();
        } else if (difficultyIndex == 1) {
            strat = std::make_unique<MediumStrategy>();
        } else {
            strat = std::make_unique<MinimaxStrategy>();
        }
        player1 = std::make_unique<HumanPlayer>(p1Symbol, "You");
        player2 = std::make_unique<ComputerPlayer>(p2Symbol, std::move(strat), "Computer");
    } else {
        player1 = std::make_unique<HumanPlayer>(p1Symbol, "Player 1");
        player2 = std::make_unique<HumanPlayer>(p2Symbol, "Player 2");
    }
}

void GameGUI::startNewRound() {
    KillTimer(hwnd, TIMER_AI_MOVE);
    board.reset();
    setupPlayers();
    roundOver = false;
    currentPlayer = player1Starts ? player1.get() : player2.get();
    updateStatusAndScoreLabels();
    InvalidateRect(hwnd, nullptr, TRUE);
    triggerComputerTurnIfNeeded();
}

void GameGUI::updateStatusAndScoreLabels(const std::string& customStatus) {
    if (!customStatus.empty()) {
        SetWindowTextA(labelStatus, customStatus.c_str());
    } else if (currentPlayer) {
        std::string msg = currentPlayer->getName() + "'s turn (" +
                          std::string(1, currentPlayer->getSymbol()) + ")";
        SetWindowTextA(labelStatus, msg.c_str());
    }

    std::ostringstream oss;
    if (isVsComputer) {
        oss << "Score - You: " << scoreP1
            << "   Computer: " << scoreP2
            << "   Draws: " << draws;
    } else {
        oss << "Score - P1: " << scoreP1
            << "   P2: " << scoreP2
            << "   Draws: " << draws;
    }
    SetWindowTextA(labelScore, oss.str().c_str());
}

void GameGUI::finishMoveAndCheckState() {
    InvalidateRect(hwnd, nullptr, FALSE);
    char winner = board.checkWinner();
    if (winner != ' ') {
        roundOver = true;
        if (winner == player1->getSymbol()) {
            ++scoreP1;
        } else {
            ++scoreP2;
        }
        std::string msg = currentPlayer->getName() + " (" +
                          std::string(1, winner) + ") wins!";
        updateStatusAndScoreLabels(msg);
        return;
    }

    if (board.isFull()) {
        roundOver = true;
        ++draws;
        updateStatusAndScoreLabels("It's a draw!");
        return;
    }

    currentPlayer = (currentPlayer == player1.get()) ? player2.get() : player1.get();
    updateStatusAndScoreLabels();
    triggerComputerTurnIfNeeded();
}

void GameGUI::triggerComputerTurnIfNeeded() {
    if (roundOver || !isVsComputer) return;
    if (dynamic_cast<ComputerPlayer*>(currentPlayer) != nullptr) {
        SetTimer(hwnd, TIMER_AI_MOVE, 220, nullptr);
    }
}

void GameGUI::handleBoardClick(int x, int y) {
    if (roundOver) return;
    auto* human = dynamic_cast<HumanPlayer*>(currentPlayer);
    if (!human) return; // Ignore clicks while Computer is thinking

    if (x < BOARD_X || x >= BOARD_X + BOARD_SIZE ||
        y < BOARD_Y || y >= BOARD_Y + BOARD_SIZE) {
        return;
    }

    int col = (x - BOARD_X) / CELL_SIZE;
    int row = (y - BOARD_Y) / CELL_SIZE;

    if (!board.isCellEmpty(row, col)) {
        return;
    }

    human->setPendingMove(row, col);
    auto move = currentPlayer->chooseMove(board);
    if (board.placeMove(move.first, move.second, currentPlayer->getSymbol())) {
        finishMoveAndCheckState();
    }
}

void GameGUI::drawX(HDC hdc, int row, int col) {
    HPEN pen = CreatePen(PS_SOLID, 5, RGB(30, 90, 175));
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    int pad = 20;
    int x1 = BOARD_X + col * CELL_SIZE + pad;
    int y1 = BOARD_Y + row * CELL_SIZE + pad;
    int x2 = BOARD_X + (col + 1) * CELL_SIZE - pad;
    int y2 = BOARD_Y + (row + 1) * CELL_SIZE - pad;

    MoveToEx(hdc, x1, y1, nullptr);
    LineTo(hdc, x2, y2);
    MoveToEx(hdc, x2, y1, nullptr);
    LineTo(hdc, x1, y2);

    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void GameGUI::drawO(HDC hdc, int row, int col) {
    HPEN pen = CreatePen(PS_SOLID, 5, RGB(200, 50, 45));
    HGDIOBJ oldPen = SelectObject(hdc, pen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));

    int pad = 18;
    int x1 = BOARD_X + col * CELL_SIZE + pad;
    int y1 = BOARD_Y + row * CELL_SIZE + pad;
    int x2 = BOARD_X + (col + 1) * CELL_SIZE - pad;
    int y2 = BOARD_Y + (row + 1) * CELL_SIZE - pad;

    Ellipse(hdc, x1, y1, x2, y2);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
}

void GameGUI::drawBoard(HDC hdc) {
    RECT boardRect = {BOARD_X, BOARD_Y, BOARD_X + BOARD_SIZE, BOARD_Y + BOARD_SIZE};
    HBRUSH whiteBrush = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdc, &boardRect, whiteBrush);
    DeleteObject(whiteBrush);

    HPEN gridPen = CreatePen(PS_SOLID, 2, RGB(45, 55, 72));
    HGDIOBJ oldPen = SelectObject(hdc, gridPen);
    HGDIOBJ oldBrush = SelectObject(hdc, GetStockObject(NULL_BRUSH));

    Rectangle(hdc, BOARD_X, BOARD_Y, BOARD_X + BOARD_SIZE, BOARD_Y + BOARD_SIZE);
    for (int i = 1; i < 3; ++i) {
        MoveToEx(hdc, BOARD_X + i * CELL_SIZE, BOARD_Y, nullptr);
        LineTo(hdc, BOARD_X + i * CELL_SIZE, BOARD_Y + BOARD_SIZE);

        MoveToEx(hdc, BOARD_X, BOARD_Y + i * CELL_SIZE, nullptr);
        LineTo(hdc, BOARD_X + BOARD_SIZE, BOARD_Y + i * CELL_SIZE);
    }

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(gridPen);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            char cell = board.getCell(r, c);
            if (cell == 'X') {
                drawX(hdc, r, c);
            } else if (cell == 'O') {
                drawO(hdc, r, c);
            }
        }
    }
}

LRESULT GameGUI::handleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        createControls(hwnd);
        startNewRound();
        return 0;

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);

        if (id == ID_RADIO_PVP || id == ID_RADIO_PVC) {
            isVsComputer = (SendMessageA(radioPvC, BM_GETCHECK, 0, 0) == BST_CHECKED);
            EnableWindow(comboDifficulty, isVsComputer ? TRUE : FALSE);
            scoreP1 = 0;
            scoreP2 = 0;
            draws = 0;
            startNewRound();
        } else if (id == ID_COMBO_DIFF && code == CBN_SELCHANGE) {
            difficultyIndex = static_cast<int>(SendMessageA(comboDifficulty, CB_GETCURSEL, 0, 0));
            startNewRound();
        } else if (id == ID_RADIO_SYMX || id == ID_RADIO_SYMO) {
            p1Symbol = (SendMessageA(radioSymX, BM_GETCHECK, 0, 0) == BST_CHECKED) ? 'X' : 'O';
            startNewRound();
        } else if (id == ID_RADIO_FIRST1 || id == ID_RADIO_FIRST2) {
            player1Starts = (SendMessageA(radioFirstP1, BM_GETCHECK, 0, 0) == BST_CHECKED);
            startNewRound();
        } else if (id == ID_BTN_NEW_ROUND) {
            startNewRound();
        } else if (id == ID_BTN_RESET_SCORE) {
            scoreP1 = 0;
            scoreP2 = 0;
            draws = 0;
            startNewRound();
        }
        return 0;
    }

    case WM_LBUTTONDOWN: {
        int x = static_cast<int>(static_cast<short>(LOWORD(lParam)));
        int y = static_cast<int>(static_cast<short>(HIWORD(lParam)));
        handleBoardClick(x, y);
        return 0;
    }

    case WM_TIMER:
        if (wParam == TIMER_AI_MOVE) {
            KillTimer(hwnd, TIMER_AI_MOVE);
            if (!roundOver && currentPlayer) {
                auto move = currentPlayer->chooseMove(board);
                if (board.placeMove(move.first, move.second, currentPlayer->getSymbol())) {
                    finishMoveAndCheckState();
                }
            }
        }
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        drawBoard(hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        KillTimer(hwnd, TIMER_AI_MOVE);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, uMsg, wParam, lParam);
}
