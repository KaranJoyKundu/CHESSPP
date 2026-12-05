#pragma once
#include "Game.h"
#include "Renderer.h"
#include "Scoreboard.h"
#include <memory>
#include <string>

// Owns the menu loop, the play session and the command dispatcher.
class App {
    std::unique_ptr<Renderer> renderer_;
    Game game_;
    Scoreboard scoreboard_;
    ViewState view_;
    std::string message_;
    bool quit_ = false;
    bool leaveSession_ = false;

    void mainMenu();
    void newGame();
    void continueLast();
    void loadSaved();
    void loadFen();
    void loadPgn();
    void playExisting();
    void showScoreboard();
    void clearScoreboard();
    void showOOPConceptLab();

    void session();
    void handleLine(const std::string& line);
    void handleCommand(const std::string& command, const std::string& arg);
    void handleMove(const std::string& text);
    void selectOrMoveTo(const std::string& square);
    void showHint(const std::string& square);
    void afterChange();
    void syncScoreboard();
    void autosave();
    bool startFreshFromFen(const std::string& fen);
    void replayGoto(size_t target);
    void startSession(bool replay, const std::string& title, const std::string& welcome);
    std::string pickFromList(const std::string& title, const std::vector<std::string>& labels,
                             const std::vector<std::string>& paths, const std::string& footer);
public:
    App();
    int run();
};
