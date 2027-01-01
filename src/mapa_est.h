// Uso interno da frente "mapa": o que a jornada guarda do continente da 2.0 (gravado por f_mapa.cpp)
#pragma once
#include "mundo.h"
namespace mapa {
struct Marco { short x = 0, z = 0; u8 reg = 0, visto = 0, feito = 0; }; struct Lugar { short x = 0, z = 0; u8 tipo = 0; string nome; }; // tipo: 0 passagem 1 tunel 2 ponte
struct Est { u8 novo = 0; u32 semente = 0; u16 lado = 0; vector<u8> grade; vector<Marco> marcos; vector<Lugar> lugares; u64 vistas = 0; /* sub-regioes visitadas, um bit cada */ short cen[SUB_TOTAL][2] = {}; /* meio da mancha principal de cada uma */ };
extern Est E; void objetosMato(); void vidaZera(); void quadro(float dt); void painel(); string em(int reg); string rotuloDivisa(const TileEnt& e); bool usaDivisa(const TileEnt& e); const char* marcoNome(int k); int marcoFundo(int k); void objetosMarcos(); void marcosZera(); void marcosQuadro(float dt); void desenhaMarcos(); bool usaMarco(const TileEnt& e); void confereMarcos(); void borda(); // borda: refaz a distancia ate o fim da mancha (depois de carregar)
inline u32 talhao(float x, float z, u32 s, float& b) { const float u = (x + (vnoise(x * .028f, z * .028f, s + 300) - .5f) * 9) / 17, v = (z + (vnoise(x * .028f + 7, z * .028f, s + 301) - .5f) * 9) / 12.5f; const int a = ifloor(u), c = ifloor(v); const float fu = (u - a) * 17, fv = (v - c) * 12.5f; b = std::min(std::min(fu, 17 - fu), std::min(fv, 12.5f - fv)); return hash2(a, c, s + 302); } // rocas dos Trigais: b = celulas ate o muro; o resto do hash diz o que cresce
inline bool muroTalhao(float x, float z, u32 s, int& dir, bool& porta) { const float u = (x + (vnoise(x * .028f, z * .028f, s + 300) - .5f) * 9) / 17, v = (z + (vnoise(x * .028f + 7, z * .028f, s + 301) - .5f) * 9) / 12.5f, fu = (u - std::floor(u)) * 17, fv = (v - std::floor(v)) * 12.5f; dir = fv < 1 ? 0 : 1; porta = fv < 1 ? std::fabs(fu - 8.5f) < 1.9f : std::fabs(fv - 6.25f) < 1.8f; return fv < 1 || fu < 1; } // cada roca tem o muro de cima e o da esquerda, com porteira no meio
}
