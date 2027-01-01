// Saque (base): o suficiente para as outras frentes trabalharem; a frente "saque" troca o miolo mantendo saque.h
#include "frentes.h"
#include "saque.h"
namespace saque {
static const char* CH[BAUS] = { "bau_t","bau_ferro","bau_ferro","bau_ouro","bau_t","bau_t","bau_ferro","bau_ferro","bau_breu","bau_breu","bau_ouro" };
bool poe(Layer& l, int x, int z, int bau, int nivel, int reg, int, u32) { if (!l.in(x, z)) return false; const u32 i = l.idx(x, z); if (l.blk[i] || l.obj[i]) return false; l.obj[i] = (u16)objId(CH[clampT(bau, 0, BAUS - 1)]); TileEnt& e = l.ents[i]; e = TileEnt(); e.kind = TE_CHEST; e.a = clampT(1 + (nivel - 1) / 3, 1, 11); e.b = reg; l.touch(x, z, 1); l.mark(x, z); return true; }
vector<Item> rola(int, int bau, int nivel, int reg, Rng& r) { return chestLoot(clampT(1 + (nivel - 1) / 3, 1, 11), reg, r, bau >= RUNICO ? 4 : bau >= OURO ? 3 : bau >= FERRO ? 2 : 1); }
void mostra(const string& t, const vector<Item>& v, int m, V3 p) { if (m > 0) dropCoins(p, m); for (auto& i : v) dropItem(p, i, 1.1f); toast(t); }
void escolha(const string& t, const vector<Item>& v, V3 p) { if (v.empty()) return; int k = 0; for (size_t i = 1; i < v.size(); i++) if (itemValue(v[i]) > itemValue(v[k])) k = (int)i; dropItem(p, v[k]); toast(t); }
}
