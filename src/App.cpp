#include "App.h"
#include "PgnImporter.h"
#include "OOPConceptLab.h"
#include "SaveManager.h"
#include "Terminal.h"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
const std::string AUTOSAVE_PATH = "saves/autosave.sav";
const std::string SCORE_PATH = "saves/scoreboard.txt";

bool looksLikeSquare(const std::string& s) { return parseSquare(s) >= 0; }
std::string removeSpaces(const std::string& s) { std::string o; for (char c : s) if (c != ' ' && c != '\t' && c != '=') o += c; return o; }
bool isUciText(const std::string& s) {
    return (s.size() == 4 || s.size() == 5) && looksLikeSquare(s.substr(0, 2)) && looksLikeSquare(s.substr(2, 2));
}
const char* KNOWN_COMMANDS[] = {"help","move","hint","undo","redo","fen","setfen","pgn","save","load","flip","size","perft",
                                "draw","resign","new","menu","quit","exit","clear","next","prev","goto","start","end","play"};
}  // namespace

App::App() : renderer_(new ConsoleRenderer()) {}

int App::run() {
    Terminal::init();
    std::error_code ec;
    std::filesystem::create_directories("saves", ec);
    std::filesystem::create_directories("games", ec);
    scoreboard_.load(SCORE_PATH);
    mainMenu();
    Terminal::clear();
    std::cout << "\033[0m  Thanks for playing CHESS++!\n";
    return 0;
}

// ------------------------------------------------------------------ menu
void App::mainMenu() {
    std::string note;
    while (!quit_) {
        MenuInfo info;
        SaveInfo save;
        if (SaveManager::inspect(AUTOSAVE_PATH, save)) {
            info.hasAutosave = true;
            info.autosaveSummary = save.white + " vs " + save.black + ", " + std::to_string(save.moves) + " moves" + (save.result != "*" ? " (" + save.result + ")" : "");
        }
        info.top = scoreboard_.ranked();
        renderer_->renderMenu(info, note);
        note.clear();
        std::string choice;
        if (!Terminal::readLine("  Select 1-10: ", choice)) break;
        choice = Terminal::lower(choice);
        if (choice == "1") newGame();
        else if (choice == "2") continueLast();
        else if (choice == "3") loadSaved();
        else if (choice == "4") loadFen();
        else if (choice == "5") loadPgn();
        else if (choice == "6") playExisting();
        else if (choice == "7") showScoreboard();
        else if (choice == "8") clearScoreboard();
        else if (choice == "9") showOOPConceptLab();
        else if (choice == "10" || choice == "q" || choice == "quit") quit_ = true;
        else note = "! Please choose a number from 1 to 10.";
        if (!message_.empty() && !quit_) { note = message_; message_.clear(); }
    }
}

void App::showOOPConceptLab() {
    OOPConceptLab::run();
}

void App::newGame() {
    Terminal::clear();
    std::cout << "\n  NEW GAME  (press Enter to keep the default name)\n\n";
    std::string white, black;
    if (!Terminal::readLine("  White player [Player 1]: ", white)) { quit_ = true; return; }
    if (!Terminal::readLine("  Black player [Player 2]: ", black)) { quit_ = true; return; }
    white = Scoreboard::cleanName(white); black = Scoreboard::cleanName(black);
    game_.newGame();
    game_.setNames(white.empty() ? "Player 1" : white, black.empty() ? "Player 2" : black);
    startSession(false, "", "New game started. White moves first.");
}

void App::continueLast() {
    std::string m;
    if (!SaveManager::loadGame(game_, AUTOSAVE_PATH, m)) { message_ = "! " + m; return; }
    startSession(false, "", "Resumed your last game.");
}

