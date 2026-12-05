#include "PgnImporter.h"
#include <cctype>
#include <fstream>
#include <sstream>

namespace {
bool isResult(const std::string& t) { return t == "1-0" || t == "0-1" || t == "1/2-1/2" || t == "*"; }
}

bool PgnImporter::parse(const std::string& text, Game& game, Info& info, std::string& error) {
    info = Info{};
    // count games (a header line "[Event " starts each one) and cut the text at the second game
    std::string body = text;
    int games = 0; size_t secondStart = std::string::npos, pos = 0;
    while ((pos = body.find("[Event ", pos)) != std::string::npos) {
        if (pos == 0 || body[pos - 1] == '\n') { if (++games == 2) secondStart = pos; }
        pos += 7;
    }
    info.gamesInFile = games > 0 ? games : 1;
    if (secondStart != std::string::npos) body = body.substr(0, secondStart);

    // headers
    std::istringstream in(body); std::string line, moveText; bool inMoves = false;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t a = line.find_first_not_of(" \t");
        if (a == std::string::npos) { if (!info.headers.empty()) inMoves = true; continue; }
        if (!inMoves && line[a] == '[') {
            size_t sp = line.find(' ', a), q1 = line.find('"', a), q2 = line.rfind('"');
            if (sp != std::string::npos && q1 != std::string::npos && q2 > q1)
                info.headers[line.substr(a + 1, sp - a - 1)] = line.substr(q1 + 1, q2 - q1 - 1);
            continue;
        }
        inMoves = true;
        if (line[a] == ';') continue; // rest-of-line comment
        moveText += line + "\n";
    }

    Game candidate; std::string err;
    auto fenIt = info.headers.find("FEN");
    if (fenIt != info.headers.end() && !candidate.setFen(fenIt->second, err)) { error = "PGN has an invalid [FEN] header: " + err; return false; }

    // strip {comments}, (variations) and ;comments, then tokenise
    std::string clean; int paren = 0; bool brace = false;
    for (size_t i = 0; i < moveText.size(); ++i) {
        char c = moveText[i];
        if (brace) { if (c == '}') brace = false; continue; }
        if (c == '{') { brace = true; continue; }
        if (c == '(') { ++paren; continue; }
        if (c == ')') { if (paren > 0) --paren; continue; }
        if (paren > 0) continue;
        if (c == ';') { while (i < moveText.size() && moveText[i] != '\n') ++i; continue; }
        clean += c;
    }
    std::istringstream tokens(clean); std::string tok; int count = 0;
    while (tokens >> tok) {
        if (isResult(tok)) { info.result = tok; break; }
        if (tok[0] == '$') continue; // numeric annotation glyph
        // strip a leading move number such as "12." or "12..."
        size_t k = 0; while (k < tok.size() && std::isdigit(static_cast<unsigned char>(tok[k]))) ++k;
        if (k > 0 && k < tok.size() && tok[k] == '.') { while (k < tok.size() && tok[k] == '.') ++k; tok = tok.substr(k); }
        else if (k == tok.size()) continue; // bare number
        if (tok.empty()) continue;
        if (!candidate.playSan(tok, err)) {
            error = "Move " + std::to_string(count / 2 + 1) + " ('" + tok + "'): " + err;
            return false;
        }
        ++count;
    }
    if (info.result == "*") { auto r = info.headers.find("Result"); if (r != info.headers.end() && isResult(r->second)) info.result = r->second; }
    if (count == 0 && fenIt == info.headers.end() && info.headers.empty()) { error = "No chess moves or PGN headers were found in this file."; return false; }
    auto w = info.headers.find("White"), b = info.headers.find("Black");
    candidate.setNames(w != info.headers.end() ? w->second : "", b != info.headers.end() ? b->second : "");
    candidate.restoreResult(info.result); // resignations / agreed draws recorded in the header
    game = candidate; error.clear();
    return true;
}

bool PgnImporter::loadFile(const std::string& path, Game& game, Info& info, std::string& error) {
    std::ifstream in(path);
    if (!in) { error = "PGN file not found: " + path; return false; }
    std::stringstream buffer; buffer << in.rdbuf();
    return parse(buffer.str(), game, info, error);
}
