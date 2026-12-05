#pragma once
#include <string>
#include <vector>

struct ScoreEntry {
    std::string name;
    int wins = 0, draws = 0, losses = 0;
    int games() const { return wins + draws + losses; }
    int points() const { return wins * 2 + draws; } // 2 for a win, 1 for a draw
};

// Persistent win/draw/loss table, stored as tab-separated text.
class Scoreboard {
    std::vector<ScoreEntry> entries_;
    ScoreEntry& find(const std::string& name);
public:
    static std::string cleanName(std::string name);
    bool load(const std::string& path);
    bool save(const std::string& path) const;
    void record(const std::string& white, const std::string& black, const std::string& result);
    void unrecord(const std::string& white, const std::string& black, const std::string& result);
    void clear() { entries_.clear(); }
    bool empty() const { return entries_.empty(); }
    std::vector<ScoreEntry> ranked() const;
};
