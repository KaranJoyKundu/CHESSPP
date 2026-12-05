#pragma once
#include "Game.h"
#include <string>
#include <vector>

struct SaveInfo {
    std::string name;   // file stem, e.g. "autosave"
    std::string path;
    std::string white, black, result = "*";
    size_t moves = 0;
};

class SaveManager {
public:
    static bool saveGame(const Game& game, const std::string& path, std::string& message);
    static bool loadGame(Game& game, const std::string& path, std::string& message);
    static bool exportPgn(const Game& game, const std::string& path, std::string& message);
    static bool inspect(const std::string& path, SaveInfo& info);
    // Lists files with the given extension (".sav", ".pgn") in a folder, newest first.
    static std::vector<std::string> listFiles(const std::string& folder, const std::string& extension);
    static std::string safeName(const std::string& raw); // keeps letters, digits, '-' and '_'
};
