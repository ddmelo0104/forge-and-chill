// Retrato 2D pintado por codigo, usado so na hora da conversa. Os modelos do jogo nao mudam.
#pragma once
#include "chars.h"
namespace rosto {
constexpr int N = 112; // pixels de arte por lado
struct Jeito { bool fem = false, anao = false; int idade = 0; u32 seed = 1; int fundo = 0, boca = 0, olho = 0, humor = 0; }; // idade 0 adulto 1 crianca 2 idoso; boca 0 fechada 1 meio 2 aberta; olho 0 aberto 1 fechado; humor 0 calmo 1 sorriso 2 serio
void pinta(const Look& l, const Jeito& j, vector<u8>& rgba);
}
