#include "../inc/game.h"
#include "../inc/biomas.h"
#include "../inc/combat.h"
#include "../inc/save.h"
#include "../inc/ui.h"

#include <iostream>
#include <sstream>
#include <vector>

void Game::run() {
    UI::initConsole();
    exibirMenuInicial();
}

void Game::exibirMenuInicial() {
    using namespace UI;

    while (true) {
        clearScreen();
        printBanner("CRÔNICAS DOS BIOMAS", "RPG de Exploração e Combate Tático em C++");

        SavePreview save = SaveSystem::lerResumo();

        std::cout << "\n";
        std::cout << "  1. " << Color::BrightGreen << "Nova Aventura" << Color::Reset << "\n";
        if (save.existe) {
            std::cout << "  2. " << Color::BrightCyan << "Continuar Jogo Salvo" << Color::Reset
                      << Color::Dim << " [" << save.nome << " • " << nomeDaClasse(save.classe)
                      << " Nv." << save.nivel << " • Rodada " << save.rodada
                      << " • " << save.chefes << "/" << todosOsBiomas().size() << " Chefes]"
                      << Color::Reset << "\n";
        } else {
            std::cout << "  2. " << Color::Dim << "Continuar Jogo Salvo (nenhum save encontrado)"
                      << Color::Reset << "\n";
        }
        std::cout << "  3. " << Color::BrightYellow << "Como Jogar" << Color::Reset << "\n";
        std::cout << "  4. " << Color::Red << "Sair" << Color::Reset << "\n\n";

        int opcao = readInt("Escolha uma opção (1-4): ", 1, 4);

        if (opcao == 1) {
            criarNovoPersonagem();
            loopPrincipal();
        } else if (opcao == 2) {
            if (!save.existe) {
                printWarning("Ainda não existe nenhum jogo salvo. Inicie uma Nova Aventura!");
                pause();
                continue;
            }
            if (SaveSystem::carregar(player_)) {
                trofeuConquistaExibido_ = player_.derrotouTodosChefes();
                printSuccess("Progresso de " + player_.nome + " carregado com sucesso!");
                pause();
                loopPrincipal();
            } else {
                printError("Não foi possível ler o arquivo de save (arquivo corrompido).");
                pause();
            }
        } else if (opcao == 3) {
            clearScreen();
            printBanner("COMO JOGAR", "Guia rápido do aventureiro");
            std::cout << "\n";
            printBox("REGRAS DA JORNADA", {
                "• A cada rodada, role os dados (2d6) para ganhar Pontos de Compra.",
                "• Use seus pontos para evoluir Poder, descobrir novos Biomas,",
                "  forjar/aprimorar Equipamentos da sua classe ou comprar Poções.",
                "• A cada 2 rodadas você recebe um Descanso Estratégico gratuito.",
                "• Explore os 15 biomas, enfrente monstros e desafie os 15 Chefes!",
                "• Em combate: gerencie sua Energia para usar a Habilidade Especial.",
                "• Salve seu progresso a qualquer momento no acampamento."
            }, Color::BrightYellow);
            pause();
        } else {
            clearScreen();
            printInfo("Até a próxima aventura, herói!");
            return;
        }
    }
}

void Game::criarNovoPersonagem() {
    using namespace UI;

    clearScreen();
    printBanner("CRIAÇÃO DO HERÓI", "Forje sua identidade antes de partir");
    std::cout << "\n";

    std::string nome = readNonEmptyLine("Digite o nome do seu personagem: ", 28);

    std::cout << "\n";
    printBox("ESCOLHA SUA CLASSE", {
        std::string(Color::BrightRed) + "1. Guerreiro" + Color::Reset + " │ HP: 32 │ ATK: 3 │ DEF: 2 │ Crit: 12% │ Ene: 3",
        std::string(Color::Dim)       + "   Especial: Golpe Esmagador (alto dano + atordoa o inimigo)" + Color::Reset,
        "",
        std::string(Color::BrightCyan) + "2. Mago     " + Color::Reset + " │ HP: 24 │ ATK: 4 │ DEF: 1 │ Crit: 15% │ Ene: 4",
        std::string(Color::Dim)        + "   Especial: Explosão Arcana (dano massivo amplificado por itens)" + Color::Reset,
        "",
        std::string(Color::BrightGreen) + "3. Arqueiro " + Color::Reset + " │ HP: 27 │ ATK: 3 │ DEF: 1 │ Crit: 28% │ Ene: 3",
        std::string(Color::Dim)         + "   Especial: Chuva de Flechas (2 disparos) + 16% Esquiva natural" + Color::Reset
    }, Color::BrightCyan);

    std::cout << "\n";
    int escolha = readInt("Escolha sua classe (1-3): ", 1, 3);
    PlayerClass classe = static_cast<PlayerClass>(escolha);

    player_ = Player(nome, classe);
    player_.pontos = 2; // Bônus inicial da guilda para garantir primeira ação já na rodada 1
    trofeuConquistaExibido_ = false;

    std::cout << "\n";
    printSuccess("Bem-vindo(a), " + player_.nome + ", o(a) " + nomeDaClasse(player_.classe) + "!");
    printInfo("A guilda concedeu 2 Pontos de Compra e 2 Poções de Cura para sua partida.");
    pause("Pressione Enter para iniciar a Rodada 1...");
}

