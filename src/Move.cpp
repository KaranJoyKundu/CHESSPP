#include "Move.h"
#include <cctype>

std::string squareName(int square) {
    if (square < 0 || square >= 64) return "??";
    std::string s = "a1";
    s[0] = static_cast<char>('a' + square % 8);
    s[1] = static_cast<char>('8' - square / 8);
    return s;
}
int parseSquare(const std::string& text) {
    if (text.size() != 2 || text[0] < 'a' || text[0] > 'h' || text[1] < '1' || text[1] > '8') return -1;
    return (8 - (text[1] - '0')) * 8 + (text[0] - 'a');
}
std::string moveUci(const Move& move) {
    if (move.from < 0 || move.to < 0) return "????";
    std::string s = squareName(move.from) + squareName(move.to);
    if (move.promotion) s += static_cast<char>(std::tolower(static_cast<unsigned char>(move.promotion)));
    return s;
}
