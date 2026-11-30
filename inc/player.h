#ifndef PLAYER_H
#define PLAYER_H

#include "equips.h"
#include <string>
#include <vector>

class Player {
public:
    std::string nome;
    PlayerClass classe = PlayerClass::Guerreiro;

    // Progressão
    int rodada = 1;
    int nivel = 1;
    int xp = 0;
    int xpProximoNivel = 25;

    // Atributos de combate
    int vida = 30;
    int vidaMax = 30;
    int poder = 3;
    int defesa = 1;
    int chanceCriticoBase = 15;
    int chanceEsquiva = 5;
    int energia = 3;
    int energiaMax = 3;

    // Economia e recursos
    int pontos = 0;
    int pocoes = 2;
    int precoPoder = 5;
    int precoBioma = 4;
    int precoEquipamento = 4;
    int precoPocao = 3;

    // Estatísticas da jornada
    int inimigosDerrotados = 0;

    // Inventário e progresso no mapa
    std::vector<Equip> equipamentos;
    std::vector<int> biomasDescobertos;
    std::vector<int> chefesDerrotados;

    Player() = default;
    Player(std::string nome, PlayerClass classe);

    // Consultas derivadas
    bool estaVivo() const;
    int poderEspecialEquipamentos() const;
    int chanceCriticoTotal() const;
    int bonusVidaEquipamentos() const;
    int vidaMaximaEfetiva() const;
    int danoBaseEstimado() const;

    std::string nomeHabilidadeEspecial() const;
    std::string descricaoPassiva() const;

    // Verificações de progresso
    bool possuiBioma(int biomaId) const;
    bool derrotouChefe(int biomaId) const;
    bool possuiTodosBiomas() const;
    bool derrotouTodosChefes() const;

    // Ações sobre o personagem
    void curar(int quantidade);
    int receberDano(int danoBruto, bool defendendo);
    void restaurarEnergia(int quantidade);
    bool gastarEnergia(int quantidade);
    bool usarPocao(int& curaRealizada);

    // Evolução e recompensas
    bool ganharXp(int quantidade, int& niveisGanhos);
    void adicionarBioma(int biomaId);
    void registrarChefeDerrotado(int biomaId);

    // Adquire um novo equipamento da classe ou aprimora um existente se já tiver todos
    // Retorna par: {índice no inventário, foiNovo}
    std::pair<std::size_t, bool> adquirirOuAprimorarEquipamento();

    // Exibição formatada do status completo
    void exibirStatus() const;
};

#endif
