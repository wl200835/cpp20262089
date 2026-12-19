#include "Game.h"
#include "AI.h"
#include <iostream>
#include <sstream>
#include <limits>

Game::Game() : records("records.txt") {}

static char otherPlayer(char p) { return p == 'X' ? 'O' : 'X'; }

void Game::playGame() {
    Board board;
    char human = 'X';
    int strategy = 1;
    std::cout << "请选择玩家棋子（1=X先手，2=O后手）：";
    int side = 1;
    if (!(std::cin >> side)) { std::cin.clear(); std::cin.ignore(10000, '\n'); side = 1; }
    if (side == 2) human = 'O';
    std::cout << "请选择AI策略（0=随机落子，1=Minimax搜索）：";
    if (!(std::cin >> strategy)) { std::cin.clear(); std::cin.ignore(10000, '\n'); strategy = 1; }
    if (strategy != 0) strategy = 1;
    std::cin.ignore(10000, '\n');

    char current = 'X';
    std::string moveText;
    std::cout << "\n输入棋盘编号 1-9 落子：\n";
    board.display();
    while (board.checkWinner() == ' ') {
        if (current == human) {
            std::cout << "轮到玩家(" << human << ")，请输入位置 1-9：";
            std::string input;
            std::getline(std::cin, input);
            std::stringstream ss(input);
            int cell;
            char extra;
            if (!(ss >> cell) || (ss >> extra) || cell < 1 || cell > 9) {
                std::cout << "输入非法，请输入 1 到 9 的整数。\n";
                continue;
            }
            if (!board.placeMove((cell - 1) / 3, (cell - 1) % 3, human)) {
                std::cout << "该位置已被占用，请重新选择。\n";
                continue;
            }
            moveText += human + std::to_string(cell) + ",";
        } else {
            auto move = AI::chooseMove(board, current, strategy);
            if (move.first < 0) break;
            board.placeMove(move.first, move.second, current);
            int cell = move.first * 3 + move.second + 1;
            moveText += current + std::to_string(cell) + ",";
            std::cout << "AI(" << current << ") 选择位置 " << cell << "。\n";
        }
        board.display();
        current = otherPlayer(current);
    }

    char result = board.checkWinner();
    if (result == 'D') std::cout << "本局和棋！\n";
    else if (result == human) std::cout << "恭喜，玩家获胜！\n";
    else std::cout << "AI获胜，再接再厉！\n";

    GameRecord rec;
    rec.humanPlayer = human;
    rec.result = result;
    rec.strategy = strategy;
    if (!moveText.empty() && moveText.back() == ',') moveText.pop_back();
    rec.moves = moveText;
    std::cout << "为本局添加备注（直接回车跳过）：";
    std::getline(std::cin, rec.note);
    records.add(rec);
    std::cout << "对局已保存。\n";
}

bool Game::exhaustiveNoLoss(Board& board, char current, char aiPlayer) {
    char result = board.checkWinner();
    if (result == otherPlayer(aiPlayer)) return false; // 对手存在获胜路径
    if (result == aiPlayer || result == 'D') return true;

    if (current == aiPlayer) {
        auto move = AI::bestMove(board, aiPlayer);
        if (move.first < 0) return true;
        board.setCell(move.first, move.second, aiPlayer);
        bool safe = exhaustiveNoLoss(board, otherPlayer(current), aiPlayer);
        board.setCell(move.first, move.second, ' ');
        return safe;
    }

    // 对手每一种合法应对都必须检查
    for (int r = 0; r < 3; ++r) for (int c = 0; c < 3; ++c) {
        if (!board.isValidMove(r, c)) continue;
        board.setCell(r, c, current);
        bool safe = exhaustiveNoLoss(board, otherPlayer(current), aiPlayer);
        board.setCell(r, c, ' ');
        if (!safe) return false;
    }
    return true;
}

