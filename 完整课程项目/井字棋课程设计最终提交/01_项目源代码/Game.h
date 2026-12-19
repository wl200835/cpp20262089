#pragma once
#include "Board.h"
#include "Record.h"

class Game {
private:
    RecordManager records;
    void playGame();
    void runTests() const;
    static bool exhaustiveNoLoss(Board& board, char current, char aiPlayer);
public:
    Game();
    void run();
};
