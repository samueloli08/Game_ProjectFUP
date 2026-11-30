#include "../inc/player.h"
#include "../inc/biomas.h"
#include "../inc/ui.h"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <utility>

Player::Player(std::string nome, PlayerClass classe)
    : nome(std::move(nome)), classe(classe) {
    switch (classe) {
        case PlayerClass::Guerreiro:
            vidaMax = 32;
            vida = 32;
            poder = 3;
            defesa = 2;
            chanceCriticoBase = 12;
            chanceEsquiva = 5;
            energiaMax = 3;
            energia = 3;
            break;

        case PlayerClass::Mago:
            vidaMax = 24;
            vida = 24;
            poder = 4;
            defesa = 1;
            chanceCriticoBase = 15;
            chanceEsquiva = 6;
            energiaMax = 4;
            energia = 4;
            break;

        case PlayerClass::Arqueiro:
            vidaMax = 27;
            vida = 27;
            poder = 3;
            defesa = 1;
            chanceCriticoBase = 28;
            chanceEsquiva = 16;
            energiaMax = 3;
            energia = 3;
            break;
    }
}

bool Player::estaVivo() const {
    return vida > 0;
}

int Player::poderEspecialEquipamentos() const {
    int total = 0;
    for (const auto& eq : equipamentos) {
        total += eq.poderTotal();
    }
    return total;
}

int Player::chanceCriticoTotal() const {
    int total = chanceCriticoBase;
    for (const auto& eq : equipamentos) {
        total += eq.bonusCritico;
    }
    return std::min(75, total);
}

int Player::bonusVidaEquipamentos() const {
    int total = 0;
    for (const auto& eq : equipamentos) {
        total += eq.bonusVida;
    }
    return total;
}

int Player::vidaMaximaEfetiva() const {
    return vidaMax + bonusVidaEquipamentos();
}

int Player::danoBaseEstimado() const {
    return poder;
}

std::string Player::nomeHabilidadeEspecial() const {
    switch (classe) {
        case PlayerClass::Guerreiro: return "Golpe Esmagador";
        case PlayerClass::Mago:      return "Explosão Arcana";
        case PlayerClass::Arqueiro:  return "Chuva de Flechas";
    }
    return "Ataque Especial";
}

std::string Player::descricaoPassiva() const {
    switch (classe) {
        case PlayerClass::Guerreiro:
            return "Pele de Ferro (+Defesa e Especial atordoa o inimigo)";
        case PlayerClass::Mago:
            return "Fluxo Arcano (+Energia ao defender e Especial +25% amplificado)";
        case PlayerClass::Arqueiro:
            return "Olho de Águia (Críticos letais 1.8x e 16% de Esquiva)";
    }
    return "";
}

bool Player::possuiBioma(int biomaId) const {
    return std::find(biomasDescobertos.begin(), biomasDescobertos.end(), biomaId) != biomasDescobertos.end();
}

bool Player::derrotouChefe(int biomaId) const {
    return std::find(chefesDerrotados.begin(), chefesDerrotados.end(), biomaId) != chefesDerrotados.end();
}

bool Player::possuiTodosBiomas() const {
    return biomasDescobertos.size() >= todosOsBiomas().size();
}

bool Player::derrotouTodosChefes() const {
    return chefesDerrotados.size() >= todosOsBiomas().size();
}

void Player::curar(int quantidade) {
    if (quantidade <= 0) return;
    vida = std::min(vidaMaximaEfetiva(), vida + quantidade);
}

int Player::receberDano(int danoBruto, bool defendendo) {
    int dano = std::max(1, danoBruto - defesa);
    if (defendendo) {
        dano = std::max(1, dano / 2);
    }
    vida = std::max(0, vida - dano);
    return dano;
}

void Player::restaurarEnergia(int quantidade) {
    if (quantidade <= 0) return;
    energia = std::min(energiaMax, energia + quantidade);
}

bool Player::gastarEnergia(int quantidade) {
    if (energia < quantidade) return false;
    energia -= quantidade;
    return true;
}

bool Player::usarPocao(int& curaRealizada) {
    if (pocoes <= 0) return false;
    int maxHp = vidaMaximaEfetiva();
    int curaAlvo = std::max(8, maxHp / 2);
    int vidaAntes = vida;
    curar(curaAlvo);
    curaRealizada = vida - vidaAntes;
    --pocoes;
    return true;
}

bool Player::ganharXp(int quantidade, int& niveisGanhos) {
    niveisGanhos = 0;
    if (quantidade <= 0) return false;

    xp += quantidade;
    while (xp >= xpProximoNivel) {
        xp -= xpProximoNivel;
        ++nivel;
        ++niveisGanhos;
        xpProximoNivel = 25 + (nivel - 1) * 15;

        vidaMax += 4;
        poder += 1;
        if (nivel % 2 == 0) {
            defesa += 1;
        }
        curar(6);
        restaurarEnergia(energiaMax);
    }
    return niveisGanhos > 0;
}

void Player::adicionarBioma(int biomaId) {
    if (!possuiBioma(biomaId)) {
        biomasDescobertos.push_back(biomaId);
    }
}

void Player::registrarChefeDerrotado(int biomaId) {
    if (!derrotouChefe(biomaId)) {
        chefesDerrotados.push_back(biomaId);
    }
}

