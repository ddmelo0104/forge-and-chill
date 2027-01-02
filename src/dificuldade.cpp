// Dificuldade: o comeco fica manso e o mundo aperta aos poucos, pelo nivel de cada criatura. Aqui moram a espera entre curas, a folga depois de apanhar,
// quantos atacam de uma vez, os de elite, o respiro dos chefes e o fardo: a parte da mochila que fica onde o heroi caiu, e que da para voltar e buscar.
#include "avisos.h"
#include "game.h"
#include "art.h"
#include <algorithm>
#include <cmath>

static int modo() { return clampT(G.set.diff, 0, 2); }
// 0 ate o nivel 4, 1 por volta do nivel 20, para de crescer perto do 30
float aperto(int nivel) { static const float k[3] = { .30f, 1.f, 1.35f }; return k[modo()] * std::min(1.6f, std::max(0, nivel - 4) / 16.f); }
float corpo2(int nivel) { static const float k[3] = { .2f, .7f, .9f }; return k[modo()] * clampf((nivel - 4) / 6.f); } // do nivel 4 ao 10 as criaturas comuns ganham corpo: um golpe so nao limpa mais o bando
bool aprendiz() { return G.bosses == 0 && G.day <= 7; } // ate o primeiro chefe, ou uma semana: queda barata e cura rapida
float esperaCura(bool pocao) { static const float a[3][2] = { { 2.f, 1.2f }, { 5.f, 2.5f }, { 7.f, 3.5f } }; const float t = a[modo()][pocao ? 0 : 1]; return aprendiz() ? t * .5f : t; }
float folgaGolpe(const Mob* m) { static const float a[3] = { .60f, .55f, .50f }, b[3] = { .55f, .42f, .34f }; return lerpf(a[modo()], b[modo()], std::min(1.f, std::max(0, (m ? m->lvl : 1) - 4) / 16.f)); }
int vezDeAtacar(const Mob& m) { return 2 + modo() + (modo() ? (m.lvl >= 10) + (m.lvl >= 22) : m.lvl >= 24); }
float chanceElite(int nivel, bool noite) { return std::min(.16f, (.05f + .055f * aperto(nivel)) * (noite && nivel > 4 ? 1.35f : 1.f)); }
float respiroChefe(const Mob& m) { return 1 - .24f * std::min(1.25f, aperto(m.lvl)); } // multiplica a pausa entre os golpes
// ---------- fardo ----------
static bool leva(const Item& q) { if (!q.ok() || q.type || q.n < 2) return false; const int k = itemDef(q.id).kind; return (k == IK_MAT || k == IK_ORE || k == IK_INGOT || k == IK_GEM) && !temaDoMat(q.id); } // despojo de chefe, ferramenta, arma, comida e chave ficam com o dono
static bool some(const Layer& l) { if (!l.persistent) return true; if (ehMasm(l.id)) { const Masm* q = masmDe(l.id); return !q || !q->fixa; } return false; } // lugar que nao vai estar la na volta
string deixaFardo() { // na queda: devolve o recado
    const int d = modo(); const bool manso = d == 0 || aprendiz(); const i64 moedas = P.coins * (d == 0 ? 5 : manso ? 8 : d == 1 ? 20 : 30) / 100; if (livre::on.deus || livre::on.gratis) return "Você acorda em casa, inteiro.";
    P.coins -= moedas; if (manso) return moedas > 0 ? fmt("Você acorda em casa. %d moedas ficaram pelo caminho.", (int)moedas) : "Você acorda em casa, inteiro.";
    Fardo f; f.tem = 1; f.moedas = moedas; f.dia = G.day; for (auto& q : P.inv) if (leva(q)) { const int n = std::max(1, q.n * (d == 1 ? 30 : 50) / 100); Item o = q; o.n = n; q.n -= n; f.it.push_back(o); }
    Layer* l = G.cur; int cam = l->id; V3 p = P.p; for (int k = 0; k < 4 && some(*l) && l->exitLayer >= 0; k++) { p = l->exitPos; cam = l->exitLayer; l = getLayer(cam); } if (some(*l)) { const int cs = LID_DUNGEON + 8; Layer* c = G.cur->kind == LK_ABYSS ? getLayer(cs) : nullptr; cam = 0; l = getLayer(0); p = G.W.spawn; if (c && c->id == cs) for (auto& q : c->ents) if (q.second.kind == TE_STAIRS && q.second.a >= LID_ABYSS) { cam = cs; l = c; p = V3(q.first % c->w + .5f, 0, q.first / c->w + 2.5f); break; } /* caiu no Abismo: o fardo sobe ate a boca do portal */ }
    Rng r(G.seed + G.day); V3 o; if (nearFree(*l, p, cam == G.cur->id ? 0.f : 1.2f, 5, r, o) || nearFree(*l, p, 0, 12, r, o)) p = o; f.camada = cam; f.p = V3(p.x, groundY(*l, ifloor(p.x), ifloor(p.z)), p.z);
    if (moedas <= 0 && f.it.empty()) return "Você acorda em casa, inteiro."; const bool velho = G.fardo.tem; G.fardo = f; const string onde = cam ? l->name : string(regionName(l->reg(ifloor(p.x), ifloor(p.z)))); return fmt(velho ? "Seu fardo ficou onde você caiu: %s. O anterior, o breu levou." : "Seu fardo ficou onde você caiu: %s. Volte para buscar.", onde.c_str());
}
string fardoDiz() { int n = 0; for (auto& q : G.fardo.it) n += q.n; return fmt("Seu fardo\n%d moedas e %d coisas\nEncoste nele para pegar", (int)G.fardo.moedas, n); }
bool fardoOnde(int camada, V3& p) { if (!G.fardo.tem || G.fardo.camada != camada) return false; p = G.fardo.p; return true; }
static void pegaFardo() {
    Fardo& f = G.fardo; int n = 0; for (size_t i = 0; i < f.it.size();) { const int a = f.it[i].n; if (addItem(P.inv, f.it[i], invN())) { n += a; f.it.erase(f.it.begin() + i); } else { n += a - std::max(0, f.it[i].n); i++; } } const i64 m = f.moedas; P.coins += m; f.moedas = 0;
    if (n || m) { const V3 c = f.p + V3(0, .5f, 0); fx::ring(f.p, 1.6f, hex(0xffc060), .5f, .16f); fx::burst(c, 26, hex(0xfff0b0), hex(0xe08030), 3.4f, 4, .7f, PT_STAR, true); fx::flash(c, hex(0xffc870), 5, .25f); snd::ui("shrine", .8f); snd::play("coin", f.p); avisos::noticia(n && m ? fmt("Fardo recuperado: %d coisas e %d moedas", n, (int)m) : n ? fmt("Fardo recuperado: %d coisas", n) : fmt("Fardo recuperado: %d moedas", (int)m)); }
    if (f.it.empty()) f = Fardo(); else { static float av = -99; if (G.t - av > 6 || G.t < av) { av = G.t; toast("Mochila cheia: o resto do fardo espera aqui"); } }
}
void fardoTick(float dt) { V3 p; if (!G.cur || P.dead >= 0 || G.transF || !fardoOnde(G.cur->id, p)) return; const float d = distXZ(P.p, p); if (d < 1.1f && std::fabs(P.p.y - p.y) < 1.6f) pegaFardo(); if (d < 26 && grng.chance(dt * 9)) { auto& q = fx::add(p + V3(grng.f(-.3f, .3f), .3f, grng.f(-.3f, .3f)), V3(0, grng.f(.7f, 1.5f), 0), grng.f(1.2f, 2.2f), 3, hex(0xffe0a0), hex(0xe07020), PT_SQ, true); q.drag = .2f; } }
static int fardoM() { // trouxa de couro com a manta enrolada, a picareta atravessada e uma brasa no no
    static int id = -1; if (id >= 0) return id; MB m; m.tex(MT_CLOTH).mat(MC_SOFT).col(0x7a5230).lathe({ { .02f, 0 }, { .30f, .03f }, { .37f, .17f }, { .33f, .34f }, { .17f, .47f }, { .08f, .51f } }, 9); m.col(0x5e3c22).lathe({ { .08f, .51f }, { .17f, .58f }, { .13f, .65f }, { .02f, .60f } }, 8); m.tex(MT_NONE).col(0xd8b060).torus(V3(0, .51f, 0), V3(0, 1, 0), .095f, .028f, 9, 5);
    m.tex(MT_CLOTH).col(0x8c3a34).cyl(V3(-.34f, .12f, -.24f), V3(.34f, .12f, -.24f), .12f, .12f, 8); m.col(0xd8b060).cyl(V3(-.20f, .12f, -.24f), V3(-.15f, .12f, -.24f), .128f, .128f, 8).cyl(V3(.15f, .12f, -.24f), V3(.20f, .12f, -.24f), .128f, .128f, 8); m.tex(MT_BARK).col(0x6a4a2c).cyl(V3(.36f, .02f, .16f), V3(.06f, .86f, .04f), .030f, .030f, 6); m.tex(MT_METAL).mat(MC_METAL).col(0xa8b0bc).tube({ V3(-.16f, .70f, .02f), V3(.07f, .88f, .04f), V3(.32f, .82f, .06f) }, { .012f, .042f, .012f }, 5);
    m.tex(MT_NONE).mat(MC_SOFT).col(0xffb050, 1.6f).ell(V3(0, .52f, .10f), V3(.05f, .05f, .05f), 7, 5); id = gfx::addMesh(m.v); return id;
}
void fardoDesenha() { V3 p; if (!G.cur || !fardoOnde(G.cur->id, p) || distXZ(P.p, p) > 40) return; const float b = .5f + .5f * std::sin(G.t * 2.4f); gfx::inst(fardoM(), p, .5f, 1.45f, Col(), -1, 0, 0, 1, .10f + .12f * b); gfx::shadowBlob(p, .42f, .8f); gfx::light(p + V3(0, .8f, .2f), V3(1.f, .62f, .28f) * (1.1f + .25f * b), 5.f, false); }
