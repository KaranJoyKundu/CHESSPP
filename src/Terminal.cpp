#include "Terminal.h"
#include <cctype>
#include <iostream>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

void Terminal::init() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); SetConsoleCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}
void Terminal::clear() {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); CONSOLE_SCREEN_BUFFER_INFO info; DWORD written = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(h, &info)) {
        DWORD cells = static_cast<DWORD>(info.dwSize.X) * static_cast<DWORD>(info.dwSize.Y); COORD origin{0, 0};
        FillConsoleOutputCharacterA(h, ' ', cells, origin, &written);
        FillConsoleOutputAttribute(h, info.wAttributes, cells, origin, &written);
        SetConsoleCursorPosition(h, origin);
    }
#endif
    std::cout << "\033[2J\033[3J\033[H" << std::flush; // 3J = erase scrollback
}
bool Terminal::readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt << std::flush;
    if (!std::getline(std::cin, out)) return false;
    out = trim(out);
    return true;
}
void Terminal::pause(const std::string& text) {
    std::cout << text << std::flush;
    std::string dummy; std::getline(std::cin, dummy);
}
bool Terminal::confirm(const std::string& question) {
    std::string answer;
    if (!readLine("  " + question + " (y/n): ", answer)) return false;
    answer = lower(answer);
    return answer == "y" || answer == "yes";
}
std::string Terminal::trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
std::string Terminal::lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
