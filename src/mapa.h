// Sub-regioes: cada regiao da superficie se divide em tres lugares com nome, mato e clima proprios (mais o miolo comum dela). So existem em jornadas da 2.0 em diante. Implementado em f_mapa.cpp (frente "mapa").
#pragma once
#include "world.h"
enum SubReg : u8 { SUB_NADA = 0, /* miolo comum da regiao, ou jornada antiga */
    SUB_TRIGAIS, SUB_PAPOULAS, SUB_BETULAS,          // Vale das Brasas
    SUB_COGUMELAL, SUB_PINHEIRAL, SUB_MENIRES,       // Bosque
    SUB_JUNCAL, SUB_MANGUE, SUB_TURFEIRA,            // Brejo
    SUB_DUNAS, SUB_FALESIAS, SUB_COQUEIRAL,          // Costa
    SUB_CANION, SUB_SALINA, SUB_OSSADAS,             // Ermos
    SUB_GELEIRA, SUB_TAIGA, SUB_FONTES,              // Gelo
    SUB_BASALTO, SUB_LAVA, SUB_QUEIMADA,             // Cinzas
    SUB_AGULHAS, SUB_ESPELHOS, SUB_VIOLETA,          // Cristal
    SUB_LAPIDES, SUB_BAIRROS, SUB_TRIGONEGRO,        // Reino Oco
    SUB_RAIZES, SUB_SAMAMBAIAS, SUB_DOSSEL,          // Mata dos Gigantes
    SUB_NINHOS, SUB_PILARES, SUB_SUSPENSOS,          // Ilhas Partidas
    SUB_ROSEIRAL, SUB_ESPINHEIRO, SUB_LAGOS,         // Jardim Carmesim
    SUB_TOTAL };
namespace mapa {
int sub(const Layer& l, int x, int z);  // sub-regiao da celula; SUB_NADA fora da superficie e em jornada antiga. Barato: pode chamar a cada quadro
const char* subNome(int s);             // "Trigais Velhos"...
inline int subReg(int s) { static const u8 R[12] = { R_VALE, R_BOSQUE, R_BREJO, R_COSTA, R_ERMOS, R_GELO, R_CINZAS, R_CRISTAL, R_REINO, R_MATA, R_CEU, R_RUBRO }; return s > 0 && s < SUB_TOTAL ? R[(s - 1) / 3] : -1; } // regiao dona
}
