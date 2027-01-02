// Lugares pequenos de beira de caminho (frente vida): modelos em lugares_arte.cpp, o resto em lugares.cpp
#pragma once
#include "vida.h"
#include "mapa.h"
namespace lug { int tipoDe(const char* chave); /* numero do lugar pela chave, -1 se nao ha */
MB arte(const string& k, int v = 0); MB copia(const char* k, float dx, float dy, float dz, float rx, float ry, float rz, int var = 0); // modelo novo | modelo do jogo posto de outro jeito
void objetos(); void semeia(Layer& l, WorldInfo& w, u32 seed, bool antiga); // espalha pelo mundo pronto; antiga: so onde ninguem passou
string rotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); bool usa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); void quadro(float dt); void desenha(); void zera();
int tipos(); const char* chave(int t); const char* nome(int t); bool monta(Layer& l, int t, int x, int z, u32 h, int reg); // poe um lugar ja (prova e menu livre)
}
constexpr int TE_LUGAR = 110; // a = tipo, b = estado (0 virgem), c = variacao, d = dia do ultimo uso, t = relogio