void Game::loopPrincipal() {
    jogando_ = true;

    while (jogando_ && player_.estaVivo()) {
        UI::clearScreen();
        UI::printBanner(
            "RODADA " + std::to_string(player_.rodada),
            player_.nome + " • " + nomeDaClasse(player_.classe) + " Nv." + std::to_string(player_.nivel)
        );

        // Descanso gratuito em rodadas pares (a partir da rodada 2)
        if (player_.rodada > 1 && player_.rodada % 2 == 0) {
            faseDescanso();
        }

        // Rolagem dos dados de Pontos de Compra
        faseDados();

        // Acampamento (compras, status, exploração ou encerrar rodada)
        fasePreparacao();

        // Verifica conquista de todos os 15 chefes
        if (jogando_ && player_.estaVivo() && player_.derrotouTodosChefes() && !trofeuConquistaExibido_) {
            trofeuConquistaExibido_ = true;
            exibirResumoFinal(true);
            if (!UI::readYesNo("Deseja continuar jogando no modo livre?")) {
                SaveSystem::salvar(player_);
                jogando_ = false;
            }
        }
    }

    if (!player_.estaVivo()) {
        exibirResumoFinal(false);
    }
}

void Game::faseDescanso() {
    using namespace UI;

    printSectionHeader("DESCANSO ESTRATÉGICO", Color::BrightGreen);
    std::cout << "Você descansou sob as estrelas! Escolha seu bônus de recuperação:\n\n";

    int maxHp = player_.vidaMaximaEfetiva();
    if (player_.vida < maxHp) {
        std::cout << "  1. " << Color::BrightGreen << "Recuperar Vida" << Color::Reset
                  << " (+8 HP │ Atual: " << player_.vida << "/" << maxHp << ")\n";
    } else {
        std::cout << "  1. " << Color::BrightGreen << "Fortalecer Vitalidade" << Color::Reset
                  << " (+2 HP Máximo permanente │ Atual: " << maxHp << ")\n";
    }
    std::cout << "  2. " << Color::BrightRed << "Treinar Poder" << Color::Reset
              << " (+2 Poder │ Atual: " << player_.poder << ")\n";
    std::cout << "  3. " << Color::BrightYellow << "Coletar Recursos" << Color::Reset
              << " (+5 Pontos de Compra │ Atual: " << player_.pontos << ")\n\n";

    int escolha = readInt("Escolha seu bônus (1-3): ", 1, 3);
    if (escolha == 1) {
        if (player_.vida < maxHp) {
            player_.curar(8);
            printSuccess("Você recuperou vigor! HP atual: " + std::to_string(player_.vida) + "/" + std::to_string(maxHp));
        } else {
            player_.vidaMax += 2;
            player_.curar(2);
            printSuccess("Sua vitalidade cresceu! Novo HP Máximo: " + std::to_string(player_.vidaMaximaEfetiva()));
        }
    } else if (escolha == 2) {
        player_.poder += 2;
        printSuccess("Treinamento intenso! Novo Poder: " + std::to_string(player_.poder));
    } else {
        player_.pontos += 5;
        printSuccess("Suprimentos reunidos! Pontos de Compra: " + std::to_string(player_.pontos));
    }
    player_.restaurarEnergia(player_.energiaMax);
}

