#include "Record.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>
#include <iomanip>

static std::string nowText() {
    std::time_t t = std::time(nullptr);
    std::tm tmValue{};
#ifdef _WIN32
    localtime_s(&tmValue, &t);
#else
    tmValue = *std::localtime(&t);
#endif
    std::ostringstream out;
    out << std::put_time(&tmValue, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

RecordManager::RecordManager(const std::string& path) : fileName(path) { load(); }

void RecordManager::load() {
    records.clear();
    std::ifstream in(fileName);
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        GameRecord rec;
        std::string hp, res, strat;
        if (!std::getline(ss, rec.dateTime, '|')) continue;
        if (!std::getline(ss, hp, '|') || !std::getline(ss, res, '|') ||
            !std::getline(ss, strat, '|') || !std::getline(ss, rec.moves, '|') ||
            !std::getline(ss, rec.note)) continue;
        if (hp.size() != 1 || res.size() != 1) continue;
        rec.humanPlayer = hp[0];
        rec.result = res[0];
        rec.strategy = std::stoi(strat);
        records.push_back(rec);
    }
}

void RecordManager::save() const {
    std::ofstream out(fileName, std::ios::trunc);
    for (const auto& r : records)
        out << r.dateTime << '|' << r.humanPlayer << '|' << r.result << '|'
            << r.strategy << '|' << r.moves << '|' << r.note << '\n';
}

void RecordManager::add(const GameRecord& record) {
    GameRecord copy = record;
    if (copy.dateTime.empty()) copy.dateTime = nowText();
    records.push_back(copy);
    save();
}

void RecordManager::list() const {
    if (records.empty()) { std::cout << "暂无历史对局。\n"; return; }
    for (size_t i = 0; i < records.size(); ++i) {
        const auto& r = records[i];
        std::cout << i + 1 << ". " << r.dateTime << " | 玩家执" << r.humanPlayer
                  << " | 结果：" << (r.result == 'D' ? "和棋" : (r.result == r.humanPlayer ? "玩家胜" : "AI胜"))
                  << " | 策略：" << (r.strategy == 0 ? "随机" : "搜索")
                  << " | 备注：" << r.note << "\n";
    }
}

void RecordManager::replay(int index) const {
    if (index < 1 || index > static_cast<int>(records.size())) {
        std::cout << "记录编号无效。\n"; return;
    }
    const auto& rec = records[index - 1];
    Board board;
    std::cout << "\n回放对局：" << rec.dateTime << "\n";
    board.display();
    std::stringstream ss(rec.moves);
    std::string token;
    while (std::getline(ss, token, ',')) {
        if (token.size() < 2) continue;
        char player = token[0];
        int cell = token[1] - '1';
        if (cell >= 0 && cell < 9) board.placeMove(cell / 3, cell % 3, player);
        std::cout << player << " 落子后：";
        board.display();
    }
    std::cout << "回放结束。\n";
}

void RecordManager::editNote(int index, const std::string& note) {
    if (index < 1 || index > static_cast<int>(records.size())) {
        std::cout << "记录编号无效。\n"; return;
    }
    records[index - 1].note = note;
    save();
    std::cout << "备注已更新。\n";
}

void RecordManager::remove(int index) {
    if (index < 1 || index > static_cast<int>(records.size())) {
        std::cout << "记录编号无效。\n"; return;
    }
    records.erase(records.begin() + index - 1);
    save();
    std::cout << "记录已删除。\n";
}

void RecordManager::statistics() const {
    int humanWins = 0, aiWins = 0, draws = 0;
    for (const auto& r : records) {
        if (r.result == 'D') ++draws;
        else if (r.result == r.humanPlayer) ++humanWins;
        else ++aiWins;
    }
    std::cout << "\n对局总数：" << records.size()
              << "\n玩家胜：" << humanWins << "\nAI胜：" << aiWins
              << "\n和棋：" << draws << "\n";
}
int RecordManager::count() const { return static_cast<int>(records.size()); }
