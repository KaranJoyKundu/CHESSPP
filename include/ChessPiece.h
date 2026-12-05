#pragma once
#include <string>

enum class Color { None, White, Black };
enum class PieceType { Empty, Pawn, Knight, Bishop, Rook, Queen, King };

class ChessPiece {
    PieceType type_;
    Color color_;
public:
    ChessPiece() : type_(PieceType::Empty), color_(Color::None) {}
    ChessPiece(PieceType type, Color color) : type_(type), color_(type == PieceType::Empty ? Color::None : color) {}
    PieceType type() const { return type_; }
    Color color() const { return color_; }
    bool empty() const { return type_ == PieceType::Empty; }
    char fenChar() const;
    std::string symbol() const;
    int value() const;
    static ChessPiece fromFen(char c);
    bool operator==(const ChessPiece& other) const { return type_ == other.type_ && color_ == other.color_; }
};

char pieceLetter(PieceType type);
PieceType pieceTypeFromLetter(char c);
Color opposite(Color color);
