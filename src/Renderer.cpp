#include "Renderer.h"
#include "Terminal.h"
#include <algorithm>
#include <iostream>
#include <sstream>

namespace {
const char* RESET = "\033[0m";
std::string bg(int r, int g, int b) { return "\033[48;2;" + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m"; }
std::string fg(int r, int g, int b, bool bold = false) {
    return std::string(bold ? "\033[1;38;2;" : "\033[38;2;") + std::to_string(r) + ";" + std::to_string(g) + ";" + std::to_string(b) + "m";
}
// palette
const std::string BORDER = fg(105, 130, 165);
const std::string ACCENT = fg(115, 190, 245, true);
const std::string TEXT = fg(222, 228, 240);
const std::string DIM = fg(140, 155, 175);
const std::string GOOD = fg(120, 215, 150, true);
const std::string WARN = fg(255, 209, 102, true);
const std::string BAD = fg(255, 110, 110, true);

// number of visible columns (skips ANSI escapes, counts UTF-8 code points)
int vlen(const std::string& s) {
    int n = 0;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c == 0x1b) { while (i < s.size() && s[i] != 'm') ++i; ++i; continue; }
        if ((c & 0xC0) != 0x80) ++n;
        ++i;
    }
    return n;
}
std::string pad(const std::string& s, int w) { int v = vlen(s); return v >= w ? s : s + std::string(static_cast<size_t>(w - v), ' '); }
std::string rep(const std::string& unit, int n) { std::string o; for (int i = 0; i < n; ++i) o += unit; return o; }
std::vector<std::string> wrap(const std::string& text, int width) {
    std::vector<std::string> lines; std::istringstream in(text); std::string word, line;
    while (in >> word) {
        if (!line.empty() && static_cast<int>(line.size() + 1 + word.size()) > width) { lines.push_back(line); line.clear(); }
        if (!line.empty()) line += ' ';
        line += word;
    }
    if (!line.empty()) lines.push_back(line);
    if (lines.empty()) lines.push_back("");
    return lines;
}
// ---- single-line boxes (inner = columns between the two vertical bars) ----
std::string boxTop(const std::string& title, int inner) {
    std::string s = BORDER + "┌";
    if (title.empty()) s += rep("─", inner);
    else s += "─ " + ACCENT + title + BORDER + " " + rep("─", std::max(0, inner - 3 - vlen(title)));
    return s + "┐" + RESET;
}
std::string boxDivider(const std::string& title, int inner) {
    std::string s = BORDER + "├";
    if (title.empty()) s += rep("─", inner);
    else s += "─ " + ACCENT + title + BORDER + " " + rep("─", std::max(0, inner - 3 - vlen(title)));
    return s + "┤" + RESET;
}
std::string boxLine(const std::string& content, int inner) {
    return BORDER + "│" + RESET + " " + pad(content, inner - 2) + RESET + " " + BORDER + "│" + RESET;
}
std::string boxBottom(int inner) { return BORDER + "└" + rep("─", inner) + "┘" + RESET; }

std::string capturedSymbols(const std::vector<ChessPiece>& pieces) {
    std::string s; for (const auto& p : pieces) s += p.symbol();
    return s.empty() ? "-" : s;
}
std::string shortName(const std::string& n) { return n.size() > 16 ? n.substr(0, 16) : n; }

void printMessage(const std::string& message, int inner) {
    if (message.empty()) return;
    bool error = message[0] == '!';
    std::string text = error ? Terminal::trim(message.substr(1)) : message;
    std::cout << boxTop("", inner) << "\n";
    bool first = true;
    for (const std::string& l : wrap(text, inner - 6)) {
        std::cout << boxLine((error ? BAD : WARN) + (first ? (error ? "✖ " : "► ") : "  ") + l, inner) << "\n";
        first = false;
    }
    std::cout << boxBottom(inner) << "\n";
}
}  // namespace

