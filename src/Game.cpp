#include "Game.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace {
const std::string STANDARD_FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
std::string dateTag() {
    std::time_t now=std::time(nullptr); std::tm tm{};
    if(const std::tm* local=std::localtime(&now)) tm=*local;
    std::ostringstream s; s<<std::put_time(&tm,"%Y.%m.%d"); return s.str();
}
}
Game::Game() { newGame(); }
void Game::newGame() {
    board_.reset(); startBoard_=board_; positions_.assign(1,board_); moves_.clear(); redo_.clear(); result_="*"; recordedResult_.clear();
}
bool Game::setFen(const std::string& fenText, std::string& error) {
    Board candidate;
    if(!candidate.loadFen(fenText,error))return false;
    board_=candidate;startBoard_=candidate;positions_.assign(1,board_);moves_.clear();redo_.clear();result_="*";recordedResult_.clear();return true;
}
std::string Game::sanFor(const Move& move) const {
    const ChessPiece& piece=board_.at(move.from);
    if(piece.empty())return "?";
    std::string san;
    bool capture=!board_.at(move.to).empty()||move.enPassant;
    if(move.castle) san=move.to>move.from?"O-O":"O-O-O";
    else {
        if(piece.type()!=PieceType::Pawn) {
            san+=pieceLetter(piece.type());
            bool sameFile=false,sameRank=false,ambiguous=false;
            for(const Move& other:board_.legalMoves()) {
                if(other.from==move.from||other.to!=move.to)continue;
                const ChessPiece& op=board_.at(other.from);
                if(op.type()!=piece.type()||op.color()!=piece.color())continue;
                ambiguous=true;
                if(other.from%8==move.from%8)sameFile=true;
                if(other.from/8==move.from/8)sameRank=true;
            }
            if(ambiguous) {
                if(!sameFile)san+=static_cast<char>('a'+move.from%8);
                else if(!sameRank)san+=static_cast<char>('8'-move.from/8);
                else san+=squareName(move.from);
            }
        } else if(capture) san+=static_cast<char>('a'+move.from%8);
        if(capture)san+='x';
        san+=squareName(move.to);
        if(move.promotion){san+='=';san+=static_cast<char>(std::toupper(static_cast<unsigned char>(move.promotion)));}
    }
    Board next=board_;next.makeMove(move);
    if(next.inCheck(next.turn()))san+=next.legalMoves().empty()?'#':'+';
    return san;
}
bool Game::playInternal(const Move& requested, bool keepRedo) {
    if(result_!="*"||automaticDraw())return false;
    std::vector<Move> legal=board_.legalMoves();
    auto it=std::find_if(legal.begin(),legal.end(),[&](const Move& m){return m.from==requested.from&&m.to==requested.to&&m.promotion==requested.promotion;});
    if(it==legal.end())return false;
    Move m=*it; ChessPiece captured=board_.at(m.to);
    if(m.enPassant)captured=board_.at(m.to+(board_.turn()==Color::White?8:-8));
    std::string san=sanFor(m); Color mover=board_.turn();
    board_.makeMove(m); moves_.push_back({m,san,captured,mover}); positions_.push_back(board_);
    if(!keepRedo) redo_.clear();
    return true;
}
bool Game::playMove(const Move& move) { return playInternal(move,false); }
bool Game::playUci(const std::string& raw, std::string& error) {
    std::string uci=raw;for(char& c:uci)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if(uci.size()!=4&&uci.size()!=5){error="Move format is e2e4; promotion may be e7e8q.";return false;}
    int from=parseSquare(uci.substr(0,2)),to=parseSquare(uci.substr(2,2));
    if(from<0||to<0){error="Invalid square. Use coordinates such as e2e4.";return false;}
    char promo=uci.size()==5?uci[4]:0;
    if(promo&&promo!='q'&&promo!='r'&&promo!='b'&&promo!='n'){error="Promotion suffix must be q, r, b, or n.";return false;}
    if(isOver()){error="The game is finished. Use /undo or start a new game.";return false;}
    auto legal=board_.legalMoves();
    std::vector<Move> matches;
    for(const Move& m:legal)if(m.from==from&&m.to==to&&(promo?m.promotion==promo:(!m.promotion||m.promotion=='q')))matches.push_back(m);
    if(matches.empty()){error="Illegal move in this position.";return false;}
    if(!playMove(matches.front())){error="The game is finished. Undo or start a new game.";return false;}
    error.clear();return true;
}
std::string Game::normalizeSan(std::string san) {
    std::string out;
    for(char c:san) { if(c=='+'||c=='#'||c=='!'||c=='?'||c=='='||c==' '||c=='\r'||c=='\n') continue; out+=c; }
    if(out=="0-0"||out=="o-o"||out=="O-O") return "O-O";
    if(out=="0-0-0"||out=="o-o-o"||out=="O-O-O") return "O-O-O";
    return out;
}
bool Game::playSan(const std::string& raw, std::string& error) {
    std::string wanted=normalizeSan(raw);
    if(wanted.empty()){error="Empty move.";return false;}
    if(isOver()){error="The game is finished. Use /undo or start a new game.";return false;}
    std::vector<Move> hits;
    for(const Move& m:board_.legalMoves()) {
        std::string s=normalizeSan(sanFor(m));
        if(s==wanted) hits.push_back(m);
    }
    if(hits.empty()){error="'"+raw+"' is not a legal move here.";return false;}
    if(!playMove(hits.front())){error="The game is finished. Use /undo or start a new game.";return false;}
    error.clear();return true;
}
bool Game::undo() {
    if(moves_.empty()){ if(result_!="*"){result_="*";return true;} return false; }
    redo_.push_back(moves_.back().move);moves_.pop_back();positions_.pop_back();board_=positions_.back();result_="*";return true;
}
bool Game::redo() {
    if(redo_.empty())return false;
    Move m=redo_.back();redo_.pop_back();
    if(!playInternal(m,true))return false;
    return true;
}
bool Game::automaticDraw() const {
    if(board_.halfmoveClock()>=150||board_.insufficientMaterial())return true;
    int count=0;std::string key=board_.positionKey();
    for(const Board& b:positions_)if(b.positionKey()==key)++count;
    return count>=5;
}
bool Game::canClaimDraw(std::string& reason) const {
    if(board_.halfmoveClock()>=100){reason="50-move rule";return true;}
    int count=0;std::string key=board_.positionKey();for(const Board& b:positions_)if(b.positionKey()==key)++count;
    if(count>=3){reason="threefold repetition";return true;}
    reason.clear();return false;
}
std::string Game::status() const {
    if(result_!="*")return result_=="1-0"?"Game over: White wins.":result_=="0-1"?"Game over: Black wins.":"Game over: draw.";
    auto legal=board_.legalMoves();
    if(legal.empty()) {
        if(board_.inCheck(board_.turn()))return std::string("CHECKMATE: ")+(board_.turn()==Color::White?"Black":"White")+" wins.";
        return "DRAW: stalemate.";
    }
    if(board_.insufficientMaterial())return "DRAW: insufficient material.";
    if(board_.halfmoveClock()>=150)return "DRAW: 75-move rule.";
    int reps=0;for(const Board& b:positions_)if(b.positionKey()==board_.positionKey())++reps;
    if(reps>=5)return "DRAW: fivefold repetition.";
    std::string s=board_.turn()==Color::White?"White to move":"Black to move";
    if(board_.inCheck(board_.turn()))s+="  |  CHECK!";
    std::string reason;if(canClaimDraw(reason))s+="  |  Draw claim available: "+reason;
    return s;
}
void Game::resign() { if(result_=="*")result_=board_.turn()==Color::White?"0-1":"1-0"; }
void Game::resign(Color side) { if(result_=="*")result_=side==Color::White?"0-1":"1-0"; }
void Game::agreeDraw() { if(result_=="*")result_="1/2-1/2"; }
std::string Game::result() const {
    if(result_!="*")return result_;
    auto legal=board_.legalMoves();
    if(legal.empty())return board_.inCheck(board_.turn())?(board_.turn()==Color::White?"0-1":"1-0"):"1/2-1/2";
    if(board_.insufficientMaterial()||board_.halfmoveClock()>=150)return "1/2-1/2";
    int reps=0;for(const Board& b:positions_)if(b.positionKey()==board_.positionKey())++reps;
    if(reps>=5)return "1/2-1/2";
    return "*";
}
std::string Game::pgn() const {
    std::string res=result(); std::ostringstream out;
    auto tag=[](std::string v){std::string o;for(char c:v){if(c=='"'||c=='\\')o+='\\';o+=c;}return o;};
    out<<"[Event \"CHESS++ Local Game\"]\n[Site \"Local\"]\n[Date \""<<dateTag()<<"\"]\n[Round \"-\"]\n"
       <<"[White \""<<tag(whiteName_)<<"\"]\n[Black \""<<tag(blackName_)<<"\"]\n[Result \""<<res<<"\"]\n";
    if(startBoard_.fen()!=STANDARD_FEN)out<<"[SetUp \"1\"]\n[FEN \""<<startBoard_.fen()<<"\"]\n";
    out<<"\n";
    std::string line;
    auto emit=[&](const std::string& token){
        if(!line.empty()&&line.size()+1+token.size()>80){out<<line<<'\n';line.clear();}
        if(!line.empty())line+=' ';
        line+=token;
    };
    for(size_t i=0;i<moves_.size();++i) {
        const Board& before=positions_[i];
        if(before.turn()==Color::White)emit(std::to_string(before.fullmoveNumber())+".");
        else if(i==0)emit(std::to_string(before.fullmoveNumber())+"...");
        emit(moves_[i].san);
    }
    emit(res);
    out<<line<<'\n';return out.str();
}
std::vector<ChessPiece> Game::capturedBy(Color color) const {
    std::vector<ChessPiece> result;
    for(const PlayedMove& m:moves_)if(m.mover==color&&!m.captured.empty())result.push_back(m.captured);
    return result;
}
int Game::materialBalance() const {
    int score=0;for(const PlayedMove& m:moves_)if(!m.captured.empty())score+=(m.mover==Color::White?1:-1)*m.captured.value();return score;
}
std::string Game::uciHistory() const {
    std::ostringstream out;for(size_t i=0;i<moves_.size();++i){if(i)out<<' ';out<<moveUci(moves_[i].move);}return out.str();
}
