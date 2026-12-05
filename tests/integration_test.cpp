#include "Game.h"
#include "PgnImporter.h"
#include "SaveManager.h"
#include "Scoreboard.h"
#include <cstdio>
#include <iostream>
#include <string>

static int failures = 0;
#define CHECK(cond, label) do { if(!(cond)) { std::cerr << "FAIL: " << label << '\n'; ++failures; } } while(0)

int main() {
    std::string error;

    // --- SAN, PGN, undo/redo, save/load -------------------------------------
    Game game;
    for (const std::string move : {"e2e4","e7e5","g1f3","b8c6","f1b5"})
        if (!game.playUci(move, error)) { std::cerr << move << ": " << error << '\n'; return 1; }
    CHECK(game.moves().size() == 5 && game.moves()[0].san == "e4" && game.moves()[4].san == "Bb5", "SAN history");
    CHECK(game.pgn().find("1. e4 e5 2. Nf3 Nc6 3. Bb5") != std::string::npos, "PGN move text");
    CHECK(game.undo() && game.redo() && game.moves().size() == 5, "undo/redo");
    game.setNames("Alice", "Bob");
    CHECK(SaveManager::saveGame(game, "tests/integration_save.tmp", error), "save");
    Game loaded;
    CHECK(SaveManager::loadGame(loaded, "tests/integration_save.tmp", error), "load");
    std::remove("tests/integration_save.tmp");
    CHECK(loaded.board().fen() == game.board().fen() && loaded.moves().size() == 5, "save/load replay");
    CHECK(loaded.whiteName() == "Alice" && loaded.blackName() == "Bob", "player names survive save/load");

    // --- special moves ------------------------------------------------------
    Game castle;
    CHECK(castle.setFen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", error) && castle.playUci("e1g1", error), "castling");
    CHECK(castle.board().at(parseSquare("g1")).type() == PieceType::King && castle.board().at(parseSquare("f1")).type() == PieceType::Rook, "castling rook");
    Game ep;
    CHECK(ep.setFen("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1", error) && ep.playUci("e5d6", error) && ep.board().at(parseSquare("d5")).empty(), "en passant");
    Game promo;
    CHECK(promo.setFen("4k3/P7/8/8/8/8/8/4K3 w - - 0 1", error) && promo.playUci("a7a8n", error) && promo.board().at(parseSquare("a8")).type() == PieceType::Knight, "promotion");

    // --- SAN input (/move Nf3, O-O ...) ---------------------------------------
    Game san;
    CHECK(san.playSan("e4", error) && san.playSan("e5", error) && san.playSan("Nf3", error) && san.playSan("Nc6", error), "SAN pawn/piece input");
    CHECK(!san.playSan("Nf3", error), "illegal SAN rejected");
    Game sanCastle;
    CHECK(sanCastle.setFen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", error) && sanCastle.playSan("O-O", error) && sanCastle.playSan("0-0-0", error), "SAN castling");
    Game amb;
    CHECK(amb.setFen("4k3/8/8/8/8/8/K7/R6R w - - 0 1", error) && !amb.playSan("Rd1", error), "ambiguous Rd1 is rejected");
    CHECK(amb.playSan("Rad1", error) && amb.playSan("Kf7", error), "SAN with file disambiguation");
    CHECK(amb.setFen("4k3/8/8/R7/8/8/8/R3K3 w - - 0 1", error) && amb.sanFor(Move{parseSquare("a5"), parseSquare("a3"), 0, false, false}) == "R5a3", "SAN disambiguation by rank");

    // --- FEN validation (all of these used to be accepted) -----------------------
    Board b;
    CHECK(!b.loadFen("4k3/8/8/8/8/8/8/4K3 x - - 0 1", error), "bad side-to-move rejected");
    CHECK(!b.loadFen("4k3/8/8/8/8/8/4R3/4K3 w - - 0 1", error), "king capturable rejected");
    CHECK(!b.loadFen("4k3/8/8/8/8/8/8/4K3 w KQkq - 0 1", error), "castling without rooks rejected");
    CHECK(!b.loadFen("4k3/8/8/8/8/8/8/4K3 w - e3 0 1", error), "wrong en-passant rejected");
    CHECK(!b.loadFen("4k3/8/8/8/8/PPPPPPPP/P7/4K3 w - - 0 1", error), "nine pawns rejected");
    CHECK(b.loadFen("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1", error), "valid en-passant FEN accepted");

    // --- repetition ignores an en-passant square nobody can use ---------------
    Game rep;
    for (const char* m : {"g1f3","g8f6","f3g1","f6g8","g1f3","g8f6","f3g1","f6g8"}) rep.playUci(m, error);
    std::string reason;
    CHECK(rep.canClaimDraw(reason) && reason == "threefold repetition", "threefold repetition");

    // --- PGN import ------------------------------------------------------------
    {
        const std::string text =
            "[Event \"Test\"]\n[White \"Ann\"]\n[Black \"Ben\"]\n[Result \"1-0\"]\n\n"
            "1. e4 {king pawn} e5 2. Nf3 (2. f4 exf4) Nc6 $1 3. Bb5 a6 4. Ba4 Nf6 5. O-O *\n";
        Game g; PgnImporter::Info info;
        CHECK(PgnImporter::parse(text, g, info, error), "PGN parse: " + error);
        CHECK(g.moves().size() == 9 && g.whiteName() == "Ann" && g.blackName() == "Ben", "PGN import moves + names");
        Game again; PgnImporter::Info info2;
        CHECK(PgnImporter::parse(g.pgn(), again, info2, error) && again.board().fen() == g.board().fen(), "PGN export/import round-trip");
        Game bad; PgnImporter::Info info3;
        CHECK(!PgnImporter::parse("1. e4 e5 2. Ke4", bad, info3, error), "illegal PGN move rejected");
    }
    for (const char* file : {"opera_game","immortal_game","evergreen_game","scholars_mate","fools_mate"}) {
        Game g; PgnImporter::Info info;
        std::string path = std::string("data/games/") + file + ".pgn";
        CHECK(PgnImporter::loadFile(path, g, info, error), path + ": " + error);
        CHECK(g.result() == info.result && g.result() != "*", path + " ends with its recorded result");
    }

    // --- game end / undo of result ----------------------------------------------
    Game mate;
    for (const char* m : {"f2f3","e7e5","g2g4","d8h4"}) mate.playUci(m, error);
    CHECK(mate.result() == "0-1" && mate.isOver(), "fool's mate detected");
    CHECK(!mate.playUci("a2a3", error), "no moves after checkmate");
    CHECK(mate.undo() && !mate.isOver(), "undo reopens a finished game");
    Game resigned; resigned.playUci("e2e4", error); resigned.resign(); // Black is to move, so Black resigns
    CHECK(resigned.result() == "1-0", "resign");
    Game resignedEarly; resignedEarly.resign(Color::White);
    CHECK(resignedEarly.undo() && !resignedEarly.isOver(), "undo clears a resignation even with no moves");

    // --- scoreboard --------------------------------------------------------------
    Scoreboard sb;
    sb.record("Ann", "Ben", "1-0"); sb.record("Ann", "Ben", "1/2-1/2"); sb.record("Ben", "Ann", "1-0");
    auto r = sb.ranked();
    CHECK(r[0].name == "Ann" && r[0].wins == 1 && r[0].draws == 1 && r[0].losses == 1 && r[0].points() == 3, "scoreboard tally for Ann");
    CHECK(r[1].name == "Ben" && r[1].wins == 1 && r[1].draws == 1 && r[1].losses == 1, "scoreboard tally for Ben");
    sb.unrecord("Ben", "Ann", "1-0");
    CHECK(sb.ranked()[0].losses == 0, "scoreboard unrecord");
    CHECK(sb.save("tests/score.tmp"), "scoreboard save");
    Scoreboard sb2; CHECK(sb2.load("tests/score.tmp") && sb2.ranked().size() == 2, "scoreboard load");
    std::remove("tests/score.tmp");
    sb2.clear(); CHECK(sb2.empty(), "scoreboard clear");

    if (failures) { std::cerr << failures << " check(s) failed\n"; return 1; }
    std::cout << "PASS: SAN input, PGN import/export, FEN validation, special moves, save/load, scoreboard\n";
    return 0;
}
