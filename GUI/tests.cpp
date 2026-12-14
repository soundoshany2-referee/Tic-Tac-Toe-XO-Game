#include "Board.h"
#include "ComputerPlayer.h"
#include "Strategies.h"
#include <cassert>
#include <iostream>

static void testRowWins() {
    for (int r = 0; r < 3; ++r) {
        Board b;
        assert(b.placeMove(r, 0, 'X'));
        assert(b.placeMove(r, 1, 'X'));
        assert(b.placeMove(r, 2, 'X'));
        assert(b.checkWinner() == 'X');
    }
    std::cout << "[PASS] Row win conditions (rows 0, 1, 2)\n";
}

static void testColumnWins() {
    for (int c = 0; c < 3; ++c) {
        Board b;
        assert(b.placeMove(0, c, 'O'));
        assert(b.placeMove(1, c, 'O'));
        assert(b.placeMove(2, c, 'O'));
        assert(b.checkWinner() == 'O');
    }
    std::cout << "[PASS] Column win conditions (cols 0, 1, 2)\n";
}

static void testDiagonalWins() {
    // Main diagonal
    Board b1;
    b1.placeMove(0, 0, 'X');
    b1.placeMove(1, 1, 'X');
    b1.placeMove(2, 2, 'X');
    assert(b1.checkWinner() == 'X');

    // Anti-diagonal
    Board b2;
    b2.placeMove(0, 2, 'O');
    b2.placeMove(1, 1, 'O');
    b2.placeMove(2, 0, 'O');
    assert(b2.checkWinner() == 'O');

    std::cout << "[PASS] Diagonal win conditions (main & anti-diagonal)\n";
}

static void testDrawCondition() {
    // X O X
    // X O O
    // O X X
    Board b;
    b.placeMove(0, 0, 'X'); b.placeMove(0, 1, 'O'); b.placeMove(0, 2, 'X');
    b.placeMove(1, 0, 'X'); b.placeMove(1, 1, 'O'); b.placeMove(1, 2, 'O');
    b.placeMove(2, 0, 'O'); b.placeMove(2, 1, 'X'); b.placeMove(2, 2, 'X');

    assert(b.checkWinner() == ' ');
    assert(b.isFull() == true);
    std::cout << "[PASS] Draw condition (full board, no winner)\n";
}

static void testMoveValidationAndReset() {
    Board b;
    assert(b.placeMove(1, 1, 'X') == true);
    assert(b.placeMove(1, 1, 'O') == false); // Occupied cell
    assert(b.placeMove(-1, 0, 'X') == false); // Out of bounds
    assert(b.placeMove(3, 3, 'X') == false);  // Out of bounds
    assert(b.placeMove(0, 0, 'Z') == false);  // Invalid symbol

    b.reset();
    assert(b.isCellEmpty(1, 1) == true);
    assert(b.checkWinner() == ' ');
    assert(b.isFull() == false);
    std::cout << "[PASS] Move validation (encapsulation) & board reset\n";
}

static void testMediumStrategyWinAndBlock() {
    MediumStrategy med;

    // Should take immediate winning move at (0, 2)
    Board bWin;
    bWin.placeMove(0, 0, 'O');
    bWin.placeMove(0, 1, 'O');
    bWin.placeMove(1, 0, 'X');
    bWin.placeMove(2, 2, 'X');
    auto mWin = med.chooseMove(bWin, 'O');
    assert(mWin.first == 0 && mWin.second == 2);

    // Should block opponent's winning move at (2, 2)
    Board bBlock;
    bBlock.placeMove(0, 0, 'X');
    bBlock.placeMove(1, 1, 'X');
    bBlock.placeMove(0, 2, 'O');
    auto mBlock = med.chooseMove(bBlock, 'O');
    assert(mBlock.first == 2 && mBlock.second == 2);

    std::cout << "[PASS] MediumStrategy (win when possible, block opponent)\n";
}

static void testMinimaxNeverLoses() {
    // Exhaustively test every possible human move sequence against Minimax (AI as O, Human X starts)
    MinimaxStrategy ai;

    auto playAllHumanBranches = [&](auto& self, Board board, bool humanTurn) -> void {
        char winner = board.checkWinner();
        if (winner == 'X') {
            assert(false && "Human should never beat Minimax!");
        }
        if (winner == 'O' || board.isFull()) {
            return;
        }
        if (humanTurn) {
            for (const auto& move : board.getAvailableMoves()) {
                Board next = board;
                next.placeMove(move.first, move.second, 'X');
                self(self, next, false);
            }
        } else {
            auto move = ai.chooseMove(board, 'O');
            assert(board.placeMove(move.first, move.second, 'O'));
            self(self, board, true);
        }
    };

    Board emptyBoard;
    playAllHumanBranches(playAllHumanBranches, emptyBoard, true);
    std::cout << "[PASS] MinimaxStrategy exhaustive check (unbeatable across all game trees)\n";
}

static void testPolymorphismAndStrategySwap() {
    Board b;
    b.placeMove(0, 0, 'X');
    b.placeMove(0, 1, 'X');

    auto comp = std::make_unique<ComputerPlayer>('O', std::make_unique<RandomStrategy>(), "Bot");
    Player* polyPlayer = comp.get();
    assert(polyPlayer->getSymbol() == 'O');

    // Swap strategy at runtime without changing ComputerPlayer
    comp->setStrategy(std::make_unique<MinimaxStrategy>());
    auto move = polyPlayer->chooseMove(b);
    assert(move.first == 0 && move.second == 2); // Must block X at (0, 2)
    std::cout << "[PASS] Polymorphism & runtime Strategy pattern swap\n";
}

int main() {
    std::cout << "Running Tic-Tac-Toe OOP Test Suite...\n\n";
    testRowWins();
    testColumnWins();
    testDiagonalWins();
    testDrawCondition();
    testMoveValidationAndReset();
    testMediumStrategyWinAndBlock();
    testMinimaxNeverLoses();
    testPolymorphismAndStrategySwap();
    std::cout << "\nAll 8 test suites passed successfully!\n";
    return 0;
}