std::string App::pickFromList(const std::string& title, const std::vector<std::string>& labels,
                              const std::vector<std::string>& paths, const std::string& footer) {
    std::vector<std::string> lines;
    for (size_t i = 0; i < labels.size(); ++i) lines.push_back("[" + std::to_string(i + 1) + "] " + labels[i]);
    renderer_->renderList(title, lines, footer);
    std::string in;
    if (!Terminal::readLine("  Number (Enter to cancel): ", in)) { quit_ = true; return ""; }
    if (in.empty()) return "";
    try {
        size_t used = 0; int n = std::stoi(in, &used);
        if (used == in.size() && n >= 1 && n <= static_cast<int>(paths.size())) return paths[static_cast<size_t>(n - 1)];
    } catch (...) {}
    message_ = "! That is not one of the listed numbers.";
    return "";
}

void App::loadSaved() {
    std::vector<std::string> labels, paths;
    for (const std::string& p : SaveManager::listFiles("saves", ".sav")) {
        SaveInfo info;
        if (!SaveManager::inspect(p, info)) continue;
        labels.push_back(info.name + "   " + info.white + " vs " + info.black + ", " + std::to_string(info.moves) + " moves" + (info.result != "*" ? ", " + info.result : ""));
        paths.push_back(p);
    }
    if (paths.empty()) { message_ = "! No saved games yet. Use /save inside a game."; return; }
    std::string path = pickFromList("SAVED GAMES (newest first)", labels, paths, "Saves are stored in the saves/ folder.");
    if (path.empty()) return;
    std::string m;
    if (!SaveManager::loadGame(game_, path, m)) { message_ = "! " + m; return; }
    startSession(false, "", m);
}

void App::loadFen() {
    Terminal::clear();
    std::cout << "\n  LOAD FEN POSITION\n  Paste a FEN, or press Enter to cancel.\n  Example: r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1\n\n";
    std::string fen;
    if (!Terminal::readLine("  FEN: ", fen)) { quit_ = true; return; }
    if (fen.empty()) return;
    if (!startFreshFromFen(fen)) return;
    startSession(false, "", "FEN loaded. Names reset to Player 1 / Player 2.");
}

bool App::startFreshFromFen(const std::string& fen) {
    std::string error;
    Game candidate;
    if (!candidate.setFen(fen, error)) { message_ = "! FEN error: " + error; return false; }
    game_ = candidate;
    return true;
}

void App::loadPgn() {
    std::vector<std::string> paths = SaveManager::listFiles("games", ".pgn");
    for (const std::string& p : SaveManager::listFiles("saves", ".pgn")) paths.push_back(p);
    std::vector<std::string> labels = paths;
    Terminal::clear();
    std::vector<std::string> lines;
    for (size_t i = 0; i < paths.size(); ++i) lines.push_back("[" + std::to_string(i + 1) + "] " + paths[i]);
    if (lines.empty()) lines.push_back("No .pgn files found in games/ or saves/.");
    renderer_->renderList("LOAD PGN", lines, "Type a number from the list, or type a file path. Press Enter to cancel.");
    std::string in;
    if (!Terminal::readLine("  PGN: ", in)) { quit_ = true; return; }
    if (in.empty()) return;
    std::string path = in;
    try { size_t used = 0; int n = std::stoi(in, &used); if (used == in.size() && n >= 1 && n <= static_cast<int>(paths.size())) path = paths[static_cast<size_t>(n - 1)]; } catch (...) {}
    if (path.size() >= 2 && path.front() == '"' && path.back() == '"') path = path.substr(1, path.size() - 2);
    PgnImporter::Info info; std::string error; Game candidate;
    if (!PgnImporter::loadFile(path, candidate, info, error)) { message_ = "! " + error; return; }
    std::string choice;
    std::cout << "\n  Loaded " << candidate.moves().size() << " moves: " << candidate.whiteName() << " vs " << candidate.blackName();
    if (info.gamesInFile > 1) std::cout << "  (file has " << info.gamesInFile << " games, loaded the first)";
    std::cout << "\n  [1] Replay it move by move\n  [2] Jump to the end and play on\n";
    if (!Terminal::readLine("  Choose 1 or 2: ", choice)) { quit_ = true; return; }
    game_ = candidate;
    game_.setRecordedResult(game_.result()); // imported games never touch the scoreboard
    if (choice == "1") { view_.replayResult = info.result; startSession(true, path, "PGN loaded. Use /next and /prev."); }
    else startSession(false, "", "PGN loaded at the final position.");
}

