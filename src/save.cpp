#include "../inc/save.h"
#include "../inc/biomas.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <vector>

namespace SaveSystem {

namespace {

std::vector<std::string> split(const std::string& str, char delim) {
    std::vector<std::string> parts;
    std::stringstream ss(str);
    std::string item;
    while (std::getline(ss, item, delim)) {
        if (!item.empty()) {
            parts.push_back(item);
        }
    }
    return parts;
}

std::string joinInts(const std::vector<int>& values) {
    std::ostringstream oss;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) oss << ',';
        oss << values[i];
    }
    return oss.str();
}

bool parseIntSafe(const std::string& s, int& out) {
    try {
        std::size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) return false;
        out = v;
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace

bool existeSave(const std::string& caminho) {
    std::ifstream in(caminho);
    return in.good();
}

bool salvar(const Player& player, const std::string& caminho) {
    std::ofstream out(caminho, std::ios::trunc);
    if (!out.is_open()) {
        return false;
    }

    out << "VERSION=1\n";
    out << "nome=" << player.nome << "\n";
    out << "classe=" << static_cast<int>(player.classe) << "\n";
    out << "rodada=" << player.rodada << "\n";
    out << "nivel=" << player.nivel << "\n";
    out << "xp=" << player.xp << "\n";
    out << "xpProximoNivel=" << player.xpProximoNivel << "\n";
    out << "vida=" << player.vida << "\n";
    out << "vidaMax=" << player.vidaMax << "\n";
    out << "poder=" << player.poder << "\n";
    out << "defesa=" << player.defesa << "\n";
    out << "chanceCriticoBase=" << player.chanceCriticoBase << "\n";
    out << "chanceEsquiva=" << player.chanceEsquiva << "\n";
    out << "energia=" << player.energia << "\n";
    out << "energiaMax=" << player.energiaMax << "\n";
    out << "pontos=" << player.pontos << "\n";
    out << "pocoes=" << player.pocoes << "\n";
    out << "precoPoder=" << player.precoPoder << "\n";
    out << "precoBioma=" << player.precoBioma << "\n";
    out << "precoEquipamento=" << player.precoEquipamento << "\n";
    out << "precoPocao=" << player.precoPocao << "\n";
    out << "inimigosDerrotados=" << player.inimigosDerrotados << "\n";
    out << "biomas=" << joinInts(player.biomasDescobertos) << "\n";
    out << "chefes=" << joinInts(player.chefesDerrotados) << "\n";

    for (const auto& eq : player.equipamentos) {
        out << "equip=" << eq.nome << "|" << eq.poderBase << "|"
            << eq.bonusVida << "|" << eq.bonusCritico << "|" << eq.nivel << "\n";
    }

    return out.good();
}

bool carregar(Player& player, const std::string& caminho) {
    std::ifstream in(caminho);
    if (!in.is_open()) {
        return false;
    }

    Player carregado;
    bool temVersion = false;
    bool temNome = false;
    bool temClasse = false;

    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        std::size_t eqPos = line.find('=');
        if (eqPos == std::string::npos) continue;

        std::string key = line.substr(0, eqPos);
        std::string val = line.substr(eqPos + 1);
        int num = 0;

        if (key == "VERSION" && val == "1") {
            temVersion = true;
        } else if (key == "nome" && !val.empty()) {
            carregado.nome = val;
            temNome = true;
        } else if (key == "classe" && parseIntSafe(val, num) && num >= 1 && num <= 3) {
            carregado.classe = static_cast<PlayerClass>(num);
            temClasse = true;
        } else if (key == "rodada" && parseIntSafe(val, num)) {
            carregado.rodada = std::max(1, num);
        } else if (key == "nivel" && parseIntSafe(val, num)) {
            carregado.nivel = std::max(1, num);
        } else if (key == "xp" && parseIntSafe(val, num)) {
            carregado.xp = std::max(0, num);
        } else if (key == "xpProximoNivel" && parseIntSafe(val, num)) {
            carregado.xpProximoNivel = std::max(10, num);
        } else if (key == "vida" && parseIntSafe(val, num)) {
            carregado.vida = std::max(1, num);
        } else if (key == "vidaMax" && parseIntSafe(val, num)) {
            carregado.vidaMax = std::max(10, num);
        } else if (key == "poder" && parseIntSafe(val, num)) {
            carregado.poder = std::max(1, num);
        } else if (key == "defesa" && parseIntSafe(val, num)) {
            carregado.defesa = std::max(0, num);
        } else if (key == "chanceCriticoBase" && parseIntSafe(val, num)) {
            carregado.chanceCriticoBase = std::clamp(num, 0, 75);
        } else if (key == "chanceEsquiva" && parseIntSafe(val, num)) {
            carregado.chanceEsquiva = std::clamp(num, 0, 50);
        } else if (key == "energia" && parseIntSafe(val, num)) {
            carregado.energia = std::max(0, num);
        } else if (key == "energiaMax" && parseIntSafe(val, num)) {
            carregado.energiaMax = std::max(2, num);
        } else if (key == "pontos" && parseIntSafe(val, num)) {
            carregado.pontos = std::max(0, num);
        } else if (key == "pocoes" && parseIntSafe(val, num)) {
            carregado.pocoes = std::max(0, num);
        } else if (key == "precoPoder" && parseIntSafe(val, num)) {
            carregado.precoPoder = std::max(1, num);
        } else if (key == "precoBioma" && parseIntSafe(val, num)) {
            carregado.precoBioma = std::max(1, num);
        } else if (key == "precoEquipamento" && parseIntSafe(val, num)) {
            carregado.precoEquipamento = std::max(1, num);
        } else if (key == "precoPocao" && parseIntSafe(val, num)) {
            carregado.precoPocao = std::max(1, num);
        } else if (key == "inimigosDerrotados" && parseIntSafe(val, num)) {
            carregado.inimigosDerrotados = std::max(0, num);
        } else if (key == "biomas") {
            for (const auto& token : split(val, ',')) {
                int id = 0;
                if (parseIntSafe(token, id) && obterBiomaPorId(id) != nullptr) {
                    carregado.adicionarBioma(id);
                }
            }
        } else if (key == "chefes") {
            for (const auto& token : split(val, ',')) {
                int id = 0;
                if (parseIntSafe(token, id) && obterBiomaPorId(id) != nullptr) {
                    carregado.registrarChefeDerrotado(id);
                }
            }
        } else if (key == "equip") {
            auto parts = split(val, '|');
            if (parts.size() == 5) {
                int pb = 0, bv = 0, bc = 0, nv = 1;
                if (parseIntSafe(parts[1], pb) &&
                    parseIntSafe(parts[2], bv) &&
                    parseIntSafe(parts[3], bc) &&
                    parseIntSafe(parts[4], nv)) {
                    carregado.equipamentos.emplace_back(parts[0], pb, bv, bc, std::max(1, nv));
                }
            }
        }
    }

    if (!temVersion || !temNome || !temClasse) {
        return false;
    }

    carregado.vida = std::min(carregado.vida, carregado.vidaMaximaEfetiva());
    carregado.energia = std::min(carregado.energia, carregado.energiaMax);
    player = std::move(carregado);
    return true;
}

SavePreview lerResumo(const std::string& caminho) {
    SavePreview preview;
    Player temp;
    if (!carregar(temp, caminho)) {
        return preview;
    }
    preview.existe = true;
    preview.nome = temp.nome;
    preview.classe = temp.classe;
    preview.nivel = temp.nivel;
    preview.rodada = temp.rodada;
    preview.biomas = static_cast<int>(temp.biomasDescobertos.size());
    preview.chefes = static_cast<int>(temp.chefesDerrotados.size());
    return preview;
}

} // namespace SaveSystem
