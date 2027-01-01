// Malhas da frente "mapa": pecas das pontes, tuneis e divisas, e a natureza propria de cada sub-regiao (art_mapa.cpp); os doze marcos gigantes (art_marco.cpp)
#pragma once
#include "art.h"
namespace art { namespace mp {
// obra de pedra
MB parapeito(int k); MB lampiaoPonte(); MB pegao(); MB pilone(); MB bancoPedra(); MB arcoTunel(); MB divisa(int ix); MB murinho(int k);
// plantas, pedras e enfeites das sub-regioes. k = variacao
MB planta(const string& nome, int k); MB pedraMato(const string& nome, int k); // planta() procura nas duas listas
// marcos: ix na ordem de regIx
MB marco(int ix); MB marcoVivo(int q); /* 0 a 2 aros e 3 miolo do astrolabio, 4 coroa, 5 coracao, 6 pedras da ancora */ MB estela(int k); MB pedraHora(int k);
// pecas de uso geral nos dois arquivos
void copa(MB& m, V3 c, V3 r, int n, int card, int nc, float cw, float ch, Col lo, Col hi, int sway, Rng& g, V3 all, float inner = .78f);
vector<V3> tronco(MB& m, Rng& g, float h, float r0, float r1, float bend, Col c, int tex = MT_BARK, int raizes = 4);
} }