void App::playExisting() {
    std::vector<std::string> paths = SaveManager::listFiles("data/games", ".pgn");
    std::sort(paths.begin(), paths.end());
    std::vector<std::string> labels;
    for (const std::string& p : paths) {
        PgnImporter::Info info; Game g; std::string err;
        if (PgnImporter::loadFile(p, g, info, err)) {
            auto ev = info.headers.find("Event");
            labels.push_back(std::string(ev != info.headers.end() ? ev->second : std::filesystem::path(p).stem().string()) + ": " + g.whiteName() + " vs " + g.blackName() + " (" + std::to_string(g.moves().size()) + " moves)");
        } else labels.push_back(p + "  (cannot be read)");
    }
    if (paths.empty()) { message_ = "! No games found in data/games/. Add .pgn files there."; return; }
    std::string path = pickFromList("PLAY AN EXISTING GAME", labels, paths, "You will watch it move by move, then can type /play to take over from any position.");
    if (path.empty()) return;
    PgnImporter::Info info; std::string error; Game candidate;
    if (!PgnImporter::loadFile(path, candidate, info, error)) { message_ = "! " + error; return; }
    game_ = candidate;
    game_.setRecordedResult(game_.result());
    view_.replayResult = info.result;
    startSession(true, path, "Use /next and /prev to step through. /play lets you take over.");
}

void App::showScoreboard() {
    renderer_->renderScoreboard(scoreboard_.ranked());
    Terminal::pause();
}

void App::clearScoreboard() {
    if (scoreboard_.empty()) { message_ = "The scoreboard is already empty."; return; }
    Terminal::clear();
    if (!Terminal::confirm("Erase ALL scoreboard results? This cannot be undone")) { message_ = "Scoreboard kept."; return; }
    scoreboard_.clear();
    scoreboard_.save(SCORE_PATH);
    message_ = "Scoreboard cleared.";
}

// ------------------------------------------------------------------ session
void App::startSession(bool replay, const std::string& title, const std::string& welcome) {
    bool large = view_.large;                 // remember the size preference
    std::string replayResult = view_.replayResult;
    view_ = ViewState{};
    view_.large = large;
    view_.replay = replay;
    view_.replayTitle = title;
    view_.replayResult = replay ? replayResult : "*";
    message_ = welcome;
    leaveSession_ = false;
    if (replay) {
        size_t total = game_.moves().size();
        while (game_.undo()) {}               // rewind; undone moves wait on the redo stack
        view_.replayTotal = total;
    }
    session();
}

void App::session() {
    while (!quit_ && !leaveSession_) {
        view_.replayPos = game_.moves().size();
        renderer_->renderGame(game_, view_, message_);
        std::string line;
        if (!Terminal::readLine("  chess++> ", line)) { autosave(); quit_ = true; return; }
        message_.clear();
        if (line.empty()) continue;
        handleLine(line);
    }
}

void App::autosave() {
    if (view_.replay || game_.moves().empty()) return; // never overwrite a real save with an empty game
    std::string m;
    if (!SaveManager::saveGame(game_, AUTOSAVE_PATH, m)) message_ = "! " + m;
}

void App::syncScoreboard() {
    if (view_.replay) return;
    std::string now = game_.result();
    const std::string& rec = game_.recordedResult();
    if (now != "*" && rec.empty()) {
        scoreboard_.record(game_.whiteName(), game_.blackName(), now);
        game_.setRecordedResult(now);
        scoreboard_.save(SCORE_PATH);
        message_ += (message_.empty() ? "" : "  ") + std::string("Result added to the scoreboard.");
    } else if (now == "*" && !rec.empty() && rec != "*") {
        scoreboard_.unrecord(game_.whiteName(), game_.blackName(), rec);
        game_.setRecordedResult("");
        scoreboard_.save(SCORE_PATH);
    }
}