void Game::runTests() const {
    std::cout << "\n========== 自动测试 ==========\n";
    int passed = 0, total = 0;
    auto check = [&](bool ok, const std::string& name) {
        ++total;
        std::cout << (ok ? "[通过] " : "[失败] ") << name << "\n";
        if (ok) ++passed;
    };

    Board b;
    b.placeMove(0,0,'X'); b.placeMove(0,1,'X');
    auto win = AI::bestMove(b, 'X');
    check(win.first == 0 && win.second == 2, "搜索策略识别一步获胜");

    Board defend;
    defend.placeMove(0,0,'O'); defend.placeMove(0,1,'O');
    auto block = AI::bestMove(defend, 'X');
    check(block.first == 0 && block.second == 2, "搜索策略阻止对手一步获胜");

    Board draw;
    const char layout[3][3] = {{'X','O','X'},{'X','O','O'},{'O','X','X'}};
    for (int r=0;r<3;++r) for (int c=0;c<3;++c) draw.setCell(r,c,layout[r][c]);
    check(draw.checkWinner() == 'D', "满盘和棋判断");
    check(!draw.isValidMove(-1,0) && !draw.isValidMove(0,0), "边界及已占用位置合法性检查");
    check(!draw.placeMove(0,0,'O'), "已占用位置拒绝落子");

    Board restore;
    auto before = restore.at(1,1);
    AI::bestMove(restore, 'X');
    bool unchanged = true;
    for (int r=0;r<3;++r) for (int c=0;c<3;++c)
        if (restore.at(r,c) != ' ') unchanged = false;
    check(before == ' ' && unchanged, "Minimax递归搜索后棋盘状态恢复");

    Board first;
    check(exhaustiveNoLoss(first, 'X', 'X'), "AI作为X先手，枚举对手所有应对后不会失败");
    bool secondPlayerSafe = true;
    for (int r=0;r<3;++r) for (int c=0;c<3;++c) {
        Board second;
        second.setCell(r,c,'X'); // 枚举对手X的全部九种开局
        if (!exhaustiveNoLoss(second, 'O', 'O')) secondPlayerSafe = false;
    }
    check(secondPlayerSafe, "AI作为O后手，枚举对手全部开局及后续合法应对后不会失败");

    std::cout << "测试结果：" << passed << "/" << total << " 项通过。\n";
    std::cout << "说明：最优策略的目标是保证不被强制击败；双方均最优时井字棋可以和棋，不应要求AI每局必胜。\n";
}

void Game::run() {
    while (true) {
        std::cout << "\n========== 井字棋人机对战系统 ==========\n"
                  << "1. 开始新游戏\n2. 查看历史对局\n3. 回放对局\n"
                  << "4. 修改对局备注\n5. 删除对局记录\n6. 战绩统计\n"
                  << "7. AI算法与功能测试\n0. 退出系统\n请选择：";
        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear(); std::cin.ignore(10000, '\n');
            std::cout << "请输入菜单编号。\n"; continue;
        }
        std::cin.ignore(10000, '\n');
        if (choice == 0) { std::cout << "感谢使用！\n"; break; }
        if (choice == 1) playGame();
        else if (choice == 2) records.list();
        else if (choice == 3) {
            records.list(); std::cout << "请输入要回放的记录编号：";
            int n; if (std::cin >> n) { std::cin.ignore(10000, '\n'); records.replay(n); }
            else { std::cin.clear(); std::cin.ignore(10000, '\n'); }
        } else if (choice == 4) {
            records.list(); std::cout << "请输入要修改备注的记录编号：";
            int n; if (std::cin >> n) {
                std::cin.ignore(10000, '\n'); std::string note;
                std::cout << "新备注："; std::getline(std::cin, note); records.editNote(n, note);
            } else { std::cin.clear(); std::cin.ignore(10000, '\n'); }
        } else if (choice == 5) {
            records.list(); std::cout << "请输入要删除的记录编号：";
            int n; if (std::cin >> n) { std::cin.ignore(10000, '\n'); records.remove(n); }
            else { std::cin.clear(); std::cin.ignore(10000, '\n'); }
        } else if (choice == 6) records.statistics();
        else if (choice == 7) runTests();
        else std::cout << "无效菜单选项。\n";
    }
}
