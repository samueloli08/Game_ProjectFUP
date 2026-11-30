#include "../inc/combat.h"
#include "../inc/ui.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <vector>

namespace Combat {

namespace {

void exibirArena(const Player& player, const Mob& inimigo, const Bioma& bioma, bool inimigoAtordoado) {
    using namespace UI;

    std::string titulo = "COMBATE — " + bioma.nome;
    std::vector<std::string> linhas;

    // Linha do inimigo
    {
        std::ostringstream oss;
        if (inimigo.isBoss) {
            oss << Color::BrightYellow << Color::Bold << "[★ CHEFE] " << inimigo.nome << Color::Reset;
        } else {
            oss << Color::BrightRed << Color::Bold << inimigo.nome << Color::Reset;
        }
        oss << "   ATK: " << Color::BrightRed << inimigo.dano << Color::Reset;
        if (inimigoAtordoado) {
            oss << "  " << Color::BrightYellow << "(Atordoado: -35% ATK)" << Color::Reset;
        }
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "HP Inimigo: " << progressBar(inimigo.vidaAtual, inimigo.vidaMax, 20) << " "
            << hpColor(inimigo.vidaAtual, inimigo.vidaMax)
            << inimigo.vidaAtual << "/" << inimigo.vidaMax << Color::Reset;
        linhas.push_back(oss.str());
    }

    linhas.push_back(std::string(Color::Dim) + "────────────────────────────────────────────────────" + Color::Reset);

    // Linha do jogador
    int maxHp = player.vidaMaximaEfetiva();
    {
        std::ostringstream oss;
        oss << Color::BrightCyan << Color::Bold << player.nome << Color::Reset
            << " (" << nomeDaClasse(player.classe) << " Nv." << player.nivel << ")"
            << "   ATK: " << player.poder << "  DEF: " << player.defesa;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "Seu HP:     " << progressBar(player.vida, maxHp, 20) << " "
            << hpColor(player.vida, maxHp) << player.vida << "/" << maxHp << Color::Reset;
        linhas.push_back(oss.str());
    }
    {
        std::ostringstream oss;
        oss << "Energia:    " << progressBar(player.energia, player.energiaMax, 12, Color::BrightCyan)
            << " " << Color::BrightCyan << player.energia << "/" << player.energiaMax << Color::Reset
            << "   │   Poções: " << Color::BrightGreen << player.pocoes << Color::Reset;
        linhas.push_back(oss.str());
    }

    printBox(titulo, linhas, inimigo.isBoss ? Color::BrightYellow : Color::BrightRed);
}

int variarDano(int base) {
    int delta = std::max(1, base / 5);
    return std::max(1, base + UI::randomInt(-delta, delta));
}

} // namespace

CombatOutcome executar(Player& player, Mob inimigo, const Bioma& bioma) {
    using namespace UI;

    clearScreen();
    if (inimigo.isBoss) {
        printBanner("ENCONTRO LENDÁRIO!", "O Chefe de " + bioma.nome + " bloqueia seu caminho!");
    } else {
        printSectionHeader("ENCONTRO EM " + bioma.nome, Color::BrightRed);
    }

    std::cout << "\n";
    if (inimigo.isBoss) {
        std::cout << Color::BrightYellow << Color::Bold << "👑 " << inimigo.nome
                  << " (CHEFE)" << Color::Reset << " surgiu com "
                  << Color::BrightRed << inimigo.vidaMax << " HP" << Color::Reset
                  << " e " << Color::BrightRed << inimigo.dano << " de Dano" << Color::Reset << "!\n";
    } else {
        std::cout << Color::BrightRed << Color::Bold << inimigo.nome << Color::Reset
                  << " apareceu! (" << inimigo.vidaMax << " HP │ " << inimigo.dano << " Dano)\n";
    }

    std::cout << "\n  1. " << Color::BrightRed << "Batalhar!" << Color::Reset << "\n"
              << "  2. " << Color::Yellow << "Recuar antes do combate" << Color::Reset << "\n\n";

    int inicio = readInt("Escolha sua ação: ", 1, 2);
    if (inicio == 2) {
        printInfo("Você recuou silenciosamente pelas sombras de " + bioma.nome + ".");
        pause();
        return CombatOutcome::Fuga;
    }

    bool inimigoAtordoado = false;
    int turno = 1;

    while (player.estaVivo() && inimigo.estaVivo()) {
        std::cout << "\n";
        exibirArena(player, inimigo, bioma, inimigoAtordoado);

        bool defendendo = false;
        bool turnoConsumido = false;

        while (!turnoConsumido) {
            std::cout << "\n" << Color::Bold << "Turno " << turno << " — Escolha sua ação:" << Color::Reset << "\n";
            std::cout << "  1. Atacar " << Color::Dim << "(+1 Energia | Crit: "
                      << player.chanceCriticoTotal() << "%)" << Color::Reset << "\n";

            std::cout << "  2. " << (player.energia >= 2 ? Color::BrightMagenta : Color::Dim)
                      << player.nomeHabilidadeEspecial() << Color::Reset
                      << Color::Dim << " (Custo: 2 Energia | Bônus Equip: +"
                      << player.poderEspecialEquipamentos() << ")" << Color::Reset << "\n";

            int ganhoDefesa = (player.classe == PlayerClass::Mago) ? 2 : 1;
            std::cout << "  3. Defender " << Color::Dim << "(-50% dano recebido, +"
                      << ganhoDefesa << " Energia, +2 HP)" << Color::Reset << "\n";

            std::cout << "  4. Usar Poção " << Color::Dim << "(" << player.pocoes << " disponível)" << Color::Reset << "\n";
            std::cout << "  5. Tentar Fugir\n\n";

            int escolha = readInt("Ação (1-5): ", 1, 5);
            std::cout << "\n";

            if (escolha == 1) {
                // Ataque normal com chance de crítico real (mesmo sem equipamentos!)
                int dano = variarDano(player.poder);
                bool critico = rollChance(player.chanceCriticoTotal());
                if (critico) {
                    double mult = (player.classe == PlayerClass::Arqueiro) ? 1.8 : 1.6;
                    int bonusEquip = player.poderEspecialEquipamentos() / 2;
                    dano = static_cast<int>(std::round(dano * mult)) + bonusEquip;
                    inimigo.receberDano(dano);
                    std::cout << Color::BrightYellow << Color::Bold << "★ CRÍTICO! " << Color::Reset
                              << "Você acertou um golpe devastador causando "
                              << Color::BrightYellow << dano << " de dano" << Color::Reset << "!\n";
                } else {
                    inimigo.receberDano(dano);
                    std::cout << Color::BrightWhite << "⚔ Você atacou " << inimigo.nome
                              << " causando " << Color::BrightGreen << dano << " de dano" << Color::Reset << "!\n";
                }
                player.restaurarEnergia(1);
                turnoConsumido = true;
            }
            else if (escolha == 2) {
                if (!player.gastarEnergia(2)) {
                    printWarning("Energia insuficiente! Você precisa de 2 de Energia (atual: "
                                 + std::to_string(player.energia) + ").");
                    continue;
                }

                int equipBonus = player.poderEspecialEquipamentos();
                if (player.classe == PlayerClass::Guerreiro) {
                    int dano = static_cast<int>(std::round(variarDano(player.poder) * 1.7)) + equipBonus;
                    inimigo.receberDano(dano);
                    inimigoAtordoado = true;
                    std::cout << Color::BrightMagenta << Color::Bold << "💥 GOLPE ESMAGADOR! " << Color::Reset
                              << "Você desferiu " << Color::BrightYellow << dano << " de dano" << Color::Reset
                              << " e atordoou " << inimigo.nome << "!\n";
                }
                else if (player.classe == PlayerClass::Mago) {
                    int dano = static_cast<int>(std::round(variarDano(player.poder) * 1.9 + equipBonus * 1.25));
                    bool critico = rollChance(std::min(85, player.chanceCriticoTotal() + 15));
                    if (critico) {
                        dano = static_cast<int>(std::round(dano * 1.4));
                    }
                    inimigo.receberDano(dano);
                    std::cout << Color::BrightMagenta << Color::Bold << "✨ EXPLOSÃO ARCANA"
                              << (critico ? " CRÍTICA! " : "! ") << Color::Reset
                              << "Energia pura atingiu " << inimigo.nome << " por "
                              << Color::BrightYellow << dano << " de dano" << Color::Reset << "!\n";
                }
                else {
                    // Arqueiro: Chuva de Flechas (2 disparos independentes)
                    int danoTotal = 0;
                    int crits = 0;
                    for (int flecha = 0; flecha < 2; ++flecha) {
                        int d = static_cast<int>(std::round(variarDano(player.poder) * 0.9)) + (equipBonus + 1) / 2;
                        if (rollChance(player.chanceCriticoTotal())) {
                            d = static_cast<int>(std::round(d * 1.65));
                            ++crits;
                        }
                        danoTotal += d;
                    }
                    inimigo.receberDano(danoTotal);
                    std::cout << Color::BrightMagenta << Color::Bold << "🏹 CHUVA DE FLECHAS! " << Color::Reset
                              << "Dois disparos certeiros"
                              << (crits > 0 ? " (" + std::to_string(crits) + " crítico" + (crits > 1 ? "s" : "") + ")" : "")
                              << " causaram " << Color::BrightYellow << danoTotal << " de dano" << Color::Reset << "!\n";
                }
                turnoConsumido = true;
            }
            else if (escolha == 3) {
                defendendo = true;
                player.restaurarEnergia(ganhoDefesa);
                player.curar(2);
                std::cout << Color::BrightCyan << "🛡 Você ergueu sua guarda! " << Color::Reset
                          << "Dano recebido reduzido pela metade, +" << ganhoDefesa
                          << " Energia e +2 HP.\n";
                turnoConsumido = true;
            }
            else if (escolha == 4) {
                int curado = 0;
                if (!player.usarPocao(curado)) {
                    printWarning("Você não tem poções de cura!");
                    continue;
                }
                printSuccess("Você bebeu uma Poção de Cura e recuperou +" + std::to_string(curado) + " HP!");
                turnoConsumido = true;
            }
            else if (escolha == 5) {
                int chanceFuga = 60 + (player.classe == PlayerClass::Arqueiro ? 15 : 0) - (inimigo.isBoss ? 20 : 0);
                if (rollChance(chanceFuga)) {
                    printInfo("Você escapou com sucesso de " + inimigo.nome + "!");
                    pause();
                    return CombatOutcome::Fuga;
                } else {
                    printWarning("A fuga falhou! " + inimigo.nome + " fechou sua saída!");
                    turnoConsumido = true;
                }
            }
        }

        // Verifica vitória antes do contra-ataque do inimigo
        if (!inimigo.estaVivo()) {
            break;
        }

        // Turno do inimigo
        if (rollChance(player.chanceEsquiva)) {
            std::cout << Color::BrightGreen << "💨 ESQUIVA! " << Color::Reset
                      << "Você desviou com agilidade do ataque de " << inimigo.nome << "!\n";
            inimigoAtordoado = false;
        } else {
            int danoBruto = variarDano(inimigo.dano);
            bool golpeForte = inimigo.isBoss && rollChance(25);
            if (golpeForte) {
                danoBruto = static_cast<int>(std::round(danoBruto * 1.25));
            }
            if (inimigoAtordoado) {
                danoBruto = std::max(1, static_cast<int>(std::round(danoBruto * 0.65)));
                inimigoAtordoado = false;
            }

            int danoFinal = player.receberDano(danoBruto, defendendo);
            if (golpeForte) {
                std::cout << Color::BrightRed << Color::Bold << "🔥 GOLPE FURIOSO! " << Color::Reset;
            } else {
                std::cout << Color::Red << "⚡ Contra-ataque! " << Color::Reset;
            }
            std::cout << inimigo.nome << " causou " << Color::BrightRed << danoFinal
                      << " de dano" << Color::Reset << "! (Seu HP: "
                      << hpColor(player.vida, player.vidaMaximaEfetiva())
                      << player.vida << "/" << player.vidaMaximaEfetiva() << Color::Reset << ")\n";
        }

        ++turno;
    }

    // Resultado final do combate
    std::cout << "\n";
    if (!player.estaVivo()) {
        printError("Você sofreu um golpe fatal nas mãos de " + inimigo.nome + "...");
        pause("Pressione Enter para ver o resumo da sua jornada...");
        return CombatOutcome::Derrota;
    }

    // Vitória!
    ++player.inimigosDerrotados;
    player.pontos += inimigo.recompensaPontos;

    printBanner(
        inimigo.isBoss ? "CHEFE DERROTADO!" : "VITÓRIA EM COMBATE!",
        inimigo.nome + " foi derrotado!"
    );

    printSuccess("Recompensas: +" + std::to_string(inimigo.recompensaPontos) + " Pontos de Compra  │  +"
                 + std::to_string(inimigo.recompensaXp) + " XP");

    if (inimigo.isBoss) {
        bool primeiraVez = !player.derrotouChefe(bioma.id);
        player.registrarChefeDerrotado(bioma.id);
        if (primeiraVez) {
            ++player.pocoes;
            printSuccess("Conquista de Bioma! Você dominou " + bioma.nome + " e encontrou +1 Poção de Cura!");
        }
    } else if (rollChance(22)) {
        ++player.pocoes;
        printSuccess("Saque extra! " + inimigo.nome + " deixou cair +1 Poção de Cura!");
    }

    int niveisGanhos = 0;
    if (player.ganharXp(inimigo.recompensaXp, niveisGanhos)) {
        std::cout << "\n" << Color::BrightYellow << Color::Bold
                  << "⬆ LEVEL UP! Você alcançou o Nível " << player.nivel << "!"
                  << Color::Reset << "\n";
        printInfo("Atributos aumentados: +" + std::to_string(niveisGanhos * 4) + " HP Máx, +"
                  + std::to_string(niveisGanhos) + " Poder, Energia restaurada!");
    }

    pause();
    return CombatOutcome::Vitoria;
}

} // namespace Combat