void App::afterChange() { syncScoreboard(); autosave(); }

void App::handleLine(const std::string& line) {
    if (line[0] != '/') {
        std::string first = Terminal::lower(line.substr(0, line.find(' ')));
        for (const char* known : KNOWN_COMMANDS)
            if (first == known) { message_ = "! Commands start with a slash. Did you mean /" + first + " ?"; return; }
        if (view_.replay) { message_ = "! Replay mode: use /next and /prev, or /play to take over."; return; }
        handleMove(line);
        return;
    }
    std::istringstream parser(line.substr(1)); std::string cmd, arg;
    parser >> cmd; std::getline(parser, arg);
    handleCommand(Terminal::lower(cmd), Terminal::trim(arg));
}

void App::replayGoto(size_t target) {
    size_t total = view_.replayTotal;
    if (target > total) target = total;
    while (game_.moves().size() > target && game_.undo()) {}
    while (game_.moves().size() < target && game_.redo()) {}
    view_.selected = -1; view_.hints.clear();
}

void App::handleCommand(const std::string& command, const std::string& arg) {
    if (command != "hint" && command != "move") { view_.selected = -1; view_.hints.clear(); }
    if (command == "quit" || command == "exit" || command == "q") { autosave(); quit_ = true; return; }
    if (command == "menu") { autosave(); leaveSession_ = true; return; }
    if (command == "help" || command == "?") { renderer_->renderHelp(view_.replay); Terminal::pause("  Press Enter to go back to the board..."); return; }
    if (command == "clear") { message_ = "Screen cleaned."; return; }
    if (command == "flip") { view_.flipped = !view_.flipped; message_ = view_.flipped ? "Showing Black's side." : "Showing White's side."; return; }
    if (command == "size") { view_.large = !view_.large; message_ = view_.large ? "Large squares (needs a tall window)." : "Compact squares."; return; }
    if (command == "fen") {
        message_ = game_.board().fen();
        std::string m; std::ofstream out("saves/last.fen");
        if (out) out << game_.board().fen() << "\n";
        return;
    }
    if (command == "pgn") {
        std::string name = SaveManager::safeName(arg);
        if (name.empty()) name = SaveManager::safeName(game_.whiteName()) + "_vs_" + SaveManager::safeName(game_.blackName());
        if (name == "_vs_") name = "last_game";
        std::string m; SaveManager::exportPgn(game_, "games/" + name + ".pgn", m);
        message_ = m; return;
    }
    if (command == "perft") {
        int depth = 0; try { depth = std::stoi(arg); } catch (...) { depth = 0; }
        if (depth < 1 || depth > 5) { message_ = "! Usage: /perft 1 to 5"; return; }
        auto start = std::chrono::steady_clock::now();
        unsigned long long nodes = game_.board().perft(depth);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
        message_ = "perft(" + std::to_string(depth) + ") = " + std::to_string(nodes) + " nodes in " + std::to_string(ms) + " ms";
        return;
    }
    if (command == "save") {
        std::string name = SaveManager::safeName(arg); if (name.empty()) name = "quicksave";
        std::string path = "saves/" + name + ".sav";
        if (std::filesystem::exists(path) && !Terminal::confirm("'" + name + "' already exists. Overwrite")) { message_ = "Save cancelled."; return; }
        std::string m; SaveManager::saveGame(game_, path, m); message_ = m; return;
    }
    if (command == "load") {
        std::string name = SaveManager::safeName(arg);
        if (name.empty()) {
            std::vector<std::string> labels, paths;
            for (const std::string& p : SaveManager::listFiles("saves", ".sav")) {
                SaveInfo info; if (!SaveManager::inspect(p, info)) continue;
                labels.push_back(info.name + "   " + info.white + " vs " + info.black + ", " + std::to_string(info.moves) + " moves");
                paths.push_back(p);
            }
            if (paths.empty()) { message_ = "! No saved games found."; return; }
            std::string path = pickFromList("SAVED GAMES", labels, paths, "");
            if (path.empty()) return;
            name = std::filesystem::path(path).stem().string();
        }
        std::string m; Game candidate;
        if (!SaveManager::loadGame(candidate, "saves/" + name + ".sav", m)) { message_ = "! " + m; return; }
        autosave(); game_ = candidate; view_.replay = false; view_.selected = -1; view_.hints.clear();
        message_ = m; return;
    }
    if (command == "setfen") {
        if (arg.empty()) { message_ = "! Usage: /setfen <FEN>"; return; }
        if (!game_.moves().empty() && !game_.isOver() && !Terminal::confirm("Replace the current game")) { message_ = "Cancelled."; return; }
        std::string error; Game candidate;
        if (!candidate.setFen(arg, error)) { message_ = "! FEN error: " + error; return; }
        candidate.setNames(game_.whiteName(), game_.blackName());
        game_ = candidate; view_.replay = false; message_ = "FEN loaded. History reset."; autosave(); return;
    }
    if (command == "new") {
        if (!game_.moves().empty() && !game_.isOver() && !Terminal::confirm("The current game is unfinished. Start a new one")) { message_ = "Cancelled."; return; }
        std::string w = game_.whiteName(), b = game_.blackName();
        game_.newGame(); game_.setNames(w, b); view_.replay = false; view_.selected = -1; view_.hints.clear();
        message_ = "New game started with the same players."; return;
    }

    if (view_.replay) {
        if (command == "next") { replayGoto(game_.moves().size() + 1); if (game_.moves().size() == view_.replayTotal) message_ = "End of game. Result: " + view_.replayResult; return; }
        if (command == "prev") { if (game_.moves().empty()) message_ = "! Already at the start."; else replayGoto(game_.moves().size() - 1); return; }
        if (command == "start") { replayGoto(0); return; }
        if (command == "end") { replayGoto(view_.replayTotal); message_ = "End of game. Result: " + view_.replayResult; return; }
        if (command == "goto") {
            try { size_t used = 0; int n = std::stoi(arg, &used); if (used != arg.size() || n < 0) throw 1; replayGoto(static_cast<size_t>(n)); }
            catch (...) { message_ = "! Usage: /goto <position number>, for example /goto 12"; }
            return;
        }
        if (command == "play") {
            Game cut = game_;
            // drop the remaining redo stack by replaying the current line as a fresh game
            std::string error; Game fresh; fresh.setFen(cut.startFen(), error);
            for (const PlayedMove& pm : cut.moves()) fresh.playUci(moveUci(pm.move), error);
            fresh.setNames(cut.whiteName(), cut.blackName());
            game_ = fresh; view_.replay = false; view_.replayResult = "*";
            message_ = "You are now playing from this position. Moves are saved from here.";
            autosave(); return;
        }
        message_ = "! In replay mode use /next /prev /goto /start /end /play. Type /help.";
        return;
    }

    if (command == "move") { handleMove(arg); return; }
    if (command == "hint") { showHint(arg); return; }
    if (command == "undo") {
        message_ = game_.undo() ? "Last move undone." : "! Nothing to undo.";
        view_.selected = -1; view_.hints.clear(); afterChange(); return;
    }
    if (command == "redo") { message_ = game_.redo() ? "Move restored." : "! Nothing to redo."; afterChange(); return; }
    if (command == "draw") {
        if (game_.isOver()) { message_ = "! The game is already finished."; return; }
        if (Terminal::lower(arg) == "agree") {
            if (!Terminal::confirm("Do BOTH players agree to a draw")) { message_ = "Draw not agreed."; return; }
            game_.agreeDraw(); message_ = "Draw agreed."; afterChange(); return;
        }
        std::string reason;
        if (game_.canClaimDraw(reason)) { game_.agreeDraw(); message_ = "Draw claimed: " + reason + "."; afterChange(); }
        else message_ = "! No threefold or 50-move claim is available. Use /draw agree for an agreed draw.";
        return;
    }
    if (command == "resign") {
        if (game_.isOver()) { message_ = "! The game is already finished."; return; }
        std::string who = Terminal::lower(arg);
        Color side = game_.board().turn();
        if (who == "white") side = Color::White; else if (who == "black") side = Color::Black;
        else if (!who.empty()) { message_ = "! Usage: /resign [white|black]"; return; }
        if (!Terminal::confirm(std::string(side == Color::White ? "White" : "Black") + " resigns. Are you sure")) { message_ = "Cancelled."; return; }
        game_.resign(side);
        message_ = std::string(side == Color::White ? game_.whiteName() : game_.blackName()) + " resigned."; afterChange(); return;
    }
    message_ = "! Unknown command '/" + command + "'. Type /help.";
}

