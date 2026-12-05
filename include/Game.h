#pragma once
#include "Board.h"
#include <string>
#include <vector>

struct PlayedMove {
    Move move;
    std::string san;
    ChessPiece captured;
    Color mover = Color::None;
};

class Game {
    Board board_;
    Board startBoard_;
    std::vector<Board> positions_;
    std::vector<PlayedMove> moves_;
    std::vector<Move> redo_;
    std::string result_ = "*";
    std::string whiteName_ = "Player 1";
    std::string blackName_ = "Player 2";
    std::string recordedResult_; // result already added to the scoreboard ("" = none)
    bool playInternal(const Move& move, bool keepRedo);
    bool automaticDraw() const;
public:
    Game();
    void newGame();
    bool setFen(const std::string& fen, std::string& error);
    const Board& board() const { return board_; }
    const Board& startBoard() const { return startBoard_; }
    const std::vector<PlayedMove>& moves() const { return moves_; }
    const std::vector<Board>& positions() const { return positions_; }
    bool playMove(const Move& move);
    bool playUci(const std::string& uci, std::string& error);
    bool playSan(const std::string& san, std::string& error);
    static std::string normalizeSan(std::string san);
    bool undo();
    bool redo();
    std::string sanFor(const Move& move) const;
    std::string status() const;
    bool canClaimDraw(std::string& reason) const;
    void resign();
    void resign(Color side);
    void agreeDraw();
    void restoreResult(const std::string& result) { if(result=="1-0"||result=="0-1"||result=="1/2-1/2"||result=="*") result_=result; }
    std::string result() const;
    std::string pgn() const;
    std::string startFen() const { return startBoard_.fen(); }
    std::vector<ChessPiece> capturedBy(Color color) const;
    int materialBalance() const;
    std::string uciHistory() const;
    bool hasExplicitResult() const { return result_ != "*"; }
    bool isOver() const { return result() != "*"; }
    const std::string& whiteName() const { return whiteName_; }
    const std::string& blackName() const { return blackName_; }
    void setNames(const std::string& white, const std::string& black) { if(!white.empty()) whiteName_=white; if(!black.empty()) blackName_=black; }
    const std::string& recordedResult() const { return recordedResult_; }
    void setRecordedResult(const std::string& r) { recordedResult_=r; }
};
