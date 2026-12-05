#pragma once
#include "ChessPiece.h"
#include "Move.h"
#include <array>
#include <string>
#include <vector>

class Board {
public:
    static constexpr unsigned WK = 1, WQ = 2, BK = 4, BQ = 8;
private:
    std::array<ChessPiece, 64> squares_{};
    Color turn_ = Color::White;
    unsigned castling_ = WK | WQ | BK | BQ;
    int ep_ = -1;
    int halfmove_ = 0, fullmove_ = 1;
    void addPawnMoves(int from, std::vector<Move>& out) const;
public:
    Board();
    void reset();
    const ChessPiece& at(int square) const { return squares_[square]; }
    Color turn() const { return turn_; }
    int enPassantSquare() const { return ep_; }
    int halfmoveClock() const { return halfmove_; }
    int fullmoveNumber() const { return fullmove_; }
    unsigned castlingRights() const { return castling_; }
    int kingSquare(Color color) const;
    bool isSquareAttacked(int square, Color by) const;
    bool inCheck(Color color) const;
    std::vector<Move> pseudoMovesFrom(int from) const;
    std::vector<Move> legalMoves() const;
    std::vector<Move> legalMovesFrom(int from) const;
    bool makeMove(const Move& move);
    std::string fen() const;
    bool loadFen(const std::string& text, std::string& error);
    unsigned long long perft(int depth) const;
    std::string positionKey() const;
    bool insufficientMaterial() const;
};
