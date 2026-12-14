#include "GameGUI.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE /*hPrevInstance*/,
                   LPSTR /*lpCmdLine*/, int nCmdShow) {
    GameGUI app;
    if (!app.init(hInstance, nCmdShow)) {
        MessageBoxA(nullptr, "Failed to initialize Tic-Tac-Toe window.",
                    "Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    return app.run();
}
