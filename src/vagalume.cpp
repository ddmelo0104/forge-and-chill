// Noite dos Vaga-lumes: um enxame chama o heroi de pouso em pouso; no setimo, mostra o que guardava
#include "game.h"
#include "gen.h"
#include "gfx.h"
#include "objs.h"
#include "tex.h"
namespace {
const int POUSOS = 7; V3 pos, alvo; int salto = 0; float pausa = 5, giro = 0, parado = 0, rumo = 0; bool vivo = false, acabou = false;
bool acha(V3 de, float r0, float r1, V3& q) { Layer& l = *G.cur; vector<V3> cam; for (int t = 0; t < 24; t++) { const float a = rumo + grng.f(-1.f, 1.f) * (1 + t * .13f); V3 c = de + fwd(a) * grng.f(r0, r1); if (!nearFree(l, c, 0, 2.5f, grng, c)) continue; const int x = ifloor(c.x), z = ifloor(c.z); if (!l.in(x, z) || (l.flag[l.idx(x, z)] & CF_SAFE) || isLiquid(l.g(x, z)) || !findPath(l, P.p, c, cam, 2600)) continue; rumo = a; q = c; return true; } return false; }
void pousou() {
    Layer& l = *G.cur; const int reg = l.reg(ifloor(pos.x), ifloor(pos.z)), tier = std::max(1, regionTier(regSup(reg), 0)); salto++; parado = 0; snd::play("crystal", pos, .6f, .86f + salto * .07f); fx::ring(pos, 1.3f, hex(0xc8f060)); fx::burst(pos + V3(0, .9f, 0), 20, hex(0xf0ffa0), hex(0x6a9a20), 2.6f, .6f, 1.1f, PT_SQ, true); gainXp(SK_COLETA, 5.f + tier * 2);
    if (salto >= POUSOS) {
        vivo = false; acabou = true; G.conta[8]++; banner("Boa companhia", "O enxame mostra o que guardava", hex(0xd8f080)); snd::ui("shrine"); fx::pillar(pos, .8f, 5, hex(0xc8f060), 1); vector<Item> v = chestLoot(tier + 1, reg, grng, 2); v.push_back(mk("estrela")); int i = 0; for (auto& it : v) { const V3 p = pos; later(.25f + i * .13f, [p, it] { dropItem(p, it, 1.1f); snd::play("pop", p, .6f, 1 + grng.f(-.1f, .2f)); }); i++; } gainXp(SK_COLETA, 30.f + tier * 8); return; }
    if (salto % 3 == 1) dropCoins(pos, 10 + tier * 9); else dropItem(pos, mk(salto % 3 == 2 ? "po_astral" : "essencia")); if (salto == 1) toast("O enxame segue adiante e espera por você"); if (salto == 4) { addBuff(BF_SORTE, 300); toast("Metade do caminho. A sorte veio junto"); }
    V3 q; if (acha(pos, 10, 17, q)) { alvo = q; return; } rumo += PIF; if (acha(pos, 5, 11, q)) alvo = q; else { vivo = false; pausa = 2; }
}
}
void vagaZera() { vivo = acabou = false; salto = 0; pausa = 5; }
bool vagaOnde(V3& p) { if (!vivo || G.event != EV_VAGA) return false; p = pos; return true; }
void vagaTick(float dt) {
    giro += dt; if (G.event != EV_VAGA) { vagaZera(); return; } if (!G.cur || G.cur->id != 0 || P.dead >= 0 || acabou) return;
    if (!vivo) { pausa -= dt; if (pausa > 0) return; pausa = 4; rumo = P.yaw; V3 q; if (!acha(P.p, 6, 10, q)) return; pos = alvo = q; vivo = true; parado = 0; snd::play("spirit", pos, .5f, 1.5f); if (!salto) toast("Um enxame pisca ali perto. Parece um convite"); return; }
    const float d = distXZ(pos, alvo); if (d > .2f) { const V3 u = norm(V3(alvo.x - pos.x, 0, alvo.z - pos.z)); pos = pos + u * std::min(d, dt * 6.5f); pos.y = damp(pos.y, floorAt(*G.cur, pos.x, pos.z), 6, dt); parado = 0; if (grng.chance(dt * 40)) fx::add(pos + V3(grng.f(-.4f, .4f), grng.f(.5f, 1.4f), grng.f(-.4f, .4f)), V3(0, .15f, 0), .9f, 2.6f, hex(0xe8ff90), hex(0x5a8a20), PT_SQ, true); return; }
    parado += dt; pos.y = floorAt(*G.cur, pos.x, pos.z); const float eu = distXZ(P.p, pos); if (eu > 44) { vivo = false; pausa = 1; return; } if (parado > .4f && eu < 1.7f) pousou();
}
void vagaDesenha() {
    if (G.event != EV_VAGA || !G.cur || G.cur->id != 0) return; const Col a = hex(0x5a8a20), b = hex(0xeaff90); auto pisca = [&](V3 q, float f) { const float k = .5f + .5f * std::sin(giro * 4.2f + f * 6.28f); if (k > .12f) gfx::part(q, k > .6f ? 2.8f : 1.8f, mix(a, b, k), PT_SQ, true); };
    if (vivo) { for (int i = 0; i < 30; i++) { const float g = giro * (.9f + (i % 5) * .21f) + i * 2.4f, r = .22f + .72f * std::fabs(std::sin(giro * .6f + i * 1.7f)); pisca(pos + V3(std::sin(g) * r, .45f + 1.05f * (i % 7) / 6.f + .15f * std::sin(giro * 2.1f + i), std::cos(g) * r), i * .37f); } gfx::light(pos + V3(0, 1.1f, 0), V3(.66f, .84f, .28f) * (1.15f + .15f * std::sin(giro * 3)), 5.5f, false); }
    const Layer& l = *G.cur; const int cx = ifloor(G.cam.x / 4), cz = ifloor(G.cam.z / 4); for (int j = -5; j <= 5; j++) for (int i = -6; i <= 6; i++) { const u32 h = hash2(cx + i, cz + j, 77); if (h % 5 > 1) continue; const float f = (h >> 8 & 255) / 255.f, g = (h >> 16 & 255) / 255.f; V3 q((cx + i + f) * 4 + std::sin(giro * .5f + f * 9) * 1.1f, 0, (cz + j + g) * 4 + std::cos(giro * .43f + g * 9) * 1.1f); if (!l.in(ifloor(q.x), ifloor(q.z)) || l.b(ifloor(q.x), ifloor(q.z))) continue; q.y = floorAt(l, q.x, q.z) + .6f + .5f * f + .22f * std::sin(giro * 1.3f + g * 7); pisca(q, f + g); }
}
