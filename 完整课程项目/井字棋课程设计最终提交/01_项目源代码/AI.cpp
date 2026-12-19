#include "AI.h"
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>

char AI::opponent(char p) { return p == 'X' ? 'O' : 'X'; }

std::pair<int, int> AI::randomMove(const Board& board) {
    std::vector<std::pair<int, int>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board.isValidMove(r, c)) moves.push_back({r, c});
    if (moves.empty()) return {-1, -1};
    static bool seeded = false;
    if (!seeded) { std::srand(static_cast<unsigned>(std::time(nullptr))); seeded = true; }
    return moves[std::rand() % moves.size()];
}

int AI::minimax(Board& board, char current, char aiPlayer, int depth) {
    char result = board.checkWinner();
    if (result == aiPlayer) return 10 - depth;
    if (result == opponent(aiPlayer)) return depth - 10;
    if (result == 'D') return 0;

    bool maximizing = (current == aiPlayer);
    int best = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!board.isValidMove(r, c)) continue;
            board.setCell(r, c, current);                 // 递归前：模拟落子
            int score = minimax(board, opponent(current), aiPlayer, depth + 1);
            board.setCell(r, c, ' ');                     // 回溯：恢复棋盘状态
            if (maximizing) {
                if (score > best) best = score;
            } else {
                if (score < best) best = score;
            }
        }
    }
    return best;
}

std::pair<int, int> AI::bestMove(Board& board, char aiPlayer) {
    int bestScore = std::numeric_limits<int>::min();
    std::pair<int, int> choice = {-1, -1};
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (!board.isValidMove(r, c)) continue;
            board.setCell(r, c, aiPlayer);
            int score = minimax(board, opponent(aiPlayer), aiPlayer, 1);
            board.setCell(r, c, ' ');
            if (score > bestScore) {
                bestScore = score;
                choice = {r, c};
            }
        }
    }
    return choice;
}

std::pair<int, int> AI::chooseMove(Board& board, char aiPlayer, int strategy) {
    return strategy == 0 ? randomMove(board) : bestMove(board, aiPlayer);
}
