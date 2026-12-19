#include "Board.h"
#include <iostream>

Board::Board() { reset(); }

void Board::reset() {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            cells[r][c] = ' ';
}

void Board::display() const {
    std::cout << "\n";
    for (int r = 0; r < 3; ++r) {
        std::cout << " ";
        for (int c = 0; c < 3; ++c) {
            std::cout << (cells[r][c] == ' ' ? char('1' + r * 3 + c) : cells[r][c]);
            if (c < 2) std::cout << " | ";
        }
        std::cout << "\n";
        if (r < 2) std::cout << "---+---+---\n";
    }
    std::cout << "\n";
}

bool Board::isValidMove(int row, int col) const {
    return row >= 0 && row < 3 && col >= 0 && col < 3 && cells[row][col] == ' ';
}

bool Board::placeMove(int row, int col, char player) {
    if ((player != 'X' && player != 'O') || !isValidMove(row, col)) return false;
    cells[row][col] = player;
    return true;
}

char Board::checkWinner() const {
    for (int r = 0; r < 3; ++r)
        if (cells[r][0] != ' ' && cells[r][0] == cells[r][1] && cells[r][1] == cells[r][2])
            return cells[r][0];

    for (int c = 0; c < 3; ++c)
        if (cells[0][c] != ' ' && cells[0][c] == cells[1][c] && cells[1][c] == cells[2][c])
            return cells[0][c];

    if (cells[0][0] != ' ' && cells[0][0] == cells[1][1] && cells[1][1] == cells[2][2])
        return cells[0][0];
    if (cells[0][2] != ' ' && cells[0][2] == cells[1][1] && cells[1][1] == cells[2][0])
        return cells[0][2];

    return isFull() ? 'D' : ' ';
}

bool Board::isFull() const {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (cells[r][c] == ' ') return false;
    return true;
}

char Board::at(int row, int col) const {
    if (row < 0 || row >= 3 || col < 0 || col >= 3) return '?';
    return cells[row][col];
}

void Board::setCell(int row, int col, char value) {
    if (row >= 0 && row < 3 && col >= 0 && col < 3)
        cells[row][col] = value;
}