void ConsoleRenderer::renderGame(const Game& game, const ViewState& view, const std::string& message) {
    const Board& board = game.board();
    Terminal::clear();
    const int cellW = view.large ? 7 : 5, cellH = view.large ? 3 : 1;
    const int boardW = cellW * 8;
    const int totalInner = 80;
    std::cout << "  " << ACCENT << "C H E S S + +" << DIM << "   Terminal Chess Lab";
    if (view.replay) std::cout << WARN << "   [ REPLAY MODE ]";
    std::cout << RESET << "\n";

    int checkedKing = board.inCheck(board.turn()) ? board.kingSquare(board.turn()) : -1;
    const PlayedMove* last = game.moves().empty() ? nullptr : &game.moves().back();
    const std::string frame = fg(225, 185, 90, true);

    // ---------- left block: the boxed board ----------
    std::vector<std::string> left;
    auto fileLabels = [&]() {
        std::string s = "     ";
        for (int c = 0; c < 8; ++c) {
            char letter = view.flipped ? static_cast<char>('h' - c) : static_cast<char>('a' + c);
            s += DIM + std::string(static_cast<size_t>((cellW - 1) / 2), ' ') + letter + std::string(static_cast<size_t>(cellW / 2), ' ');
        }
        return s + RESET;
    };
    left.push_back(fileLabels());
    left.push_back("    " + frame + "╔" + rep("═", boardW) + "╗" + RESET);
    for (int dr = 0; dr < 8; ++dr) {
        int actualRow = view.flipped ? 7 - dr : dr;
        for (int sub = 0; sub < cellH; ++sub) {
            bool mid = sub == cellH / 2;
            std::string line = "  ";
            line += mid ? DIM + std::string(1, static_cast<char>('0' + (8 - actualRow))) + RESET : " ";
            line += " " + frame + "║" + RESET;
            for (int dc = 0; dc < 8; ++dc) {
                int actualCol = view.flipped ? 7 - dc : dc, sq = actualRow * 8 + actualCol;
                bool light = ((actualRow + actualCol) % 2 == 0);
                int br = light ? 125 : 80, bgC = light ? 148 : 102, bb = light ? 178 : 132;
                bool isLast = last && (sq == last->move.from || sq == last->move.to);
                bool isHint = std::find(view.hints.begin(), view.hints.end(), sq) != view.hints.end();
                if (isLast) { br = 170; bgC = 140; bb = 70; }
                if (isHint) { br = 70; bgC = 155; bb = 100; }
                if (sq == view.selected) { br = 200; bgC = 150; bb = 60; }
                if (sq == checkedKing) { br = 200; bgC = 65; bb = 70; }
                line += bg(br, bgC, bb);
                const ChessPiece& p = board.at(sq);
                std::string inside;
                if (!mid) inside = std::string(static_cast<size_t>(cellW), ' ');
                else {
                    std::string glyph = " ";
                    std::string color = TEXT;
                    if (!p.empty()) glyph = p.symbol(), color = p.color() == Color::White ? fg(255, 255, 255, true) : fg(10, 12, 20, true);
                    else if (isHint) glyph = "●", color = fg(20, 70, 35, true);
                    inside = std::string(static_cast<size_t>((cellW - 1) / 2), ' ') + color + glyph + std::string(static_cast<size_t>(cellW / 2), ' ');
                }
                line += inside + RESET;
            }
            line += frame + "║" + RESET;
            if (mid) line += " " + DIM + std::string(1, static_cast<char>('0' + (8 - actualRow))) + RESET;
            left.push_back(line);
        }
    }
    left.push_back("    " + frame + "╚" + rep("═", boardW) + "╝" + RESET);
    left.push_back(fileLabels());
    const int leftW = 4 + 1 + boardW + 1 + 3;

    // ---------- right block: match panel ----------
    const int panelInner = 30;
    std::vector<std::string> panel;
    panel.push_back(boxTop(view.replay ? "REPLAY" : "MATCH", panelInner));
    bool whiteTurn = board.turn() == Color::White;
    panel.push_back(boxLine(std::string(whiteTurn ? GOOD + "▶ " : "  ") + TEXT + "○ " + shortName(game.whiteName()) + DIM + " (W)", panelInner));
    panel.push_back(boxLine(std::string(!whiteTurn ? GOOD + "▶ " : "  ") + TEXT + "● " + shortName(game.blackName()) + DIM + " (B)", panelInner));
    panel.push_back(boxDivider("STATUS", panelInner));
    std::string status = game.status();
    for (const std::string& l : wrap(status, panelInner - 4)) {
        bool alert = status.find("CHECK") != std::string::npos || status.find("DRAW") != std::string::npos || status.find("Game over") != std::string::npos;
        panel.push_back(boxLine((alert ? WARN : TEXT) + l, panelInner));
    }
    panel.push_back(boxLine(DIM + "Move " + TEXT + std::to_string(board.fullmoveNumber()) + DIM + "   Last: " + TEXT + (last ? last->san : "none"), panelInner));
    if (view.replay) {
        panel.push_back(boxLine(DIM + "Position " + TEXT + std::to_string(view.replayPos) + DIM + " / " + TEXT + std::to_string(view.replayTotal), panelInner));
        if (view.replayResult != "*") panel.push_back(boxLine(DIM + "Final result: " + TEXT + view.replayResult, panelInner));
    }
    panel.push_back(boxDivider("CAPTURED", panelInner));
    panel.push_back(boxLine(DIM + "White took " + TEXT + capturedSymbols(game.capturedBy(Color::White)), panelInner));
    panel.push_back(boxLine(DIM + "Black took " + TEXT + capturedSymbols(game.capturedBy(Color::Black)), panelInner));
    int balance = game.materialBalance();
    panel.push_back(boxLine(DIM + "Material: " + TEXT + (balance == 0 ? "equal" : balance > 0 ? "White +" + std::to_string(balance) : "Black +" + std::to_string(-balance)), panelInner));
    panel.push_back(boxLine(DIM + "View: " + TEXT + (view.flipped ? "Black side" : "White side"), panelInner));
    panel.push_back(boxBottom(panelInner));

    size_t rows = std::max(left.size(), panel.size() + 1);
    for (size_t i = 0; i < rows; ++i) {
        std::string l = i < left.size() ? left[i] : "";
        std::string r = (i >= 1 && i - 1 < panel.size()) ? panel[i - 1] : "";
        std::cout << pad(l, leftW) << " " << r << "\n";
    }

    // ---------- move history ----------
    std::cout << boxTop("MOVES", totalInner) << "\n";
    if (game.moves().empty()) std::cout << boxLine(DIM + "No moves yet. White starts: try /move e2e4 or just type e4", totalInner) << "\n";
    else {
        std::string all;
        for (size_t i = 0; i < game.moves().size(); ++i) {
            const Board& before = game.positions()[i];
            if (before.turn() == Color::White) all += std::to_string(before.fullmoveNumber()) + ". ";
            else if (i == 0) all += std::to_string(before.fullmoveNumber()) + "... ";
            all += game.moves()[i].san + " ";
        }
        std::vector<std::string> lines = wrap(all, totalInner - 4);
        size_t from = lines.size() > 3 ? lines.size() - 3 : 0;
        for (size_t i = from; i < lines.size(); ++i)
            std::cout << boxLine(TEXT + std::string(i == from && from > 0 ? "… " : "") + lines[i], totalInner) << "\n";
    }
    std::cout << boxBottom(totalInner) << "\n";
    printMessage(message, totalInner);

    // ---------- command bar ----------
    std::cout << boxTop("COMMANDS", totalInner) << "\n";
    if (view.replay) {
        std::cout << boxLine(TEXT + "/next  /prev  /goto 12  /start  /end  /play (take over)  /flip  /size", totalInner) << "\n"
                  << boxLine(TEXT + "/fen  /pgn  /menu  /help  /quit", totalInner) << "\n";
    } else {
        std::cout << boxLine(TEXT + "/move e2e4  /hint e2  /undo  /redo  /flip  /size  /fen  /pgn  /save  /load", totalInner) << "\n"
                  << boxLine(TEXT + "/draw  /resign  /new  /menu  /help  /quit", totalInner) << "\n"
                  << boxLine(DIM + "Tip: you can also type a move directly: e2e4, Nf3, O-O", totalInner) << "\n";
    }
    std::cout << boxBottom(totalInner) << "\n" << RESET;
}