// ------------------------------------------------------------------ moves
void App::showHint(const std::string& arg) {
    std::string sq = Terminal::lower(arg);
    int square = parseSquare(sq);
    if (square < 0) { message_ = "! Usage: /hint e2"; return; }
    const Board& b = game_.board();
    if (game_.isOver()) { message_ = "! The game is finished."; return; }
    if (b.at(square).empty() || b.at(square).color() != b.turn()) { message_ = "! Pick a square holding one of the side-to-move's pieces."; return; }
    view_.selected = square; view_.hints.clear();
    for (const Move& m : b.legalMovesFrom(square)) if (std::find(view_.hints.begin(), view_.hints.end(), m.to) == view_.hints.end()) view_.hints.push_back(m.to);
    if (view_.hints.empty()) { message_ = "! That piece has no legal moves."; view_.selected = -1; return; }
    message_ = "Selected " + sq + ". Type /move <target> to move it. Targets:";
    for (int d : view_.hints) message_ += " " + squareName(d);
}

void App::selectOrMoveTo(const std::string& square) {
    int target = parseSquare(square);
    if (view_.selected >= 0) {
        std::string uci = squareName(view_.selected) + squareName(target);
        std::string error;
        // promotion defaults to queen inside playUci
        if (game_.playUci(uci, error)) {
            message_ = "Played " + game_.moves().back().san + " (" + uci + ").";
            view_.selected = -1; view_.hints.clear(); afterChange();
        } else message_ = "! " + squareName(view_.selected) + " cannot go to " + square + ". Pick one of the highlighted squares.";
        return;
    }
    // no piece selected yet: a pawn push such as "e4" is valid SAN, otherwise treat as selecting
    std::string error;
    if (game_.playSan(square, error)) { message_ = "Played " + game_.moves().back().san + "."; afterChange(); return; }
    showHint(square);
}

void App::handleMove(const std::string& raw) {
    std::string text = removeSpaces(raw);
    if (text.empty()) { message_ = "! Usage: /move e2e4   or   /move Nf3   or   /move e2  (select a piece)"; return; }
    if (game_.isOver()) { message_ = "! The game is finished. Use /undo, /new or /menu."; return; }
    std::string lowered = Terminal::lower(text), error;
    if (isUciText(lowered)) {
        if (game_.playUci(lowered, error)) {
            message_ = "Played " + game_.moves().back().san + " (" + lowered + ").";
            view_.selected = -1; view_.hints.clear(); afterChange();
        } else message_ = "! " + error;
        return;
    }
    if (lowered.size() == 2 && looksLikeSquare(lowered)) { selectOrMoveTo(lowered); return; }
    if (game_.playSan(text, error)) {
        message_ = "Played " + game_.moves().back().san + ".";
        view_.selected = -1; view_.hints.clear(); afterChange();
    } else message_ = "! " + error + " Try e2e4 or Nf3.";
}