std::pair<std::size_t, bool> Player::adquirirOuAprimorarEquipamento() {
    const auto& catalogo = catalogoEquipamentos(classe);

    // Procura equipamentos da classe ainda não obtidos
    std::vector<Equip> faltantes;
    for (const auto& item : catalogo) {
        bool jaTem = std::any_of(equipamentos.begin(), equipamentos.end(), [&](const Equip& e) {
            return e.nome == item.nome;
        });
        if (!jaTem) {
            faltantes.push_back(item);
        }
    }

    if (!faltantes.empty()) {
        int idx = UI::randomInt(0, static_cast<int>(faltantes.size()) - 1);
        Equip novo = faltantes[static_cast<std::size_t>(idx)];
        equipamentos.push_back(novo);
        if (novo.bonusVida > 0) {
            curar(novo.bonusVida);
        }
        return {equipamentos.size() - 1, true};
    }

    // Todos já obtidos: aprimora um dos de menor nível para evoluir de forma equilibrada
    int menorNivel = equipamentos[0].nivel;
    for (const auto& e : equipamentos) {
        menorNivel = std::min(menorNivel, e.nivel);
    }
    std::vector<std::size_t> candidatos;
    for (std::size_t i = 0; i < equipamentos.size(); ++i) {
        if (equipamentos[i].nivel == menorNivel) {
            candidatos.push_back(i);
        }
    }
    int pick = UI::randomInt(0, static_cast<int>(candidatos.size()) - 1);
    std::size_t idxEscolhido = candidatos[static_cast<std::size_t>(pick)];
    equipamentos[idxEscolhido].aprimorar();
    return {idxEscolhido, false};
}

void Player::exibirStatus() const {
    using namespace UI;

    int maxHp = vidaMaximaEfetiva();
    std::vector<std::string> linhas;

    {
        std::ostringstream oss;
        oss << Color::Bold << nome << Color::Reset << "  │  "
            << Color::BrightCyan << nomeDaClasse(classe) << Color::Reset
            << "  │  " << Color::BrightYellow << "Nível " << nivel << Color::Reset
            << "  │  Rodada " << rodada;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "HP:      " << progressBar(vida, maxHp, 18) << " "
            << hpColor(vida, maxHp) << vida << "/" << maxHp << Color::Reset;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "Energia: " << progressBar(energia, energiaMax, 18, Color::BrightCyan) << " "
            << Color::BrightCyan << energia << "/" << energiaMax << Color::Reset;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "XP:      " << progressBar(xp, xpProximoNivel, 18, Color::BrightMagenta) << " "
            << Color::BrightMagenta << xp << "/" << xpProximoNivel << Color::Reset;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "Poder: " << Color::BrightRed << poder << Color::Reset
            << "  │  Defesa: " << Color::BrightBlue << defesa << Color::Reset
            << "  │  Crítico: " << Color::BrightYellow << chanceCriticoTotal() << "%" << Color::Reset
            << "  │  Esquiva: " << Color::BrightGreen << chanceEsquiva << "%" << Color::Reset;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "Pontos: " << Color::BrightYellow << pontos << Color::Reset
            << "  │  Poções: " << Color::BrightGreen << pocoes << Color::Reset
            << "  │  Bônus Esp.: " << Color::BrightMagenta << "+" << poderEspecialEquipamentos() << Color::Reset;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << Color::Dim << "Passiva: " << descricaoPassiva() << Color::Reset;
        linhas.push_back(oss.str());
    }

    printBox("FICHA DO HERÓI", linhas, Color::BrightCyan);

    // Equipamentos
    std::cout << "\n" << Color::BrightMagenta << Color::Bold << "⚔ Equipamentos ("
              << equipamentos.size() << "/" << catalogoEquipamentos(classe).size() << "):"
              << Color::Reset << "\n";
    if (equipamentos.empty()) {
        std::cout << Color::Dim << "   • Nenhum equipamento ainda.\n" << Color::Reset;
    } else {
        for (const auto& eq : equipamentos) {
            std::cout << "   • " << eq.resumo() << "\n";
        }
    }

    // Biomas
    std::cout << "\n" << Color::BrightGreen << Color::Bold << "🗺 Biomas Descobertos ("
              << biomasDescobertos.size() << "/" << todosOsBiomas().size() << ")  "
              << Color::BrightYellow << "👑 Chefes: " << chefesDerrotados.size()
              << "/" << todosOsBiomas().size() << Color::Reset << "\n";
    if (biomasDescobertos.empty()) {
        std::cout << Color::Dim << "   • Nenhum bioma descoberto ainda.\n" << Color::Reset;
    } else {
        for (int id : biomasDescobertos) {
            if (const Bioma* b = obterBiomaPorId(id)) {
                std::cout << "   • " << b->nome << " " << Color::Yellow
                          << estrelasDificuldade(b->dificuldade) << Color::Reset;
                if (derrotouChefe(b->id)) {
                    std::cout << " " << Color::BrightGreen << "[✓ Chefe Derrotado]" << Color::Reset;
                } else {
                    std::cout << " " << Color::Dim << "[Chefe: " << b->chefe.nome << "]" << Color::Reset;
                }
                std::cout << "\n";
            }
        }
    }
}
