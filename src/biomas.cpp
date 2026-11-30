#include "../inc/biomas.h"
#include "../inc/ui.h"

const std::vector<Bioma>& todosOsBiomas() {
    static const std::vector<Bioma> biomas = {
        // Tier 1 — Iniciante
        {
            0, "Floresta de Coníferas",
            "Pinheiros antigos e neblina densa escondem matilhas famintas.",
            1,
            { Mob("Lobo", 10, 3, 4, 12), Mob("Batedor Goblin", 8, 2, 3, 10) },
            Mob("Alfa da Matilha", 34, 6, 12, 35, true)
        },
        {
            1, "Deserto de Sal",
            "Uma planície ofuscante onde miragens ganham forma própria.",
            1,
            { Mob("Escorpião Albino", 11, 4, 4, 14), Mob("Esqueleto Desidratado", 9, 3, 4, 12) },
            Mob("Elemental de Miragem", 38, 6, 13, 38, true)
        },
        {
            2, "Pântano Estagnado",
            "Águas turvas e vapores tóxicos rondados por magia antiga.",
            1,
            { Mob("Crocodilo do Lodo", 14, 4, 5, 15), Mob("Verme das Sombras", 8, 3, 3, 11) },
            Mob("Bruxa da Podridão", 32, 7, 13, 38, true)
        },
        {
            3, "Floresta de Cogumelos Gigantes",
            "Esporos luminescentes iluminam criaturas simbióticas.",
            1,
            { Mob("Esporo Animado", 8, 3, 3, 11), Mob("Besouro Luminescente", 15, 3, 5, 15) },
            Mob("Micelante Rei", 42, 6, 14, 42, true)
        },
        {
            4, "Savana Dourada",
            "Capim alto sob sol escaldante, domínio de predadores velozes.",
            1,
            { Mob("Hiena Atroz", 12, 4, 5, 14), Mob("Caçador Gnoll", 14, 4, 5, 16) },
            Mob("Rei Leão Jubadefogo", 45, 8, 16, 46, true)
        },

        // Tier 2 — Intermediário
        {
            5, "Selva Tropical",
            "Copas fechadas onde cada sombra pode ser uma emboscada.",
            2,
            { Mob("Serpente Constritora", 16, 4, 6, 18), Mob("Macaco Guerreiro", 13, 4, 5, 16) },
            Mob("Pantera das Sombras", 42, 7, 16, 48, true)
        },
        {
            6, "Cânions Áridos",
            "Desfiladeiros vermelhos vigiados por saqueadores e feras aladas.",
            2,
            { Mob("Abutre Gigante", 14, 5, 6, 18), Mob("Bandido das Rochas", 16, 4, 6, 19) },
            Mob("Grifo das Encostas", 46, 8, 17, 50, true)
        },
        {
            7, "Pântano de Alcatrão",
            "Poças negras borbulhantes preservam horrores de eras passadas.",
            2,
            { Mob("Bolha de Piche", 18, 4, 6, 20), Mob("Zumbi de Petróleo", 15, 5, 6, 19) },
            Mob("Amálgama Viscosa", 50, 8, 18, 54, true)
        },
        {
            8, "Mar de Cristais",
            "Dunas reluzentes de quartzo que cortam como lâminas.",
            2,
            { Mob("Golem de Quartzo", 22, 5, 7, 22), Mob("Aranha de Vidro", 13, 6, 6, 20) },
            Mob("Guardião de Diamante", 56, 9, 20, 60, true)
        },
        {
            9, "Planalto Vulcânico",
            "Rios de lava e nuvens de cinzas incandescentes.",
            2,
            { Mob("Salamandra de Fogo", 18, 6, 7, 22), Mob("Diabrete de Cinzas", 12, 5, 6, 18) },
            Mob("Wyvern de Magma", 54, 10, 20, 62, true)
        },

        // Tier 3 — Lendário
        {
            10, "Tundra Ártica",
            "Ventos cortantes e gelo eterno onde poucos sobrevivem.",
            3,
            { Mob("Urso Polar", 22, 6, 8, 25), Mob("Espectro do Gelo", 16, 6, 7, 23) },
            Mob("Gigante de Gelo", 60, 10, 22, 68, true)
        },
        {
            11, "Floresta Petrificada",
            "Árvores milenares transformadas em pedra negra e obsidiana.",
            3,
            { Mob("Gárgula de Madeira", 22, 6, 8, 25), Mob("Serpente de Pedra", 20, 6, 8, 24) },
            Mob("Ent de Obsidiana", 62, 10, 23, 72, true)
        },
        {
            12, "Planície de Ossos",
            "Um cemitério colossal onde a morte nunca descansa.",
            3,
            { Mob("Guerreiro Esqueleto", 18, 6, 7, 24), Mob("Carniçal Faminto", 20, 7, 8, 26) },
            Mob("Cavaleiro da Morte", 58, 12, 24, 75, true)
        },
        {
            13, "Arquipélago Flutuante",
            "Ilhas suspensas nos céus cercadas por tempestades elétricas.",
            3,
            { Mob("Harpia do Vento", 18, 6, 8, 25), Mob("Elemental de Ar", 20, 7, 9, 27) },
            Mob("Dragão das Nuvens", 66, 12, 26, 82, true)
        },
        {
            14, "Recife de Coral Terrestre",
            "Corais gigantescos florescem fora d'água guardando uma besta ancestral.",
            3,
            { Mob("Caranguejo Couraçado", 24, 5, 8, 26), Mob("Arraia Flutuante", 18, 7, 8, 25) },
            Mob("Hidra de Coral", 70, 9, 26, 85, true)
        }
    };
    return biomas;
}

const Bioma* obterBiomaPorId(int id) {
    const auto& lista = todosOsBiomas();
    for (const auto& b : lista) {
        if (b.id == id) {
            return &b;
        }
    }
    return nullptr;
}

Mob gerarInimigoDoBioma(const Bioma& bioma, bool forcarChefe) {
    if (forcarChefe) {
        return bioma.chefe;
    }
    // 20% de chance de emboscada do Chefe durante exploração normal, 80% mob comum
    if (UI::rollChance(20)) {
        return bioma.chefe;
    }
    int idx = UI::randomInt(0, static_cast<int>(bioma.inimigosComuns.size()) - 1);
    return bioma.inimigosComuns[static_cast<std::size_t>(idx)];
}

std::string estrelasDificuldade(int dificuldade) {
    switch (dificuldade) {
        case 1: return "★☆☆";
        case 2: return "★★☆";
        default: return "★★★";
    }
}
