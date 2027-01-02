// Vida da 2.0: fauna, lugares pequenos e acontecimentos no caminho
#include "vida.h"
#include "lugares.h"
#include "fauna.h"
#include "ar.h"
Layer& genSup(Gen& g); WorldInfo& genMundo(Gen& g); // gen.cpp
namespace vida {
static vector<int> N, U; int& conta(int i) { if ((int)N.size() <= i) N.resize(i + 1, 0); return N[i]; } int& usos(int i) { if ((int)U.size() <= i) U.resize(i + 1, 0); return U[i]; }
bool algoVivo() { return false; } int cenasVistas() { return 0; } void zeraConta() {} string resumo() { return ""; }
static void io(Ar& a) { auto v = [&](vector<int>& q) { a.vec(q, [&](int& x) { a& x; }); }; v(N); v(U); }
static void zera() { N.clear(); U.clear(); lug::zera(); fauna::zera(); }
static void quadro(float dt) { provaQuadro(dt); if (!G.cur) return; lug::quadro(dt); fauna::quadro(dt); }
static void desenha() { lug::desenha(); fauna::desenha(); }
static void objetos() { lug::objetos(); provaComandos(); }
static void gera(Gen& g, int passo) { if (passo == 2) lug::semeia(genSup(g), genMundo(g), genMundo(g).seed + 5151, false); }
}
Frente frenteVida() { Frente f; f.nome = "vida"; f.objetos = vida::objetos; f.quadro = vida::quadro; f.criaturas = fauna::criaturas; f.desenha = vida::desenha; f.io = vida::io; f.zera = vida::zera; f.rotulo = lug::rotulo; f.usa = lug::usa; f.gera = vida::gera; return f; }
