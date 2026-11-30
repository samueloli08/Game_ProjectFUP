#ifndef UI_H
#define UI_H

#include <string>
#include <vector>

namespace UI {

// Códigos ANSI de cor e estilo
namespace Color {
    inline constexpr const char* Reset       = "\033[0m";
    inline constexpr const char* Bold        = "\033[1m";
    inline constexpr const char* Dim         = "\033[2m";

    inline constexpr const char* Red         = "\033[31m";
    inline constexpr const char* Green       = "\033[32m";
    inline constexpr const char* Yellow      = "\033[33m";
    inline constexpr const char* Blue        = "\033[34m";
    inline constexpr const char* Magenta     = "\033[35m";
    inline constexpr const char* Cyan        = "\033[36m";
    inline constexpr const char* White       = "\033[37m";

    inline constexpr const char* BrightRed     = "\033[91m";
    inline constexpr const char* BrightGreen   = "\033[92m";
    inline constexpr const char* BrightYellow  = "\033[93m";
    inline constexpr const char* BrightBlue    = "\033[94m";
    inline constexpr const char* BrightMagenta = "\033[95m";
    inline constexpr const char* BrightCyan    = "\033[96m";
    inline constexpr const char* BrightWhite   = "\033[97m";
}

// Configura UTF-8 e suporte a cores ANSI no terminal (Windows/POSIX)
void initConsole();

// Limpa a tela do terminal
void clearScreen();

// Pausa limpa aguardando Enter (sem problemas de buffer)
void pause(const std::string& message = "Pressione Enter para continuar...");

// Leituras seguras de entrada (imunes a letras/EOF/buffer sujo)
int readInt(const std::string& prompt, int minVal, int maxVal);
std::string readNonEmptyLine(const std::string& prompt, std::size_t maxLen = 32);
bool readYesNo(const std::string& prompt);

// Elementos visuais
void printBanner(const std::string& title, const std::string& subtitle = "");
void printSectionHeader(const std::string& title, const char* color = Color::BrightCyan);
void printDivider(int width = 60, const char* color = Color::Dim);
void printBox(const std::string& title, const std::vector<std::string>& lines, const char* borderColor = Color::Cyan);

// Mensagens semânticas
void printSuccess(const std::string& msg);
void printWarning(const std::string& msg);
void printError(const std::string& msg);
void printInfo(const std::string& msg);

// Barra visual de progresso (ex: HP, Energia, XP)
std::string progressBar(int current, int maximum, int width = 20, const char* fillColor = nullptr);

// Cor automática para barra de vida conforme percentual
const char* hpColor(int current, int maximum);

// Gerador aleatório moderno compartilhado
int randomInt(int minVal, int maxVal);
bool rollChance(int percent);

} // namespace UI

#endif
