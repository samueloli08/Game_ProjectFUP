#ifndef BIOMAS_H
#define BIOMAS_H

#include "mobs.h"
#include <string>
#include <vector>

struct Bioma {
    int id;
    std::string nome;
    std::string descricao;
    int dificuldade; // 1 = Iniciante, 2 = Intermediário, 3 = Lendário
    std::vector<Mob> inimigosComuns;
    Mob chefe;
};

// Retorna todos os 15 biomas do mundo
const std::vector<Bioma>& todosOsBiomas();

// Busca um bioma pelo ID (retorna nullptr se inválido)
const Bioma* obterBiomaPorId(int id);

// Sorteia um inimigo do bioma (com chance de encontrar o chefe se includeBoss = true)
Mob gerarInimigoDoBioma(const Bioma& bioma, bool forcarChefe = false);

// Retorna representação visual da dificuldade (ex: "★★☆")
std::string estrelasDificuldade(int dificuldade);

#endif
