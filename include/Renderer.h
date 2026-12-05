#pragma once
#include "Game.h"
#include "Scoreboard.h"
#include <string>
#include <vector>

// Everything the board screen needs besides the Game itself.
struct ViewState {
    bool flipped = false;
    bool large = false;          // 7x3 squares instead of 5x1
    int selected = -1;
    std::vector<int> hints;
    bool replay = false;         // replay / study mode
    size_t replayPos = 0, replayTotal = 0;
    std::string replayResult = "*";
    std::string replayTitle;
};

struct MenuInfo {
    bool hasAutosave = false;
    std::string autosaveSummary;
    std::vector<ScoreEntry> top;
};

class Renderer {
public:
    virtual ~Renderer() = default;
    // A message starting with '!' is shown as an error.
    virtual void renderGame(const Game& game, const ViewState& view, const std::string& message) = 0;
    virtual void renderMenu(const MenuInfo& info, const std::string& message) = 0;
    virtual void renderHelp(bool replay) = 0;
    virtual void renderScoreboard(const std::vector<ScoreEntry>& ranked) = 0;
    virtual void renderList(const std::string& title, const std::vector<std::string>& lines, const std::string& footer) = 0;
};

class ConsoleRenderer : public Renderer {
public:
    void renderGame(const Game& game, const ViewState& view, const std::string& message) override;
    void renderMenu(const MenuInfo& info, const std::string& message) override;
    void renderHelp(bool replay) override;
    void renderScoreboard(const std::vector<ScoreEntry>& ranked) override;
    void renderList(const std::string& title, const std::vector<std::string>& lines, const std::string& footer) override;
};
