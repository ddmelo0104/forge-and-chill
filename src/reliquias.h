// Reliquias: achado de bau que muda um gesto do jogo. Tres encaixes na mochila, nivel 1 a 5 (repetida sobe de nivel).
// A ordem daqui e a da gravacao: reliquia nova so entra no fim, antes de RL_N.
#pragma once
#include "mesh.h"
namespace saque {
enum Rel : int { RL_SINO = 0, RL_GELEIA, RL_GIRASSOL, RL_NOVELO, RL_SEMENTE, RL_COELHO, RL_COLHER, RL_LANTERNA, RL_ANZOL, RL_BUSSOLA, RL_CONCHA, RL_MOEDA, RL_CHOCALHO, RL_DADO, RL_ESPELHO, RL_FLOCO, RL_CACHECOL, RL_BRASA, RL_FERRADURA, RL_OLHO,
    RL_DIAPASAO, RL_ESTRELA, RL_COROA, RL_CORDA, RL_AGULHA, RL_LUVA, RL_CANARIO, RL_BIGORNA, RL_CESTO, RL_DOMINO, RL_VAGALUME, RL_FRASCO, RL_PENA, RL_ROSA, RL_MASCARA, RL_RELOGIO, RL_BOCA, RL_CARTA, RL_COFRINHO, RL_VELA, RL_N };
struct RelEst { float cd = 0, max = 1, acao = -9999, t = 0, v = 0; int n = 0; bool arma = false; }; // cd: espera; acao: quando agiu (brilho no painel); n: carga que o icone mostra; arma: pronta para o proximo gesto
extern RelEst RE[RL_N];
MB relMalha(int r);                       // reliquias_arte.cpp
bool relTem(int r); int relLv(int r);     // no encaixe; nivel (1 a 5)
int relQuantas();                         // quantas ja achou
// a fila de golpes e os avisos das reliquias servem tambem aos conjuntos (r = -1 - conjunto)
void relBate(u32 id, float dano, int elem, float t, float knock, float tonto = 0); void relArea(V3 p, float r, float dano, int elem, float t, float knock, float tonto, Col c, int efe = 1); void relTiro(V3 de, u32 id, V3 p, float dano, float r, int tipo, float dur); void relSalta(int r, V3 p, const string& s, u32 id, Col c);
Item conjIcone(int k); bool conjNovo(float desde, string& s); /* so para o roteiro: qual aviso de conjunto apareceu agora */ float conjPainel(float x, float y, float L); // conjuntos.cpp
}
