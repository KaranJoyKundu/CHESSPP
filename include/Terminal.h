#pragma once
#include <string>

// Small console helper: setup, full-screen clear, and line input.
class Terminal {
public:
    static void init();                       // UTF-8 + ANSI colour support on Windows
    static void clear();                      // wipes screen AND scrollback so old commands vanish
    static bool readLine(const std::string& prompt, std::string& out); // false on end of input
    static void pause(const std::string& text = "  Press Enter to continue...");
    static bool confirm(const std::string& question);                  // y / n
    static std::string trim(const std::string& s);
    static std::string lower(std::string s);
};
