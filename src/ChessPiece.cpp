#include "ChessPiece.h"
#include <cctype>

char pieceLetter(PieceType type) {
    switch (type) {
        case PieceType::Pawn: return 'P'; case PieceType::Knight: return 'N';
        case PieceType::Bishop: return 'B'; case PieceType::Rook: return 'R';
        case PieceType::Queen: return 'Q'; case PieceType::King: return 'K';
        default: return ' ';
    }
}
PieceType pieceTypeFromLetter(char c) {
    switch (static_cast<char>(std::toupper(static_cast<unsigned char>(c)))) {
        case 'P': return PieceType::Pawn; case 'N': return PieceType::Knight;
        case 'B': return PieceType::Bishop; case 'R': return PieceType::Rook;
        case 'Q': return PieceType::Queen; case 'K': return PieceType::King;
        default: return PieceType::Empty;
    }
}
Color opposite(Color color) {
    return color == Color::White ? Color::Black : color == Color::Black ? Color::White : Color::None;
}
char ChessPiece::fenChar() const {
    char c = pieceLetter(type_);
    if (color_ == Color::Black) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return c;
}
std::string ChessPiece::symbol() const {
    if (empty()) return " ";
    switch (type_) {
        case PieceType::King:   return color_ == Color::White ? "♔" : "♚";
        case PieceType::Queen:  return color_ == Color::White ? "♕" : "♛";
        case PieceType::Rook:   return color_ == Color::White ? "♖" : "♜";
        case PieceType::Bishop: return color_ == Color::White ? "♗" : "♝";
        case PieceType::Knight: return color_ == Color::White ? "♘" : "♞";
        case PieceType::Pawn:   return color_ == Color::White ? "♙" : "♟";
        default: return " ";
    }
}
int ChessPiece::value() const {
    switch (type_) {
        case PieceType::Pawn: return 1; case PieceType::Knight: case PieceType::Bishop: return 3;
        case PieceType::Rook: return 5; case PieceType::Queen: return 9; default: return 0;
    }
}
ChessPiece ChessPiece::fromFen(char c) {
    PieceType t = pieceTypeFromLetter(c);
    if (t == PieceType::Empty) return {};
    return ChessPiece(t, std::isupper(static_cast<unsigned char>(c)) ? Color::White : Color::Black);
}
