#include "../inc/equips.h"

#include <sstream>
#include <utility>

Equip::Equip(std::string nome, int poderBase, int bonusVida, int bonusCritico, int nivel)
    : nome(std::move(nome)),
      poderBase(poderBase),
      bonusVida(bonusVida),
      bonusCritico(bonusCritico),
      nivel(nivel < 1 ? 1 : nivel) {}

int Equip::poderTotal() const {
    return poderBase + (nivel - 1) * 2;
}

void Equip::aprimorar() {
    ++nivel;
}

std::string Equip::resumo() const {
    std::ostringstream oss;
    oss << nome << " [Nv." << nivel << "] (+" << poderTotal() << " Esp.";
    if (bonusVida > 0) {
        oss << ", +" << bonusVida << " HP";
    }
    if (bonusCritico > 0) {
        oss << ", +" << bonusCritico << "% Crit";
    }
    oss << ")";
    return oss.str();
}

const std::vector<Equip>& catalogoEquipamentos(PlayerClass classe) {
    static const std::vector<Equip> guerreiro = {
        Equip("Quebra-Cercos",         2, 2, 0),
        Equip("Couraça do Bastião",    2, 5, 0),
        Equip("Lâmina do Juramento",   4, 0, 4),
        Equip("Escudo de Ferro-Negro", 2, 6, 0),
        Equip("Manoplas de Impacto",   5, 2, 3)
    };

    static const std::vector<Equip> mago = {
        Equip("Cetro do Ápice Arcano",     3, 0, 3),
        Equip("Manto do Tecelão de Éter",  2, 4, 2),
        Equip("Grimório das Eras Perdidas", 4, 1, 4),
        Equip("Anel da Mente Aberta",      2, 2, 5),
        Equip("Tiara de Vidro Estelar",    5, 1, 4)
    };

    static const std::vector<Equip> arqueiro = {
        Equip("Arco Curvo de Vento-Célere",   3, 0, 5),
        Equip("Aljava Sem Fundo",             2, 1, 4),
        Equip("Braçadeira do Caçador",        4, 2, 4),
        Equip("Manto de Camuflagem Espectral", 2, 4, 3),
        Equip("Visor de Olho de Águia",       5, 0, 6)
    };

    switch (classe) {
        case PlayerClass::Guerreiro: return guerreiro;
        case PlayerClass::Mago:      return mago;
        case PlayerClass::Arqueiro:  return arqueiro;
    }
    return guerreiro;
}

std::string nomeDaClasse(PlayerClass classe) {
    switch (classe) {
        case PlayerClass::Guerreiro: return "Guerreiro";
        case PlayerClass::Mago:      return "Mago";
        case PlayerClass::Arqueiro:  return "Arqueiro";
    }
    return "Guerreiro";
}
