#pragma once
#include <string>
#include <vector>

struct Move {
    int row;
    int col;
    char player;
};

class Board {
private:
    char cells[3][3];

public:
    Board();
    void reset();
    void display() const;
    bool isValidMove(int row, int col) const;
    bool placeMove(int row, int col, char player);
    char checkWinner() const; // 'X'、'O'、' '（未结束）、'D'（和棋）
    bool isFull() const;
    char at(int row, int col) const;
    void setCell(int row, int col, char value);
};
