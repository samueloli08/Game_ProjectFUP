#include "../inc/ui.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <iostream>
#include <random>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace UI {

namespace {

std::mt19937& rng() {
    static std::mt19937 engine = []() {
        std::random_device rd;
        auto now = static_cast<unsigned int>(
            std::chrono::high_resolution_clock::now().time_since_epoch().count()
        );
        std::seed_seq seq{rd(), now, rd()};
        return std::mt19937(seq);
    }();
    return engine;
}

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

// Calcula a largura visual aproximada ignorando códigos ANSI e bytes de continuação UTF-8
int visibleLength(const std::string& str) {
    int len = 0;
    bool inEscape = false;
    for (std::size_t i = 0; i < str.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(str[i]);
        if (inEscape) {
            if (c == 'm') {
                inEscape = false;
            }
            continue;
        }
        if (c == '\033') {
            inEscape = true;
            continue;
        }
        // Conta apenas o primeiro byte de cada codepoint UTF-8
        if ((c & 0xC0) != 0x80) {
            ++len;
        }
    }
    return len;
}

std::string repeatStr(const std::string& unit, int count) {
    std::string out;
    if (count <= 0) return out;
    out.reserve(unit.size() * static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        out += unit;
    }
    return out;
}

} // namespace

void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

void clearScreen() {
    std::cout << "\033[2J\033[H" << std::flush;
}

void pause(const std::string& message) {
    std::cout << "\n" << Color::Dim << "» " << message << Color::Reset << std::flush;
    std::string dummy;
    std::getline(std::cin, dummy);
}

int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << Color::BrightWhite << prompt << Color::Reset << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return minVal;
        }
        line = trim(line);
        if (line.empty()) {
            printWarning("Digite um número entre " + std::to_string(minVal) + " e " + std::to_string(maxVal) + ".");
            continue;
        }
        try {
            std::size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos != line.size()) {
                printWarning("Entrada inválida. Digite apenas números.");
                continue;
            }
            if (value < minVal || value > maxVal) {
                printWarning("Escolha uma opção entre " + std::to_string(minVal) + " e " + std::to_string(maxVal) + ".");
                continue;
            }
            return value;
        } catch (...) {
            printWarning("Entrada inválida. Digite um número válido.");
        }
    }
}

std::string readNonEmptyLine(const std::string& prompt, std::size_t maxLen) {
    while (true) {
        std::cout << Color::BrightWhite << prompt << Color::Reset << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return "Aventureiro";
        }
        line = trim(line);
        if (line.empty()) {
            printWarning("O texto não pode ficar vazio.");
            continue;
        }
        if (line.size() > maxLen) {
            printWarning("Texto muito longo (máximo de " + std::to_string(maxLen) + " caracteres).");
            continue;
        }
        // Evita separadores usados no arquivo de save
        if (line.find('|') != std::string::npos || line.find('=') != std::string::npos) {
            printWarning("Evite usar os caracteres '|' ou '=' no nome.");
            continue;
        }
        return line;
    }
}

