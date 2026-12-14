cmake_minimum_required(VERSION 3.16)
project(TicTacToeGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tictactoe_gui WIN32
    main_gui.cpp
    GameGUI.cpp
    Board.cpp
    HumanPlayer.cpp
    Strategies.cpp
    ComputerPlayer.cpp
)

if (WIN32)
    target_link_libraries(tictactoe_gui PRIVATE user32 gdi32)
endif()

add_executable(tests
    tests.cpp
    Board.cpp
    Strategies.cpp
    ComputerPlayer.cpp
)
