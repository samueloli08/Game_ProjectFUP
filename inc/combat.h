#ifndef COMBAT_H
#define COMBAT_H

#include "biomas.h"
#include "mobs.h"
#include "player.h"

enum class CombatOutcome {
    Vitoria,
    Fuga,
    Derrota
};

namespace Combat {

// Executa um combate tático por turnos entre o jogador e o inimigo no bioma atual
CombatOutcome executar(Player& player, Mob inimigo, const Bioma& bioma);

} // namespace Combat

#endif