void ConsoleRenderer::renderMenu(const MenuInfo& info, const std::string& message) {
    Terminal::clear();
    std::cout << "\033[1;38;2;115;190;245m"
              << " ██████╗██╗  ██╗███████╗███████╗███████╗\n"
              << "██╔════╝██║  ██║██╔════╝██╔════╝██╔════╝\n"
              << "██║     ███████║█████╗  ███████╗███████╗   ++\n"
              << "██║     ██╔══██║██╔══╝  ╚════██║╚════██║   ++\n"
              << "╚██████╗██║  ██║███████╗███████║███████║\n"
              << " ╚═════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝\n" << RESET
              << DIM << "  TERMINAL CHESS LAB   |   OOP + FEN + PGN + SAVE/LOAD + PERFT" << RESET << "\n\n";
    const int menuInner = 38, scoreInner = 36;
    std::vector<std::string> menu;
    menu.push_back(boxTop("MAIN MENU", menuInner));
    auto item = [&](const std::string& key, const std::string& label) { menu.push_back(boxLine(ACCENT + "[" + key + "] " + TEXT + label, menuInner)); };
    item("1", "New game");
    item("2", "Continue last game");
    menu.push_back(boxLine(DIM + "    " + (info.hasAutosave ? info.autosaveSummary : "no autosave yet"), menuInner));
    item("3", "Load saved game");
    item("4", "Load FEN position");
    item("5", "Load PGN file");
    item("6", "Play an existing game");
    item("7", "View scoreboard");
    item("8", "Clear scoreboard");
    item("9", "OOP concept lab");
    item("10", "Quit");
    menu.push_back(boxBottom(menuInner));

    std::vector<std::string> score;
    score.push_back(boxTop("SCOREBOARD", scoreInner));
    if (info.top.empty()) score.push_back(boxLine(DIM + "No finished games yet.", scoreInner));
    else {
        score.push_back(boxLine(DIM + pad("#  Player", 22) + "W  D  L", scoreInner));
        int rank = 1;
        for (const ScoreEntry& e : info.top) {
            if (rank > 6) break;
            score.push_back(boxLine(TEXT + pad(std::to_string(rank) + ". " + shortName(e.name), 22) + pad(std::to_string(e.wins), 3) + pad(std::to_string(e.draws), 3) + std::to_string(e.losses), scoreInner));
            ++rank;
        }
    }
    score.push_back(boxBottom(scoreInner));
    size_t rows = std::max(menu.size(), score.size());
    for (size_t i = 0; i < rows; ++i)
        std::cout << "  " << pad(i < menu.size() ? menu[i] : "", menuInner + 2) << "  " << (i < score.size() ? score[i] : "") << "\n";
    std::cout << "\n";
    if (!message.empty()) {
        bool error = message[0] == '!';
        std::cout << "  " << (error ? BAD + "✖ " + Terminal::trim(message.substr(1)) : WARN + "► " + message) << RESET << "\n\n";
    }
}

