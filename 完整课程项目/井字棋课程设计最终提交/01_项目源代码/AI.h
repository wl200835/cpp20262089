#pragma once
#include "Board.h"
#include <utility>

class AI {
public:
    // 返回棋盘下标（行、列），策略为 0 时随机，策略为 1 时 Minimax 搜索
    static std::pair<int, int> chooseMove(Board& board, char aiPlayer, int strategy);
    static std::pair<int, int> randomMove(const Board& board);
    static std::pair<int, int> bestMove(Board& board, char aiPlayer);
private:
    static int minimax(Board& board, char current, char aiPlayer, int depth);
    static char opponent(char player);
};
