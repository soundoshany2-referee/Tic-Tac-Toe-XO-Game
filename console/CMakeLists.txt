cmake_minimum_required(VERSION 3.16)
project(TicTacToeOOP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(tictactoe
    main.cpp
    Board.cpp
    HumanPlayer.cpp
    Strategies.cpp
    ComputerPlayer.cpp
    Game.cpp
)

add_executable(tests
    tests.cpp
    Board.cpp
    Strategies.cpp
    ComputerPlayer.cpp
)
