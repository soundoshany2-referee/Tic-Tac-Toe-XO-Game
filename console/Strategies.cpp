#include "Strategies.h"
#include <algorithm>
#include <limits>

RandomStrategy::RandomStrategy() : rng(std::random_device{}()) {}

std::pair<int, int> RandomStrategy::chooseMove(const Board& board, char /*computerSymbol*/) {
    auto moves = board.getAvailableMoves();
    if (moves.empty()) {
        return {-1, -1};
    }
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

MediumStrategy::MediumStrategy() : rng(std::random_device{}()) {}

std::pair<int, int> MediumStrategy::findWinningMove(const Board& board, char symbol) const {
    auto moves = board.getAvailableMoves();
    for (const auto& move : moves) {
        Board copy = board;
        copy.placeMove(move.first, move.second, symbol);
        if (copy.checkWinner() == symbol) {
            return move;
        }
    }
    return {-1, -1};
}

std::pair<int, int> MediumStrategy::chooseMove(const Board& board, char computerSymbol) {
    char opponentSymbol = (computerSymbol == 'X') ? 'O' : 'X';

    // 1. Win immediately if possible
    auto winMove = findWinningMove(board, computerSymbol);
    if (winMove.first != -1) {
        return winMove;
    }

    // 2. Block opponent's immediate win
    auto blockMove = findWinningMove(board, opponentSymbol);
    if (blockMove.first != -1) {
        return blockMove;
    }

    // 3. Otherwise pick a random available cell
    auto moves = board.getAvailableMoves();
    if (moves.empty()) {
        return {-1, -1};
    }
    std::uniform_int_distribution<std::size_t> dist(0, moves.size() - 1);
    return moves[dist(rng)];
}

int MinimaxStrategy::minimax(Board board, int depth, bool isMaximizing,
                             char aiSymbol, char humanSymbol) const {
    char winner = board.checkWinner();
    if (winner == aiSymbol) {
        return 10 - depth;
    }
    if (winner == humanSymbol) {
        return depth - 10;
    }
    if (board.isFull()) {
        return 0;
    }

    auto moves = board.getAvailableMoves();
    if (isMaximizing) {
        int bestScore = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            Board next = board;
            next.placeMove(move.first, move.second, aiSymbol);
            int score = minimax(next, depth + 1, false, aiSymbol, humanSymbol);
            bestScore = std::max(bestScore, score);
        }
        return bestScore;
    } else {
        int bestScore = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            Board next = board;
            next.placeMove(move.first, move.second, humanSymbol);
            int score = minimax(next, depth + 1, true, aiSymbol, humanSymbol);
            bestScore = std::min(bestScore, score);
        }
        return bestScore;
    }
}

std::pair<int, int> MinimaxStrategy::chooseMove(const Board& board, char computerSymbol) {
    char humanSymbol = (computerSymbol == 'X') ? 'O' : 'X';
    auto moves = board.getAvailableMoves();
    if (moves.empty()) {
        return {-1, -1};
    }

    // Fast path for empty board: center (1, 1) is always optimal
    if (moves.size() == 9) {
        return {1, 1};
    }

    int bestScore = std::numeric_limits<int>::min();
    std::pair<int, int> bestMove = moves[0];

    for (const auto& move : moves) {
        Board next = board;
        next.placeMove(move.first, move.second, computerSymbol);
        int score = minimax(next, 0, false, computerSymbol, humanSymbol);
        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }
    return bestMove;
}
