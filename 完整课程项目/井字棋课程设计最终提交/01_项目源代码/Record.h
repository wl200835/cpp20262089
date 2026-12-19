#pragma once
#include "Board.h"
#include <string>
#include <vector>

struct GameRecord {
    std::string dateTime;
    char humanPlayer = 'X';
    char result = 'D'; // X/O/D
    int strategy = 1;
    std::string moves; // 例如 X1,O5,X2
    std::string note;
};

class RecordManager {
private:
    std::string fileName;
    std::vector<GameRecord> records;
    void load();
    void save() const;
public:
    explicit RecordManager(const std::string& path = "records.txt");
    void add(const GameRecord& record);
    void list() const;
    void replay(int index) const;
    void editNote(int index, const std::string& note);
    void remove(int index);
    void statistics() const;
    int count() const;
};
