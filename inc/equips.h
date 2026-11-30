#ifndef EQUIPS_H
#define EQUIPS_H

#include <string>
#include <vector>

enum class PlayerClass {
    Guerreiro = 1,
    Mago = 2,
    Arqueiro = 3
};

class Equip {
public:
    std::string nome;
    int poderBase;
    int bonusVida;
    int bonusCritico;
    int nivel;

    Equip() = default;
    Equip(std::string nome, int poderBase, int bonusVida = 0, int bonusCritico = 0, int nivel = 1);

    // Poder efetivo considerando o nível de forja
    int poderTotal() const;

    // Aprimora o equipamento em +1 nível
    void aprimorar();

    // Descrição formatada para exibição no inventário
    std::string resumo() const;
};

// Retorna o catálogo completo de equipamentos lendários de uma classe
const std::vector<Equip>& catalogoEquipamentos(PlayerClass classe);

// Nome legível da classe
std::string nomeDaClasse(PlayerClass classe);

#endif