void Game::faseDados() {
    using namespace UI;

    printSectionHeader("DADOS DA FORTUNA", Color::BrightYellow);
    int d1 = randomInt(1, 6);
    int d2 = randomInt(1, 6);
    int total = d1 + d2;
    player_.pontos += total;

    std::cout << "🎲 Você rolou " << Color::BrightYellow << Color::Bold
              << "[" << d1 << "] + [" << d2 << "] = +" << total << " Pontos de Compra!"
              << Color::Reset;
    if (d1 == d2) {
        int bonus = 2;
        player_.pontos += bonus;
        std::cout << " " << Color::BrightMagenta << "(Dupla da Sorte: +" << bonus << " bônus!)" << Color::Reset;
    }
    std::cout << "\n";
    printInfo("Saldo atual: " + std::to_string(player_.pontos) + " Pontos de Compra.");
}

void Game::fasePreparacao() {
    using namespace UI;

    bool emPreparacao = true;
    while (emPreparacao && jogando_ && player_.estaVivo()) {
        int maxHp = player_.vidaMaximaEfetiva();

        std::cout << "\n";
        printDivider(60, Color::Cyan);
        std::cout << Color::Bold << "ACAMPAMENTO" << Color::Reset
                  << "  │  HP: " << hpColor(player_.vida, maxHp) << player_.vida << "/" << maxHp << Color::Reset
                  << "  │  ATK: " << Color::BrightRed << player_.poder << Color::Reset
                  << "  │  Pontos: " << Color::BrightYellow << player_.pontos << Color::Reset
                  << "  │  Poções: " << Color::BrightGreen << player_.pocoes << Color::Reset
                  << "  │  Biomas: " << player_.biomasDescobertos.size() << "/" << todosOsBiomas().size() << "\n";
        printDivider(60, Color::Cyan);

        std::cout << "  1. Evoluir Poder        " << Color::Yellow << "(" << player_.precoPoder << " pts)"
                  << Color::Dim << " → +1 Poder" << Color::Reset << "\n";

        if (player_.possuiTodosBiomas()) {
            std::cout << "  2. Descobrir Bioma      " << Color::BrightGreen << "(Todos os 15 descobertos!)"
                      << Color::Reset << "\n";
        } else {
            std::cout << "  2. Descobrir Bioma      " << Color::Yellow << "(" << player_.precoBioma << " pts)"
                      << Color::Dim << " → Desbloqueia nova região" << Color::Reset << "\n";
        }

        bool todosEquips = player_.equipamentos.size() >= catalogoEquipamentos(player_.classe).size();
        std::cout << "  3. " << (todosEquips ? "Aprimorar Equipamento" : "Obter Equipamento   ")
                  << " " << Color::Yellow << "(" << player_.precoEquipamento << " pts)"
                  << Color::Dim << (todosEquips ? " → Forja +1 Nível em um item" : " → Novo item da classe")
                  << Color::Reset << "\n";

        std::cout << "  4. Comprar Poção        " << Color::Yellow << "(" << player_.precoPocao << " pts)"
                  << Color::Dim << " → Restaura 50% HP em combate" << Color::Reset << "\n";

        std::cout << "  5. Ver Ficha Completa\n";
        std::cout << "  6. " << Color::BrightRed << Color::Bold << "Explorar um Bioma" << Color::Reset
                  << Color::Dim << " (avança a rodada)" << Color::Reset << "\n";
        std::cout << "  7. " << Color::BrightCyan << "Salvar Progresso" << Color::Reset << "\n";
        std::cout << "  8. Passar para a Próxima Rodada\n";
        std::cout << "  9. Salvar e Voltar ao Menu Inicial\n\n";

        int escolha = readInt("Escolha sua ação (1-9): ", 1, 9);
        std::cout << "\n";

        switch (escolha) {
            case 1: acaoEvoluirPoder(); break;
            case 2: acaoDescobrirBioma(); break;
            case 3: acaoEquipamento(); break;
            case 4: acaoComprarPocao(); break;
            case 5:
                clearScreen();
                player_.exibirStatus();
                pause();
                break;
            case 6:
                if (player_.biomasDescobertos.empty()) {
                    printWarning("Você ainda não descobriu nenhum bioma! Use a opção 2 primeiro.");
                } else if (faseExploracao()) {
                    emPreparacao = false;
                }
                break;
            case 7:
                if (SaveSystem::salvar(player_)) {
                    printSuccess("Jogo salvo em '" + std::string(SaveSystem::DefaultSavePath) + "'!");
                } else {
                    printError("Falha ao salvar o arquivo de progresso.");
                }
                break;
            case 8:
                ++player_.rodada;
                emPreparacao = false;
                break;
            case 9:
                if (SaveSystem::salvar(player_)) {
                    printSuccess("Progresso salvo! Voltando ao menu inicial...");
                } else {
                    printWarning("Não foi possível salvar antes de sair.");
                }
                pause();
                jogando_ = false;
                emPreparacao = false;
                break;
        }
    }
}

