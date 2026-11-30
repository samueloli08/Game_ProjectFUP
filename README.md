# Crônicas dos Biomas — Game_ProjectFUP

Um **RPG de terminal em C++17** focado em exploração de biomas, progressão de personagem, combate tático por turnos e arquitetura modular limpa.

---

## Recursos Principais

- **3 Classes com identidade própria:**
  - **Guerreiro** — HP e Defesa elevados; habilidade *Golpe Esmagador* (alto dano + atordoamento que reduz o próximo ataque inimigo em 35%).
  - **Mago** — Alto Poder e Energia; habilidade *Explosão Arcana* (amplificação extra de equipamentos + bônus de crítico) e recuperação acelerada de Energia ao defender.
  - **Arqueiro** — Críticos letais e 16% de Esquiva natural; habilidade *Chuva de Flechas* (2 disparos independentes com rolagem de crítico).
- **15 Biomas e 45 Inimigos (30 comuns + 15 Chefes):**
  - Progressão por tiers de dificuldade (`★☆☆` a `★★★`), sem biomas duplicados e com opção de escolher qual bioma descoberto explorar — ou desafiar diretamente o Chefe da região.
- **15 Equipamentos Lendários com Sistema de Forja:**
  - 5 equipamentos exclusivos por classe, sempre desbloqueando itens inéditos primeiro e aprimorando o nível (`+1`) dos existentes após completar o conjunto.
- **Combate Tático por Turnos:**
  - Ações de *Atacar*, *Habilidade Especial* (gestão de Energia), *Defender*, *Usar Poção* e *Fugir*.
  - Sistema de XP, Level Up, recompensas em Pontos de Compra e drop de Poções.
- **Interface Visual no Terminal (ANSI + UTF-8):**
  - Cores dinâmicas, barras de HP/Energia/XP em Unicode, quadros alinhados e leitura de entradas à prova de erros.
- **Sistema de Save / Load:**
  - Salva e carrega todo o progresso do herói (atributos, equipamentos, biomas e chefes) em `savegame.sav`, com autosave ao fim de cada exploração.

---

## Arquitetura do Projeto

```text
Game_ProjectFUP/
├── inc/
│   ├── ui.h         # Cores ANSI, UTF-8, caixas, barras de progresso e leitura segura
│   ├── equips.h     # Equipamentos lendários, níveis de forja e classes jogáveis
│   ├── mobs.h       # Modelo de inimigos comuns e chefes
│   ├── biomas.h     # Catálogo dos 15 biomas e geração de encontros
│   ├── player.h     # Estado, atributos, inventário, XP e progressão do herói
│   ├── combat.h     # Engine de combate tático por turnos
│   ├── save.h       # Serialização e leitura do progresso em arquivo
│   └── game.h       # Orquestração de menus, rodadas, acampamento e exploração
├── src/
│   └── *.cpp        # Implementações correspondentes + ponto de entrada (rpg.cpp)
├── Makefile
└── .vscode/         # Tarefas de build e debug configuradas
```

---

## Como Compilar e Executar

### Com g++ (MSYS2 UCRT64 / MinGW-w64 no Windows)

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
mkdir -Force build
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -static -Iinc src\*.cpp -o build\rpg.exe
.\build\rpg.exe
```

### Com Make (Linux / macOS / MSYS2)

```bash
make
make run
```

### No VS Code

Pressione `Ctrl+Shift+B` para compilar via `.vscode/tasks.json` (gera `build\rpg.exe`).
