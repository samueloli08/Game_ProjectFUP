#ifndef MOBS_H
#define MOBS_H

#include <string>

class Mob {
public:
    std::string nome;
    int vidaAtual;
    int vidaMax;
    int dano;
    int recompensaPontos;
    int recompensaXp;
    bool isBoss;

    Mob() = default;
    Mob(std::string nome, int vida, int dano, int recompensaPontos, int recompensaXp, bool isBoss = false);

    bool estaVivo() const;
    void receberDano(int quantidade);
};

#endif
