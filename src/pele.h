// A cara de cada tipo de masmorra (masm_pele.cpp, tex_masm.inl): ladrilhos que so existem no desenho, cor do ar e enfeites vivos
#pragma once
#include "world.h"
void masmTemaDe(int reg, int tipo, int& fl, int& fl2, int& muro); /* gen_masm.inl */
namespace masm2 {
constexpr int PELE_CHAO = 184, PELE_PAREDE = 200, PELE_FIM = 224; // chao do tipo t = PELE_CHAO + t * 2 (+ 1 o nobre); parede = PELE_PAREDE + t * 3 (lado), + 1 topo, + 2 enfeitada
int chaoVisto(const Layer& l, int x, int z, int g); int paredeVista(const Layer& l, int x, int z, int b); inline int topoDe(int lado) { return lado - (lado - PELE_PAREDE) % 3 + 1; } // 0 = fica o de sempre
const float* tintaPele(); void arMasm(float dt); // a cor da regiao por cima da cara do tipo
}
