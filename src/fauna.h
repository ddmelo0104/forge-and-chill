// Fauna da frente vida: especies novas (rig RG_VIDA), comportamento dos bichos mansos e os bichinhos leves (passarada, peixes pulando)
#pragma once
#include "vida.h"
#include "chars.h"
enum FaV { FA_PATO, FA_GARCA, FA_OURICO, FA_ESQUILO, FA_TARTARUGA, FA_CAPIVARA, FA_PINGUIM, FA_FOCA, FA_SURICATO, FA_DROMEDARIO, FA_MACACO, FA_TUCANO, FA_ARARA, FA_TATU, FA_ARRAIA, FA_BALEIA, FA_N }; // nao vai para o disco: pode crescer no fim
MB faunaMalha(const CLook& k); int faunaOssos(const CLook& k, const AnimIn& a, V3 pos, float yaw, float sc, M4* o); float faunaPassada(int v); float faunaAltura(int v);
MB passaroMalha(u32 c, u32 b, u32 d); MB peixeMalha(u32 c, u32 b, u32 d); MB golfinhoMalha();
namespace fauna { void criaturas(); u32 companhia(const char* k, V3 p); void segue(u32 id, V3 alvo); /* bicho que anda atras de alguem */ void quadro(float dt); void desenha(); void zera(); bool prova(const string& k, V3 p); V3 rumo(); /* para onde o heroi vem andando */ int vivos(); Mob* dourado(); /* so nas provas */ }
