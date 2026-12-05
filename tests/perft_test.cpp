#include "Board.h"
#include <iostream>
#include <string>
#include <vector>

struct Case { const char* name; const char* fen; std::vector<unsigned long long> counts; };

int main() {
    const std::vector<Case> cases = {
        {"start position", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", {20, 400, 8902, 197281}},
        {"Kiwipete",       "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1", {48, 2039, 97862}},
        {"position 3",     "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1", {14, 191, 2812, 43238}},
        {"position 4",     "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1", {6, 264, 9467}},
        {"position 5",     "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8", {44, 1486, 62379}},
    };
    for (const Case& c : cases) {
        Board board; std::string error;
        if (!board.loadFen(c.fen, error)) { std::cerr << "FAIL: " << c.name << " FEN rejected: " << error << '\n'; return 1; }
        if (board.fen() != std::string(c.fen)) { std::cerr << "FAIL: " << c.name << " FEN round-trip: " << board.fen() << '\n'; return 1; }
        for (size_t d = 0; d < c.counts.size(); ++d) {
            unsigned long long actual = board.perft(static_cast<int>(d) + 1);
            std::cout << c.name << " perft " << d + 1 << ": " << actual << '\n';
            if (actual != c.counts[d]) { std::cerr << "FAIL: expected " << c.counts[d] << '\n'; return 1; }
        }
    }
    std::cout << "PASS: perft on 5 standard positions\n";
    return 0;
}
