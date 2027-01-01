// Desenho das armas de quem joga: a forma que cresce com o metal (laminas.cpp) e o que o uso poe por cima (enfeite.cpp)
#pragma once
#include "chars.h"
struct Fita { vector<V3> c; vector<float> h; V3 n; }; // lamina em fita: linha do meio, meia largura em cada ponto e o lado para onde ela e chata
struct Anc { V3 l0, l1; float hw, zt; /* linha da lamina, meia largura, meia grossura */ V3 g; float gw; /* guarda ou colar */ V3 po; float pr; /* pomo */ };
struct MoldeArma { Anc a; vector<Fita> fio; }; // fio: as laminas que ganham brasa e contorno
const Anc& anc(int t); bool armaNobre(MB& m, const WLook& w, MoldeArma& F); /* faixas 1 e 2: desenha a arma inteira */ void armaEnfeita(MB& m, const WLook& w, MoldeArma& F);
void fitaMalha(MB& m, const Fita& f, float zt, float ze, const Col cor[4], const float em[4]); // quatro tiras: borda, corpo, corpo, borda
bool lendaModelo(MB& m, const WLook& w, MoldeArma& F); /* lendas.cpp: true = a peca inteira e de la */ void lendaEnfeita(MB& m, const WLook& w, MoldeArma& F);
extern bool enfeiteOff; // bancada: desenha a arma como era antes, para comparar
