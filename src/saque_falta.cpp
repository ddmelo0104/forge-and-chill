// provisorio: some quando reliquias, conjuntos, fechos e escolha entrarem
#include "saque_int.h"
namespace saque {
const vector<RelDef> REL; int relDe(int) { return -1; } int relItem(int) { return 0; } int relNivel(int) { return 0; } bool relUsa(int) { return false; } int relSorteia(int, int, Rng&, bool, int) { return -1; } void relGanha(int, bool) {} void relPoe(int, int) {} void relZera() {} string relOnde(int) { return ""; } MB malhaItem(int) { return gazuaM(); }
void relAtributos(Stats&) {} void relAcertou(Mob&, const Hit&, float, bool) {} void relApanhou(float&, Mob*, int) {} void relRolou(bool) {} void relMorreu(Mob&) {} void relCavou(Layer&, int, int, int, int) {} void relQuebrou(Layer&, int, int, const ObjDef&) {} void relQuadro(float) {} void relDesenha() {} void relPainel() {} void relDia() {} void relBau(vector<Item>&, int&, Rng&, int, int, int) {} void relItens() {}
const vector<ConjDef> CJ; int conjDe(const Item&) { return -1; } Item conjPeca(int, int, int, Rng&) { return Item(); } int conjSorteia(int, int, Rng&, bool) { return -1; } int conjVeste(int) { return 0; } void conjVista(const Item&) {} void conjDica(const Item&, vector<std::pair<string, Col>>&) {}
void conjAtributos(Stats&) {} void conjAcertou(Mob&, const Hit&, float, bool) {} void conjApanhou(float&, Mob*, int) {} void conjRolou(bool) {} void conjMorreu(Mob&) {} void conjQuadro(float) {} void conjDesenha() {} void conjZera() {}
bool telaGazua() { return false; } bool telaEscolha() { return false; } void cartaoQuadro(float) {} void cartaoPainel() {} void abreFecho(Layer& l, int x, int z) { solta(l, x, z); } float paginaTesouros(float, float, float, float) { return 0; } void encaixes(float, float) {}
void mostra(const string& titulo, const vector<Item>& itens, int moedas, V3 onde) { (void)titulo; P.coins += moedas; for (auto& i : itens) { if (quantoCabe(i) >= i.n) recebe(i); else dropItem(onde, i, 1); } }
bool escolha(const string& titulo, const vector<Item>& op) { Espera e; e.titulo = titulo; e.op = op; if (G.cur) { e.camada = G.cur->id; e.x = ifloor(P.p.x); e.z = ifloor(P.p.z); } M.espera.push_back(e); return true; }
}
