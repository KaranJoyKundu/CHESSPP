#pragma once
#include <string>

struct Move {
    int from = -1;
    int to = -1;
    char promotion = 0; // q, r, b, or n; zero means no promotion
    bool enPassant = false;
    bool castle = false;
};

std::string squareName(int square);
int parseSquare(const std::string& text);
std::string moveUci(const Move& move);