void Game::acaoEvoluirPoder() {
    if (player_.pontos < player_.precoPoder) {
        UI::printWarning("Pontos insuficientes! Você precisa de " + std::to_string(player_.precoPoder)
                         + " pontos (atual: " + std::to_string(player_.pontos) + ").");
        return;
    }
    player_.pontos -= player_.precoPoder;
    ++player_.poder;
    ++player_.precoPoder;
    UI::printSuccess("Poder evoluído para " + std::to_string(player_.poder)
                     + "! (Próximo upgrade: " + std::to_string(player_.precoPoder) + " pts)");
}

void Game::acaoDescobrirBioma() {
    if (player_.possuiTodosBiomas()) {
        UI::printInfo("Você já mapeou todos os 15 biomas do mundo!");
        return;
    }
    if (player_.pontos < player_.precoBioma) {
        UI::printWarning("Pontos insuficientes! Você precisa de " + std::to_string(player_.precoBioma)
                         + " pontos (atual: " + std::to_string(player_.pontos) + ").");
        return;
    }

    // Seleciona biomas não descobertos priorizando tiers acessíveis ao progresso atual
    const auto& todos = todosOsBiomas();
    int tierDesejado = 1;
    if (player_.biomasDescobertos.size() >= 8 || player_.nivel >= 6) {
        tierDesejado = 3;
    } else if (player_.biomasDescobertos.size() >= 3 || player_.nivel >= 3) {
        tierDesejado = 2;
    }

    std::vector<const Bioma*> candidatos;
    for (const auto& b : todos) {
        if (!player_.possuiBioma(b.id) && b.dificuldade <= tierDesejado) {
            candidatos.push_back(&b);
        }
    }
    // Se já descobriu todos dos tiers menores, libera qualquer bioma restante
    if (candidatos.empty()) {
        for (const auto& b : todos) {
            if (!player_.possuiBioma(b.id)) {
                candidatos.push_back(&b);
            }
        }
    }

    int idx = UI::randomInt(0, static_cast<int>(candidatos.size()) - 1);
    const Bioma* novo = candidatos[static_cast<std::size_t>(idx)];

    player_.pontos -= player_.precoBioma;
    ++player_.precoBioma;
    player_.adicionarBioma(novo->id);

    UI::printSuccess("Novo bioma descoberto: " + novo->nome + " " + estrelasDificuldade(novo->dificuldade) + "!");
    std::cout << UI::Color::Dim << "   \"" << novo->descricao << "\"" << UI::Color::Reset << "\n";
    UI::printInfo("Chefe da região: " + novo->chefe.nome + " (" + std::to_string(novo->chefe.vidaMax) + " HP)");
}

void Game::acaoEquipamento() {
    if (player_.pontos < player_.precoEquipamento) {
        UI::printWarning("Pontos insuficientes! Você precisa de " + std::to_string(player_.precoEquipamento)
                         + " pontos (atual: " + std::to_string(player_.pontos) + ").");
        return;
    }

    player_.pontos -= player_.precoEquipamento;
    ++player_.precoEquipamento;

    auto [idx, foiNovo] = player_.adquirirOuAprimorarEquipamento();
    const Equip& item = player_.equipamentos[idx];

    if (foiNovo) {
        UI::printSuccess("Equipamento lendário obtido: " + item.resumo() + "!");
    } else {
        UI::printSuccess("Forja concluída! Equipamento aprimorado: " + item.resumo() + "!");
    }
}

void Game::acaoComprarPocao() {
    if (player_.pontos < player_.precoPocao) {
        UI::printWarning("Pontos insuficientes! Você precisa de " + std::to_string(player_.precoPocao)
                         + " pontos (atual: " + std::to_string(player_.pontos) + ").");
        return;
    }
    player_.pontos -= player_.precoPocao;
    ++player_.pocoes;
    UI::printSuccess("Você comprou +1 Poção de Cura! (Total: " + std::to_string(player_.pocoes) + ")");
}

