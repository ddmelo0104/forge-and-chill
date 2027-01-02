// Miolo da frente saque: o que os arquivos dela dividem entre si. As outras frentes so precisam de saque.h
#pragma once
#include "frentes.h"
#include "saque.h"
#include "mesh.h"
struct ObjDef;
namespace saque {
// ---------- baus ----------
struct BauDef { const char* nome; const char* chave; u32 luz; float raio; float W, H, D, esc; };
extern const BauDef BD[BAUS];
MB corpo(int b); MB tampa(int b); MB recheio(int b); MB sarcCorpo(); MB sarcTampa(); MB cadeadoM(); MB gazuaM(); MB pedestalEscolha(); MB dentesMimico(int b);
// TileEnt de bau do mundo: kind = TE_CHEST, a = nivel do sorteio (0: movel de casa), b = regiao, c = 0 fechado | 1 vazio | 2 aberto com sobra (em items), d = 0, s = marca da masmorra. O resto vai empacotado em t, que bau nunca usou; t = 0 e bau antigo: sai da chave, da regiao e da celula
struct Arca { int tipo = 0, fecho = 0, passo = 0, sem = 0; bool bicho = false, esp = false; }; // passo: pinos ou runas ja vencidos | guarda: 1 = vigias acordados. esp = espolio (some quando esvazia)
Arca leArca(const Layer& l, int x, int z, const TileEnt& e); void gravaArca(TileEnt& e, const Arca& a);
bool bauNosso(const ObjDef& d, const TileEnt* e); bool usaBau(Layer& l, int x, int z, const ObjDef& d, TileEnt& e); string rotuloBau(Layer& l, int x, int z, const ObjDef& d, TileEnt& e); string nomeBau(const Layer& l, int x, int z, const TileEnt& e); string origem(const Layer& l, int x, int z);
void abreBau(Layer& l, int x, int z, TileEnt& e, const Arca& a); void acordaVigias(Layer& l, int x, int z, TileEnt& e, Arca a); void sobraMudou(Layer& l, int x, int z, TileEnt& e); void arromba(Layer& l, int x, int z); void solta(Layer& l, int x, int z); // solta: o fecho cedeu
bool desenhaBau(Layer& l, int x, int z, const ObjDef& d, TileEnt& e, V3 p, float yw, float s, bool foco, float shake, float flash, float noite); void mundoQuadro(float dt); void mundoDesenha(); void nomesNoChao(); void mundoZera();
int moedasDe(int fonte, int bau, int nivel, Rng& r); vector<Item> rolaCom(int fonte, int bau, int nivel, int reg, Rng& r, float sorte, int garante, bool principal); void ordena(vector<Item>& v); void junta(vector<Item>& v); float peso(const Item& it); // garante: 0 nada, 1 raro ou melhor, 2 reliquia
int garantia(int total, int semRel, int semRaro); /* azar tem prazo: 2 = reliquia, 1 = raro ou melhor; total ja conta este bau */ int prazoRel(); Item unica(int t, Rng& r); void cabe8(vector<Item>& v, int& moedas); int tipoDe(int antigo, int t, int reg, float h, float h2, bool casa); int tema(int reg, float h); void espolio(Mob& m, vector<Item>& v, int moedas); // elite e chefe
bool cabe(const Item& it); int quantoCabe(const Item& it); void recebe(const Item& it, bool quieto = false); // recebe: reliquia vai para a colecao, o resto para a mochila
bool ehTumba(const string& chave); string tipoItem(const Item& it); int melhora(const Item& it, int& pct); extern const char* RARO[6]; extern const u32 RCOR[6]; void somRaro(int ra, float vol = 1);
// ---------- o que vai para a gravacao ----------
struct Espera { string titulo; vector<Item> op; int camada = 0, x = 0, z = 0; };
constexpr int RELS = 64, CONJ = 16;
struct Meu { int abertos[BAUS] = {}, total = 0; u8 rel[RELS] = {}, vista[RELS] = {}; int enc[3] = { -1, -1, -1 }; u32 pecas[CONJ] = {}; int semRaro = 0, semRel = 0; Item melhor; string onde; vector<Espera> espera; u32 premios = 0; int conta[16] = {}; float num[8] = {}; };
extern Meu M;
// ---------- reliquias ----------
struct RelDef { const char* chave,* nome,* hist; u8 raro; u32 regs; u16 baus; u32 c, c2; string (*faz)(int lv); }; // faz: o que ela faz naquele nivel, em uma frase
extern const vector<RelDef> REL; int relItem(int r); int relNivel(int r); bool relUsa(int r); int relSorteia(int reg, int bau, Rng& r, bool principal, int raroMin = 0); void relGanha(int r, bool quieto = false); void relPoe(int vaga, int r); void relZera(); string relOnde(int r);
void relAtributos(Stats& s); void relAcertou(Mob& m, const Hit& h, float dano, bool crit); void relApanhou(float& dano, Mob* quem, int elem); void relRolou(bool perfeita); void relMorreu(Mob& m); void relCavou(Layer& l, int x, int z, int bloco, int metal); void relQuebrou(Layer& l, int x, int z, const ObjDef& d); void relQuadro(float dt); void relDesenha(); void relPainel(); void relDia(); void relBau(vector<Item>& v, int& moedas, Rng& r, int bau, int nivel, int reg); void relItens();
// ---------- conjuntos ----------
struct PecaC { u8 tipo; const char* nome; }; struct ConjDef { const char* chave,* nome; u32 regs; u16 baus; u32 cor; const char* mA,* mB; int gema; PecaC p[5]; const char* b2,* b3,* b4; const char* pista; };
extern const vector<ConjDef> CJ; int conjDe(const Item& it); Item conjPeca(int k, int peca, int tier, Rng& r); float refForja(int tipo, int tier); void doseia(Item& it, int t); /* peca de saque nasce perto da forjada, nunca muito acima */ /* dano ou defesa media da peca forjada excelente daquele nivel */ int conjSorteia(int reg, int bau, Rng& r, bool principal); int conjVeste(int k); void conjVista(const Item& it); void conjDica(const Item& it, vector<std::pair<string, Col>>& L);
void conjAtributos(Stats& s); void conjAcertou(Mob& m, const Hit& h, float dano, bool crit); void conjApanhou(float& dano, Mob* quem, int elem); void conjRolou(bool perfeita); void conjMorreu(Mob& m); void conjQuadro(float dt); void conjDesenha(); void conjZera();
// ---------- telas ----------
bool telaBau(); bool telaGazua(); bool telaEscolha(); void telaZera(); void cartaoQuadro(float dt); void cartaoPainel(); bool telaAberta(); void abreTela(Layer& l, int x, int z, bool nova, int moedas); void abreFecho(Layer& l, int x, int z); void moldura(float x, float y, float w, float h, int ra, float k, float t); void carta(const Item& it, float x, float y, float w, float h, float k, bool grande, bool sobre);
void encaixes(float x, float y); // mochila: tres vagas de reliquia
bool telaBancada(); void diarioPronto(); void diarioDev(); void premiosQuadro(float dt); int nivelMeu(); void provaDev(); void provaQuadro(float dt); // saque_diario.cpp e saque_prova.cpp
}
struct Loot;
namespace saque { void tampaMexe(int camada, int x, int z); void caiDoCeu(int camada, int x, int z); int raroChao(const Item& it, Col& c); bool doMarco(Layer& l, int x, int z); void alfinete(float x, float y, int ra, Col c, int a); void feixe(const Loot& l, int ra, Col c); void brilhoChao(const Loot& l, Col c); MB fechado(int b); bool mobDeBau(Mob& m); extern bool g_nomes; }
namespace saque { bool perigo(); string rotuloPedestal(int x, int z); bool usaPedestal(int x, int z); void fechoZera(); void abreAchado(const string& titulo, const string& lugar, const vector<Item>& v, int moedas); void relDica(const Item& it, vector<std::pair<string, Col>>& L); }
namespace ui { void tipDoca(int lado, float teto, float chao); } // ui.cpp: lado -1 esquerda, 1 direita; a dica fica entre teto e chao