bool readYesNo(const std::string& prompt) {
    while (true) {
        std::cout << Color::BrightWhite << prompt << " (s/n): " << Color::Reset << std::flush;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        line = trim(line);
        std::transform(line.begin(), line.end(), line.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        if (line == "s" || line == "sim" || line == "y" || line == "yes") {
            return true;
        }
        if (line == "n" || line == "nao" || line == "não" || line == "no") {
            return false;
        }
        printWarning("Responda com 's' (sim) ou 'n' (não).");
    }
}

void printBanner(const std::string& title, const std::string& subtitle) {
    constexpr int innerWidth = 58;
    std::cout << Color::BrightYellow << Color::Bold;
    std::cout << "╔" << repeatStr("═", innerWidth) << "╗\n";

    int titleLen = visibleLength(title);
    int leftPad = std::max(0, (innerWidth - titleLen) / 2);
    int rightPad = std::max(0, innerWidth - titleLen - leftPad);
    std::cout << "║" << std::string(static_cast<std::size_t>(leftPad), ' ')
              << title
              << std::string(static_cast<std::size_t>(rightPad), ' ') << "║\n";

    if (!subtitle.empty()) {
        int subLen = visibleLength(subtitle);
        int sLeft = std::max(0, (innerWidth - subLen) / 2);
        int sRight = std::max(0, innerWidth - subLen - sLeft);
        std::cout << "║" << Color::Reset << Color::Cyan
                  << std::string(static_cast<std::size_t>(sLeft), ' ')
                  << subtitle
                  << std::string(static_cast<std::size_t>(sRight), ' ')
                  << Color::BrightYellow << Color::Bold << "║\n";
    }

    std::cout << "╚" << repeatStr("═", innerWidth) << "╝" << Color::Reset << "\n";
}

void printSectionHeader(const std::string& title, const char* color) {
    std::cout << "\n" << color << Color::Bold << "━━━ " << title << " ━━━" << Color::Reset << "\n";
}

void printDivider(int width, const char* color) {
    std::cout << color << repeatStr("─", width) << Color::Reset << "\n";
}

void printBox(const std::string& title, const std::vector<std::string>& lines, const char* borderColor) {
    int maxLen = visibleLength(title) + 2;
    for (const auto& line : lines) {
        maxLen = std::max(maxLen, visibleLength(line));
    }
    int innerWidth = std::max(54, maxLen + 2);

    int titleVisual = visibleLength(title);
    int rightDash = std::max(1, innerWidth - titleVisual - 3);

    std::cout << borderColor << "┌─ " << Color::Bold << title << Color::Reset << borderColor
              << " " << repeatStr("─", rightDash) << "┐" << Color::Reset << "\n";

    for (const auto& line : lines) {
        int pad = std::max(0, innerWidth - 1 - visibleLength(line));
        std::cout << borderColor << "│ " << Color::Reset << line
                  << std::string(static_cast<std::size_t>(pad), ' ')
                  << borderColor << "│" << Color::Reset << "\n";
    }

    std::cout << borderColor << "└" << repeatStr("─", innerWidth) << "┘" << Color::Reset << "\n";
}

void printSuccess(const std::string& msg) {
    std::cout << Color::BrightGreen << "✔ " << msg << Color::Reset << "\n";
}

void printWarning(const std::string& msg) {
    std::cout << Color::BrightYellow << "⚠ " << msg << Color::Reset << "\n";
}

void printError(const std::string& msg) {
    std::cout << Color::BrightRed << "✖ " << msg << Color::Reset << "\n";
}

void printInfo(const std::string& msg) {
    std::cout << Color::BrightCyan << "ℹ " << msg << Color::Reset << "\n";
}

const char* hpColor(int current, int maximum) {
    if (maximum <= 0) return Color::BrightRed;
    double ratio = static_cast<double>(current) / static_cast<double>(maximum);
    if (ratio > 0.60) return Color::BrightGreen;
    if (ratio > 0.30) return Color::BrightYellow;
    return Color::BrightRed;
}

std::string progressBar(int current, int maximum, int width, const char* fillColor) {
    int clampedCurrent = std::clamp(current, 0, std::max(1, maximum));
    int clampedMax = std::max(1, maximum);
    int filled = (clampedCurrent * width) / clampedMax;
    if (clampedCurrent > 0 && filled == 0) {
        filled = 1;
    }
    int empty = width - filled;
    const char* color = fillColor ? fillColor : hpColor(clampedCurrent, clampedMax);

    std::ostringstream oss;
    oss << "[" << color << repeatStr("█", filled) << Color::Dim << repeatStr("░", empty) << Color::Reset << "]";
    return oss.str();
}

int randomInt(int minVal, int maxVal) {
    if (minVal > maxVal) std::swap(minVal, maxVal);
    std::uniform_int_distribution<int> dist(minVal, maxVal);
    return dist(rng());
}

bool rollChance(int percent) {
    int clamped = std::clamp(percent, 0, 100);
    return randomInt(1, 100) <= clamped;
}

} // namespace UI
