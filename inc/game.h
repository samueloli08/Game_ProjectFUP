#ifndef GAME_H
#define GAME_H

#include "player.h"

class Game {
public:
    void run();

private:
    Player player_;
    bool jogando_ = false;
    bool trofeuConquistaExibido_ = false;

    void exibirMenuInicial();
    void criarNovoPersonagem();
    void loopPrincipal();

    void faseDescanso();
    void faseDados();
    void fasePreparacao();
    bool faseExploracao();

    void acaoEvoluirPoder();
    void acaoDescobrirBioma();
    void acaoEquipamento();
    void acaoComprarPocao();
    void exibirResumoFinal(bool vitoriaTotal) const;
};

#endif
