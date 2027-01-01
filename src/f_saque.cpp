// Saque da 2.0: tipos de bau, tela do bau, raridade, reliquias e conjuntos
#include "frentes.h"
#include "saque_int.h"
#include "raylib.h"
#include "rlgl.h"
static void medeVelho() {
    for (int rich = 1; rich <= 4; rich++) for (int t : { 1, 2, 3, 4, 5, 6, 8, 10, 12 }) { double vt = 0, vp = 0, n = 0, lixo = 0, mo = 0, un = 0, eq = 0; Rng r(99 + t * 7 + rich); for (int k = 0; k < 2000; k++) { vector<Item> v = chestLoot(t, R_VALE, r, rich); double a = 0; for (auto& i : v) { double x = (double)itemValue(i) * i.n; a += x; n++; if (i.type) { vp += x; eq++; } if (i.uniq) un++; if (!i.type && itemRarity(i) <= 1) lixo++; } vt += a; mo += (12 + r.i(0, 10)) * std::pow(1.42, t - 1) * rich; }
        logf("velho rich %d nivel %2d: valor %7.0f (pecas %6.0f) moedas %6.0f  itens %.1f  lixo %.1f  pecas %.2f unicas %.3f", rich, t, vt / 2000, vp / 2000, mo / 2000, n / 2000, lixo / 2000, eq / 2000, un / 2000); }
}
static void objetos() {
#ifndef SEM_TESTE
    comandosDev()["folha"] = [](const vector<string>& a) { // folha de prova: os onze baus fechados, meio abertos e abertos
        const int S = 190, C = 6, nl = 4; Image im = GenImageColor(S * C, S * nl, Color{ 26, 22, 30, 255 }); ImageFormat(&im, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8); u8* D = (u8*)im.data; for (int i = 0; i < 22; i++) { const int b = i % 11; const bool ab = i >= 11; const auto& q = saque::BD[b]; vector<Vtx> v = saque::corpo(b).v, t = saque::tampa(b).v; M4 k = M4::T(V3(0, q.H, -q.D * .5f)) * M4::RX(ab ? -1.9f : 0); for (auto& e : t) { V3 p = k.pt(V3(e.x, e.y, e.z)), n = k.dir(V3(e.nx, e.ny, e.nz)); e.x = p.x; e.y = p.y; e.z = p.z; e.nx = (i8)n.x; e.ny = (i8)n.y; e.nz = (i8)n.z; } v.insert(v.end(), t.begin(), t.end()); if (ab) { auto r = saque::recheio(b).v; v.insert(v.end(), r.begin(), r.end()); }
            M4 m = M4::S(V3(1.45f, 1.45f, .6f)) * M4::T(V3(0, ab ? -.50f : -.36f, 0)) * M4::RX(.50f) * M4::RY(-.32f); vector<u8> px; rlDrawRenderBatchActive(); gfx::bakeVerts(v, m, S, px); const int ox = (i % 11) % C * S, oy = ((i % 11) / C + (ab ? 2 : 0)) * S; for (int y = 0; y < S; y++) for (int x = 0; x < S; x++) { const u8* s = &px[(y * S + x) * 4]; u8* d = D + ((oy + y) * S * C + ox + x) * 4; for (int c = 0; c < 3; c++) d[c] = (u8)((s[c] * s[3] + d[c] * (255 - s[3])) / 255); } } ExportImage(im, a.size() > 1 ? a[1].c_str() : "folha.png"); UnloadImage(im); };
    comandosDev()["medevelho"] = [](const vector<string>&) { medeVelho(); };
    comandosDev()["bichos"] = [](const vector<string>&) { for (size_t i = 1; i < mons.size(); i++) { const MonDef& d = mons[i]; string r, q; for (u8 k : d.regs) r += fmt("%d ", k); for (auto& e : d.drops) q += fmt("%s*%d-%d@%.2f ", e.item.c_str(), e.a, e.b, e.p); logf("B %s|%s|lv%d ai%d sz%.1f g%d fl%x|%s|%s", d.key.c_str(), d.name.c_str(), d.lvl, d.ai, d.size, d.gold, d.fl, r.c_str(), q.c_str()); } };
#endif
}
Frente frenteSaque() { Frente f; f.nome = "saque"; f.objetos = objetos; return f; }
