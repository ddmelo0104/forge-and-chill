// Saque: por onde todo mundo poe bau, sorteia premio e mostra achado. Implementado em saque.cpp (frente "saque").
#pragma once
#include "item.h"
#include "world.h"
struct MB; struct Item;
struct Mob;
namespace saque {
void espolioDe(Mob& m, size_t antes); bool tesouroSobe(Layer& l, int x, int z, int tier, int reg); /* o bau do mapa do tesouro, ja sorteado */ void levavaMorreu(Mob& m); Item pedestal(Item velho, int lugar, int grau, int nivel, int reg, Rng& r); /* o terceiro pedestal da masmorra traz reliquia ou peca de conjunto da terra */ int levavaConfere(std::string& s); // espolio.cpp
int premiosProntos(); // saque_diario.cpp: premios da pagina Tesouros esperando no diario
// reliquias (reliquias.cpp): indice pelo item, -1 se nao e uma | raridade 3 a 5 | do chao vai para a colecao | modelo proprio | bandeja que abre sobre a grade da mochila
int relDe(int itemId); int relRaro(int itemId); bool relPega(const Item& it); bool malhaPropria(const string& chave, MB& m); bool bandeja(float x, float y);
enum Bau : u8 { MADEIRA = 0, FERRO, PRATA, OURO, OSSO, RAIZ, GELO, BRASA, RUNICO, MALDITO, REAL, BAUS };                       // aparencia e personalidade do bau; do mais pobre (MADEIRA) ao mais rico (REAL)
enum Fecho : u8 { LIVRE = 0, CADEADO /* chave de ferro ou gazua */, RUNAS /* enigma curto na tampa */, SANGUE /* cobra vida */, GUARDA /* so abre com os vigias derrotados */, FECHOS };
enum Fonte : u8 { FT_BAU = 0, FT_MASMORRA, FT_GUARDIAO, FT_MINA, FT_CRIATURA, FT_ELITE, FT_CHEFE, FT_ESTRADA, FT_LUGAR, FONTES };
bool poe(Layer& l, int x, int z, int bau, int nivel, int reg, int fecho = LIVRE, u32 semente = 0);                            // poe um bau na celula (serve no gerador e com o jogo correndo). nivel = nivel das criaturas dali (1 a 60). false: nao coube
vector<Item> rola(int fonte, int bau, int nivel, int reg, Rng& r);                                                              // so sorteia
void mostra(const string& titulo, const vector<Item>& achado, int moedas, V3 onde);                                            // achado que nao e bau (esconderijo, mochila velha, oferenda): mostra na tela e entrega; o que nao couber cai em "onde"
void contaDepois(const string& titulo, const string& lugar, const vector<Item>& v, int moedas);                                 // so a tela: o premio ja foi entregue durante uma troca de lugar (arena)
void escolha(const string& titulo, const vector<Item>& opcoes, V3 onde);                                                       // leve UM destes: entrega o escolhido. Nunca se perde: fechar a tela sem escolher deixa a escolha esperando em "onde"
}
