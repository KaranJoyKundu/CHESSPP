#include "SaveManager.h"
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

std::string SaveManager::safeName(const std::string& raw) {
    std::string out;
    for (char c : raw) {
        unsigned char u = static_cast<unsigned char>(c);
        if (std::isalnum(u) || c == '-' || c == '_') out += c;
        else if (c == ' ') out += '_';
    }
    if (out.size() > 32) out.resize(32);
    return out;
}
bool SaveManager::saveGame(const Game& game, const std::string& path, std::string& message) {
    fs::path file(path);
    std::error_code ec;
    if (file.has_parent_path()) fs::create_directories(file.parent_path(), ec);
    std::ofstream out(path);
    if (!out) { message = "Could not open save file for writing: " + path; return false; }
    out << "CHESSPP_SAVE_1\nSTARTFEN " << game.startFen() << "\nRESULT " << game.result()
        << "\nWHITE " << game.whiteName() << "\nBLACK " << game.blackName()
        << "\nRECORDED " << game.recordedResult() << "\nMOVES ";
    for (size_t i = 0; i < game.moves().size(); ++i) { if (i) out << ' '; out << moveUci(game.moves()[i].move); }
    out << '\n';
    if (!out) { message = "A write error occurred while saving."; return false; }
    message = "Saved game to " + path; return true;
}
bool SaveManager::loadGame(Game& game, const std::string& path, std::string& message) {
    std::ifstream in(path);
    if (!in) { message = "Save file not found: " + path; return false; }
    std::string line, startFen, result = "*", moveLine, white, black, recorded;
    std::getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line != "CHESSPP_SAVE_1") { message = "Unsupported or corrupted save-file header."; return false; }
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.rfind("STARTFEN ", 0) == 0) startFen = line.substr(9);
        else if (line.rfind("RESULT ", 0) == 0) result = line.substr(7);
        else if (line.rfind("WHITE ", 0) == 0) white = line.substr(6);
        else if (line.rfind("BLACK ", 0) == 0) black = line.substr(6);
        else if (line.rfind("RECORDED", 0) == 0) recorded = line.size() > 9 ? line.substr(9) : "";
        else if (line.rfind("MOVES", 0) == 0) moveLine = line.size() > 6 ? line.substr(6) : "";
    }
    if (startFen.empty()) { message = "Save file has no starting FEN."; return false; }
    Game candidate; std::string error;
    if (!candidate.setFen(startFen, error)) { message = "Invalid saved starting position: " + error; return false; }
    std::istringstream moves(moveLine); std::string uci;
    while (moves >> uci) if (!candidate.playUci(uci, error)) { message = "Could not replay saved move " + uci + ": " + error; return false; }
    candidate.setNames(white, black);
    candidate.restoreResult(result);
    candidate.setRecordedResult(recorded);
    game = candidate; message = "Loaded game from " + path; return true;
}
bool SaveManager::exportPgn(const Game& game, const std::string& path, std::string& message) {
    fs::path file(path); std::error_code ec;
    if (file.has_parent_path()) fs::create_directories(file.parent_path(), ec);
    std::ofstream out(path);
    if (!out) { message = "Could not open PGN file for writing: " + path; return false; }
    out << game.pgn(); if (!out) { message = "A write error occurred while exporting PGN."; return false; }
    message = "Exported PGN to " + path; return true;
}
bool SaveManager::inspect(const std::string& path, SaveInfo& info) {
    Game g; std::string msg;
    if (!loadGame(g, path, msg)) return false;
    info.path = path; info.name = fs::path(path).stem().string();
    info.white = g.whiteName(); info.black = g.blackName(); info.result = g.result(); info.moves = g.moves().size();
    return true;
}
std::vector<std::string> SaveManager::listFiles(const std::string& folder, const std::string& extension) {
    std::vector<std::pair<fs::file_time_type, std::string>> found; std::error_code ec;
    if (!fs::exists(folder, ec)) return {};
    for (fs::directory_iterator it(folder, ec), end; !ec && it != end; it.increment(ec)) {
        if (!it->is_regular_file(ec)) continue;
        std::string ext = it->path().extension().string();
        for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (ext != extension) continue;
        found.push_back({it->last_write_time(ec), it->path().generic_string()});
    }
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<std::string> out; for (auto& f : found) out.push_back(f.second);
    return out;
}
