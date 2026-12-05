#pragma once
#include "Game.h"
#include <map>
#include <string>

// Reads PGN text: headers, optional [FEN] set-up, SAN moves; skips comments, variations and NAGs.
class PgnImporter {
public:
    struct Info {
        std::map<std::string, std::string> headers;
        std::string result = "*";
        int gamesInFile = 1;
    };
    static bool parse(const std::string& text, Game& game, Info& info, std::string& error);
    static bool loadFile(const std::string& path, Game& game, Info& info, std::string& error);
};
