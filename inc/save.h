#ifndef SAVE_H
#define SAVE_H

#include "player.h"
#include <string>

struct SavePreview {
    bool existe = false;
    std::string nome;
    PlayerClass classe = PlayerClass::Guerreiro;
    int nivel = 1;
    int rodada = 1;
    int biomas = 0;
    int chefes = 0;
};

namespace SaveSystem {

inline constexpr const char* DefaultSavePath = "savegame.sav";

bool salvar(const Player& player, const std::string& caminho = DefaultSavePath);
bool carregar(Player& player, const std::string& caminho = DefaultSavePath);
SavePreview lerResumo(const std::string& caminho = DefaultSavePath);
bool existeSave(const std::string& caminho = DefaultSavePath);

} // namespace SaveSystem

#endif
