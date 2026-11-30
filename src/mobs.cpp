#include "../inc/mobs.h"

#include <algorithm>
#include <utility>

Mob::Mob(std::string nome, int vida, int dano, int recompensaPontos, int recompensaXp, bool isBoss)
    : nome(std::move(nome)),
      vidaAtual(vida),
      vidaMax(vida),
      dano(dano),
      recompensaPontos(recompensaPontos),
      recompensaXp(recompensaXp),
      isBoss(isBoss) {}

bool Mob::estaVivo() const {
    return vidaAtual > 0;
}

void Mob::receberDano(int quantidade) {
    vidaAtual = std::max(0, vidaAtual - std::max(0, quantidade));
}
