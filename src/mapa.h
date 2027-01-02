// Sub-regioes: cada regiao da superficie se divide em tres lugares com nome, mato e clima proprios (mais o miolo comum dela). So existem em jornadas da 2.0 em diante. Implementado em f_mapa.cpp (frente "mapa").
#pragma once
#include "world.h"
#include <functional>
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
enum ChaoVisto : u8 { V_TRIGO = 54, V_SAL, V_AGULHA, V_HEX, V_QUEIMADO, V_ESPELHO, V_VIOLETA, V_MUSGO, V_TURFA, V_TRAVERTINO }; // ladrilhos que so existem no desenho (tex_mapa.inl); a celula guarda o chao de sempre
enum CartaoMapa : u8 { CM_PAPOULA0 = 96, CM_LAVANDA0 = 98, CM_ALGODAO = 100, CM_URZE, CM_TABOA0 = 102, CM_DUNA = 104, CM_LASCA0 = 105, CM_SAL = 107, CM_FETO0 = 108, CM_BRASEIRA = 110, CM_LIRIO, CM_ROSA0 = 112, CM_ESPINHO = 114, CM_PENA };
typedef std::function<void(float x, float y, float z, int cartao, Col c, int modo, int w, int h)> Capim; // mesmo sentido do G() de world.cpp
namespace mapa {
int chaoVisto(const Layer& l, int x, int z, int g); // o ladrilho que aparece naquela celula
float tinta(const Layer& l, int x, int z, float fx, float fz, int& ix); // forca (0..1) e numero da tinta do chao; ix 0 = sem tinta
const float* tintas();                              // 64 x RGB para o desenho do terreno
int parede(const Layer& l, int x, int z);           // pedra do degrau naquela sub-regiao (0 = a de sempre)
int tintaReg(const Layer& l, int x, int z);         // tinta geral da regiao (0 = nenhuma)
Col tinge(const Layer& l, int x, int z, Col c);     // a mesma tinta numa cor solta (capim da regiao)
bool mato(const Layer& l, int x, int z, const Capim& G); // rasteiras da sub-regiao; false = usa as da regiao
V3 olhar();                                         // quanto a camera se deixa puxar pelo marco gigante mais perto
float recuo(int px, float& menor);                  // escala da camera na chegada a um marco gigante (menor: a mais afastada que ela vai usar)
bool vazio(const Layer& l, int x, int z);            // celula da pegada de um marco gigante onde nao ha obra no chao
void ar(float dt);                                  // ar, nevoa e luz da sub-regiao (gfx::env)
bool novo();                                        // jornada da 2.0 em diante
int sub(const Layer& l, int x, int z);  // sub-regiao da celula; SUB_NADA fora da superficie e em jornada antiga. Barato: pode chamar a cada quadro
const char* subNome(int s);             // "Trigais Velhos"...
inline int subReg(int s) { static const u8 R[12] = { R_VALE, R_BOSQUE, R_BREJO, R_COSTA, R_ERMOS, R_GELO, R_CINZAS, R_CRISTAL, R_REINO, R_MATA, R_CEU, R_RUBRO }; return s > 0 && s < SUB_TOTAL ? R[(s - 1) / 3] : -1; } // regiao dona
}
