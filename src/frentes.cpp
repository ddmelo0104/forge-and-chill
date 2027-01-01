// Quem chama as frentes da 2.0, sempre na mesma ordem. Frente nova entra no fim: a ordem tambem e a dos blocos no salvamento.
#include "frentes.h"
Frente frenteSaque(), frenteArmas(), frenteMasm(), frenteMinas(), frenteMapa(), frenteVida();
static const vector<Frente>& todas() { static const vector<Frente> v = { frenteSaque(), frenteArmas(), frenteMasm(), frenteMinas(), frenteMapa(), frenteVida() }; return v; }
namespace frentes {
#define CADA(g, ...) for (auto& f : todas()) if (f.g) f.g(__VA_ARGS__)
    void objetos() { CADA(objetos); } void itens() { CADA(itens); } void receitas() { CADA(receitas); } void criaturas() { CADA(criaturas); } void zera() { CADA(zera); } void pronto() { CADA(pronto); } void entrou(Layer& l) { CADA(entrou, l); } void dia() { CADA(dia); }
    void quadro(float dt) { for (auto& f : todas()) if (f.quadro) { f.quadro(dt); if (!G.cur) return; } } void desenha() { CADA(desenha); } void painel() { CADA(painel); } void atributos(Stats& s) { CADA(atributos, s); } void acertou(Mob& m, const Hit& h, float d, bool c) { CADA(acertou, m, h, d, c); } void apanhou(float& d, Mob* q, int e) { CADA(apanhou, d, q, e); } void rolou(bool p) { CADA(rolou, p); } void morreu(Mob& m) { CADA(morreu, m); }
    void quebrou(Layer& l, int x, int z, const ObjDef& d) { CADA(quebrou, l, x, z, d); } void cavou(Layer& l, int x, int z, int b, int m) { CADA(cavou, l, x, z, b, m); } void gera(Gen& g, int p) { CADA(gera, g, p); }
#undef CADA
    bool tela(int sc) { for (auto& f : todas()) if (f.tela && f.tela(sc)) return true; return false; }
    static const Frente* dona(const ObjDef& d) { const int i = d.inter - IN_SAQUE; return i >= 0 && i < (int)todas().size() ? &todas()[i] : nullptr; }
    string rotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e) { const Frente* f = dona(d); return f && f->rotulo ? f->rotulo(l, x, z, d, e) : ""; }
    bool usa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e) { const Frente* f = dona(d); return f && f->usa && f->usa(l, x, z, d, e); }
    void io(Ar& a) { // um bloco com tamanho para cada frente: o que uma muda nao desalinha as outras
        for (auto& f : todas()) { Ar s; s.wr = a.wr; u32 n = 0; if (a.wr) { if (f.io) f.io(s); n = (u32)s.b.size(); a& n; if (n) a.raw(s.b.data(), n); } else { a& n; if (n > (size_t)(a.e - a.p)) { n = 0; a.bad = true; } s.p = a.p; s.e = a.p + n; if (f.io && n) f.io(s); a.p += n; } }
    }
}
vector<AcaoLivre>& acoesLivres() { static vector<AcaoLivre> v; return v; } vector<Ajuda>& ajudas() { static vector<Ajuda> v; return v; } vector<Pagina>& paginas() { static vector<Pagina> v; return v; }
#ifndef SEM_TESTE
std::map<string, std::function<void(const vector<string>&)>>& comandosDev() { static std::map<string, std::function<void(const vector<string>&)>> m; return m; }
#endif
