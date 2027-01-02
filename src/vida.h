// Vida da 2.0: o que os arquivos da frente "vida" dividem entre si (f_vida.cpp, fauna*.cpp, lugares*.cpp, cenas*.cpp)
#pragma once
#include "game.h"
#include "frentes.h"
namespace vida {
int& conta(int i);     // contadores que vao para o disco (0 velas 1 pedras 2 xeque-mates 3 puxoes na espada 4 tortas pagas 5 tortas levadas 6 batidas no duende ...): so cresce no fim
void usou(int tipo, V3 p); /* conta o uso de um lugar e sorteia folha de diario */ int& usos(int tipo);   // quantas vezes cada tipo de lugar ja foi usado
bool trilha(V3 de, float mn, float mx, vector<V3>& pts, const std::function<float(int, int, int)>& nota, int janela = 66); // trilha.cpp: melhor caminho a pe saindo de "de"; nota(x, z, passos) > 0 aceita o fim
bool algoVivo();       // ha bando de passaros, peixe ou cena na tela agora
int cenasVistas(); void zeraConta(); string resumo(); // so para as provas
}
namespace fauna { // fauna.cpp
void revoada(V3 p, int n, u32 cor, bool chega); // passarinhos: chega = pousam em volta de p e ficam um pouco; senao levantam voo dali. cor 0 = a da regiao
void chama(V3 p, float raio, float seg);        // os bichos mansos por perto param para olhar e chegam mais
bool amigo(const char* bicho, V3 p, float seg); // nasce um bicho manso que segue o heroi por um tempo e acha coisas
}
void provaQuadro(float dt); void provaComandos(); // vida_prova.cpp
