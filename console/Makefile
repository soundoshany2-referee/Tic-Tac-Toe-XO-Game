CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

CORE_SRCS = Board.cpp HumanPlayer.cpp Strategies.cpp ComputerPlayer.cpp Game.cpp

all: tictactoe tests

tictactoe: main.cpp $(CORE_SRCS)
	$(CXX) $(CXXFLAGS) -o tictactoe main.cpp $(CORE_SRCS)

tests: tests.cpp Board.cpp Strategies.cpp ComputerPlayer.cpp
	$(CXX) $(CXXFLAGS) -o tests tests.cpp Board.cpp Strategies.cpp ComputerPlayer.cpp

clean:
	rm -f tictactoe tests