void ConsoleRenderer::renderHelp(bool replay) {
    Terminal::clear();
    const int inner = 80;
    std::cout << "  " << ACCENT << "C H E S S + +" << DIM << "   Command reference" << RESET << "\n";
    auto row = [&](const std::string& cmd, const std::string& text) { std::cout << boxLine(ACCENT + pad(cmd, 22) + TEXT + text, inner) << "\n"; };
    if (!replay) {
        std::cout << boxTop("MAKING MOVES", inner) << "\n";
        row("/move e2e4", "Move by coordinates (also /move e2 e4)");
        row("/move Nf3", "Move by standard notation (O-O castles)");
        row("/move e7e8n", "Promotion: add q, r, b or n (default queen)");
        row("/move e2", "Select a piece, then /move e4 to move it");
        row("/hint e2", "Show every legal destination for a piece");
        row("e2e4  or  Nf3", "Shortcut: type a move without /move");
        std::cout << boxDivider("GAME CONTROL", inner) << "\n";
        row("/undo  /redo", "Take back or restore a move");
        row("/draw", "Claim a draw (threefold / 50 moves)");
        row("/draw agree", "Record a draw agreed by both players");
        row("/resign [white|black]", "Resign (default: the side to move)");
        row("/new", "Start a fresh game (asks first)");
    } else {
        std::cout << boxTop("REPLAY CONTROLS", inner) << "\n";
        row("/next  /prev", "Step one move forward or back");
        row("/goto 12", "Jump to position 12 (0 = start)");
        row("/start  /end", "Jump to the first or last position");
        row("/play", "Leave replay and continue playing from here");
    }
    std::cout << boxDivider("POSITION, FILES AND VIEW", inner) << "\n";
    row("/fen", "Show the current FEN (also written to saves/last.fen)");
    row("/setfen <FEN>", "Load a FEN position (new game, asks first)");
    row("/pgn [name]", "Export PGN to games/<name>.pgn");
    row("/save [name]", "Save to saves/<name>.sav (default: quicksave)");
    row("/load [name]", "Load a save; with no name, shows the list");
    row("/flip   /size", "Flip the board / toggle large squares");
    row("/perft 3", "Count legal move-tree nodes (depth 1 to 5)");
    row("/clear", "Redraw and clean the screen");
    row("/menu   /quit", "Back to main menu (autosaves) / exit");
    std::cout << boxBottom(inner) << "\n\n";
}

