#include "Scoreboard.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

std::string Scoreboard::cleanName(std::string name) {
    for (char& c : name) if (c == '\t' || c == '\r' || c == '\n') c = ' ';
    size_t a = name.find_first_not_of(' ');
    if (a == std::string::npos) return "";
    size_t b = name.find_last_not_of(' ');
    name = name.substr(a, b - a + 1);
    if (name.size() > 16) name.resize(16);
    return name;
}
ScoreEntry& Scoreboard::find(const std::string& name) {
    for (ScoreEntry& e : entries_) if (e.name == name) return e;
    entries_.push_back(ScoreEntry{name, 0, 0, 0});
    return entries_.back();
}
void Scoreboard::record(const std::string& white, const std::string& black, const std::string& result) {
    if (result != "1-0" && result != "0-1" && result != "1/2-1/2") return;
    find(white); find(black); // create both first so references stay valid
    ScoreEntry& w = find(white);
    if (result == "1-0") w.wins++; else if (result == "0-1") w.losses++; else w.draws++;
    ScoreEntry& b = find(black);
    if (result == "1-0") b.losses++; else if (result == "0-1") b.wins++; else b.draws++;
}
void Scoreboard::unrecord(const std::string& white, const std::string& black, const std::string& result) {
    if (result != "1-0" && result != "0-1" && result != "1/2-1/2") return;
    ScoreEntry& w = find(white);
    if (result == "1-0") w.wins = std::max(0, w.wins - 1); else if (result == "0-1") w.losses = std::max(0, w.losses - 1); else w.draws = std::max(0, w.draws - 1);
    ScoreEntry& b = find(black);
    if (result == "1-0") b.losses = std::max(0, b.losses - 1); else if (result == "0-1") b.wins = std::max(0, b.wins - 1); else b.draws = std::max(0, b.draws - 1);
    entries_.erase(std::remove_if(entries_.begin(), entries_.end(), [](const ScoreEntry& e) { return e.games() == 0; }), entries_.end());
}
bool Scoreboard::load(const std::string& path) {
    entries_.clear();
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::istringstream row(line); ScoreEntry e; std::string w, d, l;
        if (std::getline(row, e.name, '\t') && std::getline(row, w, '\t') && std::getline(row, d, '\t') && std::getline(row, l)) {
            try { e.wins = std::stoi(w); e.draws = std::stoi(d); e.losses = std::stoi(l); } catch (...) { continue; }
            if (!e.name.empty() && e.wins >= 0 && e.draws >= 0 && e.losses >= 0) entries_.push_back(e);
        }
    }
    return true;
}
bool Scoreboard::save(const std::string& path) const {
    std::filesystem::path file(path); std::error_code ec;
    if (file.has_parent_path()) std::filesystem::create_directories(file.parent_path(), ec);
    std::ofstream out(path);
    if (!out) return false;
    for (const ScoreEntry& e : entries_) out << e.name << '\t' << e.wins << '\t' << e.draws << '\t' << e.losses << '\n';
    return static_cast<bool>(out);
}
std::vector<ScoreEntry> Scoreboard::ranked() const {
    std::vector<ScoreEntry> out = entries_;
    std::stable_sort(out.begin(), out.end(), [](const ScoreEntry& a, const ScoreEntry& b) {
        if (a.points() != b.points()) return a.points() > b.points();
        return a.wins > b.wins;
    });
    return out;
}