bool Game::faseExploracao() {
    using namespace UI;

    clearScreen();
    printSectionHeader("MAPA DE EXPLORAÇÃO", Color::BrightGreen);
    std::cout << "Escolha o bioma que deseja explorar:\n\n";

    std::vector<const Bioma*> disponiveis;
    for (int id : player_.biomasDescobertos) {
        if (const Bioma* b = obterBiomaPorId(id)) {
            disponiveis.push_back(b);
            std::cout << "  " << disponiveis.size() << ". " << Color::Bold << b->nome << Color::Reset
                      << " " << Color::Yellow << estrelasDificuldade(b->dificuldade) << Color::Reset;
            if (player_.derrotouChefe(b->id)) {
                std::cout << " " << Color::BrightGreen << "[✓ Dominado]" << Color::Reset;
            } else {
                std::cout << " " << Color::Dim << "[Chefe: " << b->chefe.nome << "]" << Color::Reset;
            }
            std::cout << "\n     " << Color::Dim << b->descricao << Color::Reset << "\n";
        }
    }

    int voltarOpcao = static_cast<int>(disponiveis.size()) + 1;
    std::cout << "\n  " << voltarOpcao << ". Voltar ao acampamento\n\n";

    int escolhaBioma = readInt("Selecione o bioma (1-" + std::to_string(voltarOpcao) + "): ", 1, voltarOpcao);
    if (escolhaBioma == voltarOpcao) {
        return false;
    }

    const Bioma& bioma = *disponiveis[static_cast<std::size_t>(escolhaBioma - 1)];

    std::cout << "\n" << Color::BrightCyan << "Você chegou a " << bioma.nome << "!" << Color::Reset << "\n\n";
    std::cout << "  1. Explorar a região " << Color::Dim << "(encontro aleatório — 80% comum, 20% chefe)"
              << Color::Reset << "\n";
    std::cout << "  2. " << Color::BrightYellow << "Desafiar o Chefe: " << bioma.chefe.nome << Color::Reset
              << Color::Dim << " (" << bioma.chefe.vidaMax << " HP │ " << bioma.chefe.dano << " ATK)"
              << Color::Reset << "\n";
    std::cout << "  3. Cancelar e voltar ao acampamento\n\n";

    int modo = readInt("Escolha o modo (1-3): ", 1, 3);
    if (modo == 3) {
        return false;
    }

    Mob inimigo = gerarInimigoDoBioma(bioma, modo == 2);
    CombatOutcome resultado = Combat::executar(player_, inimigo, bioma);

    if (resultado == CombatOutcome::Derrota) {
        jogando_ = false;
        return true;
    }

    // Combate concluído com sucesso ou fuga: avança para a próxima rodada e faz autosave
    ++player_.rodada;
    SaveSystem::salvar(player_);
    return true;
}

void Game::exibirResumoFinal(bool vitoriaTotal) const {
    using namespace UI;

    clearScreen();
    if (vitoriaTotal) {
        printBanner("★ LENDA DOS BIOMAS! ★", "Você derrotou todos os 15 Chefes do mundo!");
    } else {
        printBanner("FIM DA JORNADA", "O herói caiu em batalha, mas sua história vive!");
    }

    std::cout << "\n";
    printBox("ESTATÍSTICAS FINAIS", {
        "Herói:               " + player_.nome + " (" + nomeDaClasse(player_.classe) + ")",
        "Nível Alcançado:     " + std::to_string(player_.nivel),
        "Rodadas Sobrevividas:" + std::string(" ") + std::to_string(player_.rodada),
        "Poder Final:         " + std::to_string(player_.poder) + " (+" + std::to_string(player_.poderEspecialEquipamentos()) + " Esp.)",
        "Inimigos Derrotados: " + std::to_string(player_.inimigosDerrotados),
        "Biomas Descobertos:  " + std::to_string(player_.biomasDescobertos.size()) + "/" + std::to_string(todosOsBiomas().size()),
        "Chefes Conquistados: " + std::to_string(player_.chefesDerrotados.size()) + "/" + std::to_string(todosOsBiomas().size())
    }, vitoriaTotal ? Color::BrightYellow : Color::BrightRed);

    pause("Pressione Enter para continuar...");
}