void ConsoleRenderer::renderScoreboard(const std::vector<ScoreEntry>& ranked) {
    Terminal::clear();
    const int inner = 56;
    std::cout << "  " << ACCENT << "C H E S S + +" << DIM << "   Scoreboard" << RESET << "\n";
    std::cout << boxTop("RANKING", inner) << "\n";
    if (ranked.empty()) std::cout << boxLine(DIM + "No finished games yet. Play one and it will appear here.", inner) << "\n";
    else {
        std::cout << boxLine(DIM + pad("#", 4) + pad("Player", 20) + pad("Games", 7) + pad("W", 5) + pad("D", 5) + pad("L", 5) + "Pts", inner) << "\n";
        int rank = 1;
        for (const ScoreEntry& e : ranked) {
            std::cout << boxLine(TEXT + pad(std::to_string(rank++), 4) + pad(shortName(e.name), 20) + pad(std::to_string(e.games()), 7)
                                 + pad(std::to_string(e.wins), 5) + pad(std::to_string(e.draws), 5) + pad(std::to_string(e.losses), 5) + std::to_string(e.points()), inner) << "\n";
        }
    }
    std::cout << boxBottom(inner) << "\n" << DIM << "  Win = 2 points, draw = 1 point.\n\n" << RESET;
}

void ConsoleRenderer::renderList(const std::string& title, const std::vector<std::string>& lines, const std::string& footer) {
    Terminal::clear();
    const int inner = 76;
    std::cout << "  " << ACCENT << "C H E S S + +" << DIM << "   " << title << RESET << "\n";
    std::cout << boxTop(title, inner) << "\n";
    for (const std::string& l : lines) std::cout << boxLine(TEXT + l, inner) << "\n";
    std::cout << boxBottom(inner) << "\n";
    if (!footer.empty()) std::cout << DIM << "  " << footer << RESET << "\n";
    std::cout << "\n";
}
