#include "Board.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <stdexcept>
#include <sstream>

Board::Board() { reset(); }
void Board::reset() {
    squares_.fill(ChessPiece{});
    const PieceType back[8] = {PieceType::Rook,PieceType::Knight,PieceType::Bishop,PieceType::Queen,
                               PieceType::King,PieceType::Bishop,PieceType::Knight,PieceType::Rook};
    for (int c = 0; c < 8; ++c) {
        squares_[c] = ChessPiece(back[c], Color::Black);
        squares_[8 + c] = ChessPiece(PieceType::Pawn, Color::Black);
        squares_[48 + c] = ChessPiece(PieceType::Pawn, Color::White);
        squares_[56 + c] = ChessPiece(back[c], Color::White);
    }
    turn_ = Color::White; castling_ = WK | WQ | BK | BQ; ep_ = -1; halfmove_ = 0; fullmove_ = 1;
}
int Board::kingSquare(Color color) const {
    for (int i = 0; i < 64; ++i)
        if (squares_[i].type() == PieceType::King && squares_[i].color() == color) return i;
    return -1;
}
bool Board::isSquareAttacked(int target, Color by) const {
    if (target < 0 || target >= 64) return false;
    int tr = target / 8, tc = target % 8;
    for (int from = 0; from < 64; ++from) {
        const ChessPiece& p = squares_[from];
        if (p.empty() || p.color() != by) continue;
        int r = from / 8, c = from % 8, dr = tr - r, dc = tc - c;
        switch (p.type()) {
            case PieceType::Pawn: {
                int step = by == Color::White ? -1 : 1;
                if (dr == step && std::abs(dc) == 1) return true;
                break;
            }
            case PieceType::Knight:
                if ((std::abs(dr) == 2 && std::abs(dc) == 1) || (std::abs(dr) == 1 && std::abs(dc) == 2)) return true;
                break;
            case PieceType::King:
                if (std::max(std::abs(dr), std::abs(dc)) == 1) return true;
                break;
            default: {
                bool diagonal = std::abs(dr) == std::abs(dc) && dr != 0;
                bool straight = (dr == 0) != (dc == 0);
                bool allowed = p.type() == PieceType::Queen ? (diagonal || straight) :
                    p.type() == PieceType::Bishop ? diagonal : p.type() == PieceType::Rook ? straight : false;
                if (!allowed) break;
                int sr = (dr > 0) - (dr < 0), sc = (dc > 0) - (dc < 0), rr = r + sr, cc = c + sc;
                bool blocked = false;
                while (rr != tr || cc != tc) {
                    if (!squares_[rr * 8 + cc].empty()) { blocked = true; break; }
                    rr += sr; cc += sc;
                }
                if (!blocked) return true;
            }
        }
    }
    return false;
}
bool Board::inCheck(Color color) const {
    int k = kingSquare(color);
    return k >= 0 && isSquareAttacked(k, opposite(color));
}
void Board::addPawnMoves(int from, std::vector<Move>& out) const {
    const ChessPiece& p = squares_[from];
    int step = p.color() == Color::White ? -8 : 8;
    int row = from / 8, col = from % 8, one = from + step;
    auto add = [&](int to, bool ep = false) {
        bool promotes = to / 8 == 0 || to / 8 == 7;
        if (promotes) for (char q : std::string("qrbn")) out.push_back({from,to,q,ep,false});
        else out.push_back({from,to,0,ep,false});
    };
    if (one >= 0 && one < 64 && squares_[one].empty()) {
        add(one);
        int startRow = p.color() == Color::White ? 6 : 1;
        int two = from + step * 2;
        if (row == startRow && squares_[two].empty()) add(two);
    }
    for (int dc : {-1, 1}) {
        int c = col + dc, to = from + step + dc;
        if (c < 0 || c > 7 || to < 0 || to >= 64) continue;
        if (!squares_[to].empty() && squares_[to].color() == opposite(p.color()) && squares_[to].type() != PieceType::King) add(to);
        else if (to == ep_ && squares_[to].empty()) {
            int captured = to + (p.color() == Color::White ? 8 : -8);
            if (captured >= 0 && captured < 64 && squares_[captured].type() == PieceType::Pawn && squares_[captured].color() == opposite(p.color())) add(to, true);
        }
    }
}
std::vector<Move> Board::pseudoMovesFrom(int from) const {
    std::vector<Move> out;
    if (from < 0 || from >= 64 || squares_[from].empty() || squares_[from].color() != turn_) return out;
    const ChessPiece& p = squares_[from];
    int r = from / 8, c = from % 8;
    if (p.type() == PieceType::Pawn) { addPawnMoves(from, out); return out; }
    auto add = [&](int to) {
        if (to < 0 || to >= 64 || squares_[to].color() == turn_ || squares_[to].type() == PieceType::King) return;
        out.push_back({from,to,0,false,false});
    };
    if (p.type() == PieceType::Knight) {
        const int offsets[8][2] = {{-2,-1},{-2,1},{-1,-2},{-1,2},{1,-2},{1,2},{2,-1},{2,1}};
        for (auto& d : offsets) { int rr=r+d[0], cc=c+d[1]; if(rr>=0&&rr<8&&cc>=0&&cc<8)add(rr*8+cc); }
    } else if (p.type() == PieceType::King) {
        for (int dr=-1;dr<=1;++dr) for(int dc=-1;dc<=1;++dc) if(dr||dc) {
            int rr=r+dr,cc=c+dc; if(rr>=0&&rr<8&&cc>=0&&cc<8)add(rr*8+cc);
        }
        int home = turn_ == Color::White ? 7 : 0;
        unsigned kbit = turn_ == Color::White ? WK : BK, qbit = turn_ == Color::White ? WQ : BQ;
        Color enemy = opposite(turn_);
        if (r == home && c == 4 && !isSquareAttacked(from, enemy)) {
            int rook = home*8+7;
            if ((castling_ & kbit) && squares_[rook].type()==PieceType::Rook && squares_[rook].color()==turn_ &&
                squares_[home*8+5].empty() && squares_[home*8+6].empty() &&
                !isSquareAttacked(home*8+5,enemy) && !isSquareAttacked(home*8+6,enemy)) out.push_back({from,home*8+6,0,false,true});
            rook = home*8;
            if ((castling_ & qbit) && squares_[rook].type()==PieceType::Rook && squares_[rook].color()==turn_ &&
                squares_[home*8+1].empty() && squares_[home*8+2].empty() && squares_[home*8+3].empty() &&
                !isSquareAttacked(home*8+3,enemy) && !isSquareAttacked(home*8+2,enemy)) out.push_back({from,home*8+2,0,false,true});
        }
    } else {
        std::vector<std::pair<int,int>> dirs;
        if (p.type()==PieceType::Bishop || p.type()==PieceType::Queen) dirs.insert(dirs.end(),{{-1,-1},{-1,1},{1,-1},{1,1}});
        if (p.type()==PieceType::Rook || p.type()==PieceType::Queen) dirs.insert(dirs.end(),{{-1,0},{1,0},{0,-1},{0,1}});
        for (auto d : dirs) {
            int rr=r+d.first,cc=c+d.second;
            while(rr>=0&&rr<8&&cc>=0&&cc<8) {
                int to=rr*8+cc;
                if(squares_[to].color()==turn_) break;
                if(squares_[to].type()!=PieceType::King) out.push_back({from,to,0,false,false});
                if(!squares_[to].empty()) break;
                rr+=d.first; cc+=d.second;
            }
        }
    }
    return out;
}
std::vector<Move> Board::legalMoves() const {
    std::vector<Move> out;
    for (int from=0;from<64;++from) if(!squares_[from].empty()&&squares_[from].color()==turn_) {
        for (const Move& m : pseudoMovesFrom(from)) {
            Board copy=*this; copy.makeMove(m);
            if (!copy.inCheck(turn_)) out.push_back(m);
        }
    }
    return out;
}
std::vector<Move> Board::legalMovesFrom(int from) const {
    std::vector<Move> out;
    for (const Move& m : legalMoves()) if (m.from == from) out.push_back(m);
    return out;
}
bool Board::makeMove(const Move& m) {
    if (m.from<0||m.from>=64||m.to<0||m.to>=64||squares_[m.from].empty()) return false;
    ChessPiece moving=squares_[m.from], captured=squares_[m.to];
    auto clearRookRight = [&](int square) {
        if(square==63) castling_&=~WK;
        if(square==56) castling_&=~WQ;
        if(square==7) castling_&=~BK;
        if(square==0) castling_&=~BQ;
    };
    clearRookRight(m.from); clearRookRight(m.to);
    if (moving.type()==PieceType::King) castling_ &= moving.color()==Color::White ? ~(WK|WQ) : ~(BK|BQ);
    if (m.enPassant) { int cap=m.to+(moving.color()==Color::White?8:-8); captured=squares_[cap]; squares_[cap]=ChessPiece{}; }
    squares_[m.from]=ChessPiece{};
    squares_[m.to]=m.promotion ? ChessPiece(pieceTypeFromLetter(m.promotion),moving.color()) : moving;
    if (m.castle) {
        if (m.to>m.from) { squares_[m.to-1]=squares_[m.to+1]; squares_[m.to+1]=ChessPiece{}; }
        else { squares_[m.to+1]=squares_[m.to-2]; squares_[m.to-2]=ChessPiece{}; }
    }
    ep_ = -1;
    if (moving.type()==PieceType::Pawn && std::abs(m.to-m.from)==16) ep_=(m.from+m.to)/2;
    halfmove_=(moving.type()==PieceType::Pawn||!captured.empty())?0:halfmove_+1;
    if(turn_==Color::Black)++fullmove_;
    turn_=opposite(turn_);
    return true;
}
std::string Board::fen() const {
    std::ostringstream out;
    for(int r=0;r<8;++r) {
        int empty=0;
        for(int c=0;c<8;++c) { const ChessPiece& p=squares_[r*8+c]; if(p.empty())++empty; else {if(empty){out<<empty;empty=0;}out<<p.fenChar();} }
        if(empty) out<<empty;
        if(r!=7) out<<'/';
    }
    out<<' '<<(turn_==Color::White?'w':'b')<<' ';
    if(!castling_)out<<'-'; else {if(castling_&WK)out<<'K';if(castling_&WQ)out<<'Q';if(castling_&BK)out<<'k';if(castling_&BQ)out<<'q';}
    out<<' '<<(ep_==-1?"-":squareName(ep_))<<' '<<halfmove_<<' '<<fullmove_;
    return out.str();
}
bool Board::loadFen(const std::string& text, std::string& error) {
    std::istringstream in(text); std::vector<std::string> fields; std::string field;
    while(in>>field) fields.push_back(field);
    if(fields.size()!=4&&fields.size()!=6){error="FEN must contain four fields, or all six standard fields.";return false;}
    const std::string& placement=fields[0]; const std::string& active=fields[1];
    const std::string& rights=fields[2]; const std::string& ep=fields[3];
    int half=0,full=1;
    try {
        if(fields.size()==6) {
            size_t used=0; half=std::stoi(fields[4],&used);
            if(used!=fields[4].size())throw std::invalid_argument("halfmove");
            used=0; full=std::stoi(fields[5],&used);
            if(used!=fields[5].size())throw std::invalid_argument("fullmove");
        }
    } catch(...) {error="FEN move counters must be integers.";return false;}
    if(active!="w"&&active!="b"){error="Side to move must be 'w' or 'b'.";return false;}
    std::array<ChessPiece,64> next{}; int r=0,c=0,kingsW=0,kingsB=0,pawnsW=0,pawnsB=0,totalW=0,totalB=0;
    for(char ch:placement) {
        if(ch=='/') {if(c!=8||r>=7){error="Invalid FEN rank layout.";return false;}++r;c=0;continue;}
        if(ch>='1'&&ch<='8') {c+=ch-'0';if(c>8){error="A FEN rank is wider than eight squares.";return false;}continue;}
        ChessPiece p=ChessPiece::fromFen(ch); if(p.empty()||c>=8||r>=8){error="Invalid piece symbol or rank width in FEN.";return false;}
        if(p.type()==PieceType::King) (p.color()==Color::White?kingsW:kingsB)++;
        if(p.type()==PieceType::Pawn) (p.color()==Color::White?pawnsW:pawnsB)++;
        (p.color()==Color::White?totalW:totalB)++;
        if(p.type()==PieceType::Pawn&&(r==0||r==7)){error="Pawns cannot be on rank 1 or rank 8.";return false;}
        next[r*8+c++]=p;
    }
    if(r!=7||c!=8){error="FEN must contain eight complete ranks.";return false;}
    if(kingsW!=1||kingsB!=1){error="FEN must contain exactly one white king and one black king.";return false;}
    unsigned cr=0;
    if(rights!="-") for(char ch:rights) { unsigned bit=ch=='K'?WK:ch=='Q'?WQ:ch=='k'?BK:ch=='q'?BQ:0; if(!bit||(cr&bit)){error="Invalid castling-rights field.";return false;}cr|=bit; }
    int epSq=-1; if(ep!="-") {epSq=parseSquare(ep);if(epSq<0||(ep[1]!='3'&&ep[1]!='6')){error="Invalid en-passant square.";return false;}}
    if(half<0||full<1){error="FEN move counters are invalid.";return false;}
    if(pawnsW>8||pawnsB>8){error="A side cannot have more than eight pawns.";return false;}
    if(totalW>16||totalB>16){error="A side cannot have more than sixteen pieces.";return false;}
    auto has=[&](int sq,PieceType t,Color col){return next[sq].type()==t&&next[sq].color()==col;};
    if((cr&WK)&&!(has(60,PieceType::King,Color::White)&&has(63,PieceType::Rook,Color::White))){error="Castling right K needs a white king on e1 and rook on h1.";return false;}
    if((cr&WQ)&&!(has(60,PieceType::King,Color::White)&&has(56,PieceType::Rook,Color::White))){error="Castling right Q needs a white king on e1 and rook on a1.";return false;}
    if((cr&BK)&&!(has(4,PieceType::King,Color::Black)&&has(7,PieceType::Rook,Color::Black))){error="Castling right k needs a black king on e8 and rook on h8.";return false;}
    if((cr&BQ)&&!(has(4,PieceType::King,Color::Black)&&has(0,PieceType::Rook,Color::Black))){error="Castling right q needs a black king on e8 and rook on a8.";return false;}
    Color mover=active=="w"?Color::White:Color::Black;
    if(epSq>=0) {
        int wantRank=mover==Color::White?6:3; // rank digit of the en-passant target
        int pawnSq=epSq+(mover==Color::White?8:-8);
        if(ep[1]-'0'!=wantRank||!next[epSq].empty()||!has(pawnSq,PieceType::Pawn,opposite(mover))){error="En-passant square does not match the position.";return false;}
    }
    {   // the side that just moved must not have left the opponent... i.e. the side NOT to move cannot be in check
        std::array<ChessPiece,64> saved=squares_; Color savedTurn=turn_;
        squares_=next; turn_=mover;
        bool illegal=inCheck(opposite(mover));
        squares_=saved; turn_=savedTurn;
        if(illegal){error="The side that is not to move cannot be in check.";return false;}
    }
    squares_=next;turn_=active=="w"?Color::White:Color::Black;castling_=cr;ep_=epSq;halfmove_=half;fullmove_=full;
    error.clear(); return true;
}
unsigned long long Board::perft(int depth) const {
    if(depth<=0)return 1ULL;
    if(depth==1)return static_cast<unsigned long long>(legalMoves().size());
    unsigned long long nodes=0;
    for(const Move& m:legalMoves()){Board copy=*this;copy.makeMove(m);nodes+=copy.perft(depth-1);}
    return nodes;
}
std::string Board::positionKey() const {
    std::string f=fen(); std::istringstream in(f);std::string a,b,c,d;in>>a>>b>>c>>d;
    bool epPossible=false;
    if(ep_>=0) for(const Move& m:legalMoves()) if(m.enPassant){epPossible=true;break;}
    if(!epPossible) d="-";
    return a+" "+b+" "+c+" "+d;
}
bool Board::insufficientMaterial() const {
    std::vector<std::pair<PieceType,int>> pieces;
    for(int i=0;i<64;++i) if(!squares_[i].empty()&&squares_[i].type()!=PieceType::King)
        pieces.push_back({squares_[i].type(),(i/8+i%8)%2});
    if(pieces.empty())return true;
    if(pieces.size()==1&&(pieces[0].first==PieceType::Bishop||pieces[0].first==PieceType::Knight))return true;
    if(std::all_of(pieces.begin(),pieces.end(),[](auto p){return p.first==PieceType::Bishop;})) {
        int color=pieces[0].second; return std::all_of(pieces.begin(),pieces.end(),[&](auto p){return p.second==color;});
    }
    return false;
}
