// Jeito de lutar de cada arma: sequencia de golpes, ultimo golpe, arrancada (logo depois do rolamento) e carregado.
#pragma once
#include "game.h"
struct PassoG { const char* n; u8 ak; signed char lado; float t, R, A, m, k; }; // nome, pose, lado (1 da direita, 0 da esquerda, -1 tanto faz), tempo, alcance, arco em radianos (0 = o da arma), dano, empurrao
struct Estilo { const char* jeito; const char* l1, * l2, * l3; /* as tres linhas que explicam */ int n; PassoG s[4], arr, carga; int peso; /* 0 leve, 1 media, 2 pesada */ }; /* dica: linha "\3" + letra do tipo vira a fila de desenhos da sequencia */
const Estilo& estiloDe(int t); int armaIdx(int t); /* 0 a 25, ou -1 */ int armaTipoDe(int idx); inline bool deLutaT(int t) { return armaIdx(t) >= 0; }
void golpeComeca(int t, bool rolou); float golpeTempo(); // escolhe o golpe da vez; tempo e o multiplicador da duracao
int golpeMelee(int t, const Item& it, V3 o, int el, float W, Col c, float& R, float& A); // golpe de perto: devolve quantos acertou
bool golpeTiro(int t, const Item& it, V3 o, int el, float W, Col c);                      // golpe de quem atira
bool golpeCarrega(int t, bool pode, bool seg, bool esq, float dt); bool golpeTensa(); float golpePasso(); // segurar o botao direito; enquanto arma, o heroi anda mais devagar
void golpeTick(float dt); void golpeZera(); void golpeRolou(); void golpePassoTeste(int t, int n); void golpePainel(); void golpeDesenha(); void golpeAmortece(float& d, V3 from, Mob* src);
void golpeRastro(const AnimIn& a, const HRig& rg, V3 p, float esc, const M4& mao, int malha); // rastro da lamina, chamado por quem desenha o heroi
void armaViva(const Item& it, const M4& h, int malha); // enfeite.cpp: brasa, chama e forma desperta na mao
void golpeIcone(int ak, float x, float y, Col c, bool fim); void golpeIcones(int t, float x, float y); // desenho pequeno de cada golpe
std::string nomeAdj(int t, const char* m, const char* f); /* nomes.cpp: genero e numero do prefixo */ std::string golpePeso(int t); std::string golpeResumo(int t); std::string golpeMaestria(int t); void mestreDa(int t, int nivel); /* t < 0: todas */ // maestria.cpp: as duas linhas da dica da arma e o menu livre
bool golpeFim(); bool golpeCheio(); int golpeDado(); /* 0 comum, 1 arrancada, 2 ultimo, 3 carregado */ void golpeNota(); bool golpeFora(int mesh); float golpeMul(const Mob& m, const Hit& h); void golpeEq(int i, float eq, float gr); /* so nos testes */ bool golpeCargaVoa(int t, const Item& it, V3 o, int el, float W, Col c);
// armas.cpp: pecas que os golpes usam
void armaNota(V3 p, Col c, float som); void tufaoSolto(V3 p, V3 v, float r, float dur, float W, int el, Col c); void armaMarca(u32 id, float t, float k);
// lendas.cpp: as doze lendarias de saque da 2.0
int lendaDe(const Item& it); const char* lendaCostume(const Item& it); void lendaAcertou(Mob& m, const Hit& h, float d, bool crit); void lendaQuadro(float dt); void lendaDesenha(); void lendaRolou(bool perf); void lendaApanhou(float& d, Mob* q, int el); void lendaZera(); void lendaMao(const M4& h);
// maestria.cpp
int maestria(int t); void mestreTeste(int n); int mestreEscolha(int t); inline bool mestrePassivo(int t) { return maestria(t) >= 8; }
bool mestreDesperta(const Item& it); void mestreTick(float dt); void mestrePainel(); float mestrePagina(float x, float y, float w, float h); struct Ar; void mestreZera(); void mestreIo(Ar& a); void mestreLimpa(); float mestreMul(const Mob& m, const Hit& h); float mestreCrit(const Mob& m); float mestreRitmo(); float mestrePasso(); void mestreAmortece(float& d, Mob* q); void mestreGolpe(int t); void mestreFechou(int t); void mestreAcorde(int notas); bool mestreMoral();
void mestreAcertou(Mob& m, const Hit& h, float d, bool crit); void mestreMorreu(Mob& m); void mestreRolou(bool perf); float mestreHabW(int t); float mestreHabAr(int t); float mestreHabCd(int t); void mestreHab(int k, int t, float W, Col c);
