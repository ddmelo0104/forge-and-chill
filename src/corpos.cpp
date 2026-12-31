// Corpo dos objetos: o que barra quem anda sai do proprio desenho, medido na altura do corpo do heroi
#include "objs.h"
#include "gfx.h"
// ---------- mancha: as celulas do chao ocupadas pela malha entre duas alturas ----------
Mancha manchaDe(const Vtx* v, u32 n, float y0, float y1) {
    struct Pol { float x[8], z[8]; int k; }; vector<Pol> P; Mancha g; int ax = 1 << 28, az = ax, bx = -ax, bz = -ax; const float E = MANCHA_N * .999f;
    for (u32 i = 0; i + 2 < n; i += 3) { const Vtx* t = v + i; const int mc = t->flags & 7; if ((t->flags & VF_CARD) || mc == MC_FOLIAGE || mc == MC_GRASS || mc == MC_GHOST) continue; /* folha, capim e luz nao seguram ninguem */
        V3 a[8], b[8]; int k = 3; for (int j = 0; j < 3; j++) a[j] = V3(t[j].x, t[j].y, t[j].z);
        for (int lado = 0; lado < 2; lado++) { const float y = lado ? y1 : y0; auto d = [&](V3 p) { return lado ? y - p.y : p.y - y; }; int m = 0; for (int j = 0; j < k; j++) { const V3 p = a[j], q = a[(j + 1) % k]; const float dp = d(p), dq = d(q); if (dp >= 0) b[m++] = p; if ((dp >= 0) != (dq >= 0)) b[m++] = lerp(p, q, dp / (dp - dq)); } k = m; for (int j = 0; j < k; j++) a[j] = b[j]; if (k < 1) break; }
        if (k < 2) continue; Pol p; p.k = k; for (int j = 0; j < k; j++) { p.x[j] = a[j].x * E; p.z[j] = a[j].z * E; ax = std::min(ax, ifloor(p.x[j])); bx = std::max(bx, ifloor(p.x[j])); az = std::min(az, ifloor(p.z[j])); bz = std::max(bz, ifloor(p.z[j])); } P.push_back(p); }
    if (P.empty()) return g; g.x0 = ax - 1; g.z0 = az - 1; g.w = bx - ax + 3; g.h = bz - az + 3; if (g.w > 900 || g.h > 900) return Mancha(); g.m.assign((size_t)g.w * g.h, 0); auto poe = [&](int x, int z) { x -= g.x0; z -= g.z0; if (x >= 0 && z >= 0 && x < g.w && z < g.h) g.m[z * g.w + x] = 1; };
    for (auto& p : P) { float za = 1e9f, zb = -1e9f; for (int j = 0; j < p.k; j++) { const int q = (j + 1) % p.k; const float dx = p.x[q] - p.x[j], dz = p.z[q] - p.z[j]; const int s = std::max(1, (int)std::ceil(std::max(std::fabs(dx), std::fabs(dz)) * 2.5f)); for (int i = 0; i <= s; i++) poe(ifloor(p.x[j] + dx * i / s), ifloor(p.z[j] + dz * i / s)); za = std::min(za, p.z[j]); zb = std::max(zb, p.z[j]); }
        for (int z = ifloor(za); z <= ifloor(zb); z++) { const float c = z + .5f; float xa = 1e9f, xb = -1e9f; for (int j = 0; j < p.k; j++) { const int q = (j + 1) % p.k; if ((p.z[j] <= c) == (p.z[q] <= c)) continue; const float x = p.x[j] + (p.x[q] - p.x[j]) * (c - p.z[j]) / (p.z[q] - p.z[j]); xa = std::min(xa, x); xb = std::max(xb, x); } for (int x = (int)std::ceil(xa - .5f); x <= ifloor(xb - .5f); x++) poe(x, z); } }
    // o miolo cercado conta como cheio: uma caixa e macica mesmo que a malha so tenha a casca
    vector<int> f = { 0 }; g.m[0] = 9; while (f.size()) { const int i = f.back(); f.pop_back(); const int x = i % g.w, z = i / g.w; auto vai = [&](int X, int Z) { if (X < 0 || Z < 0 || X >= g.w || Z >= g.h || g.m[Z * g.w + X]) return; g.m[Z * g.w + X] = 9; f.push_back(Z * g.w + X); }; vai(x + 1, z); vai(x - 1, z); vai(x, z + 1); vai(x, z - 1); }
    for (auto& c : g.m) c = c == 9 ? 0 : 1; return g;
}
// ---------- corpo: distancia ate a borda do desenho em cada celula (negativa por dentro) ----------
bool temCorpo(const ObjDef& d) { return !d.small && !d.mesh.empty() && (d.r > 0 || d.solid || d.firme); }
static void menorDist(vector<float>& f, int w, int h) { // distancia ao quadrado exata, uma passada por eixo
    const int M = std::max(w, h); vector<float> a(M), z(M + 1); vector<int> v(M); auto linha = [&](float* p, int n, int s) { int k = 0; v[0] = 0; z[0] = -1e18f; z[1] = 1e18f; for (int q = 0; q < n; q++) a[q] = p[q * s]; for (int q = 1; q < n; q++) { float t; for (;;) { t = ((a[q] + q * q) - (a[v[k]] + v[k] * v[k])) / (2.f * (q - v[k])); if (t <= z[k] && k > 0) k--; else break; } if (t <= z[k]) t = z[k]; k++; v[k] = q; z[k] = t; z[k + 1] = 1e18f; } k = 0; for (int q = 0; q < n; q++) { while (z[k + 1] < q) k++; p[q * s] = (float)(q - v[k]) * (q - v[k]) + a[v[k]]; } };
    for (int x = 0; x < w; x++) linha(&f[x], h, w); for (int y = 0; y < h; y++) linha(&f[(size_t)y * w], w, 1);
}
const Corpo* corpoDe(const ObjDef& d, int malha) {
    static std::unordered_map<u32, Corpo> feito; const u32 ch = (u32)(&d - objs.data()) << 8 | (u32)malha; auto f = feito.find(ch); if (f != feito.end()) return &f->second; Corpo& c = feito[ch];
    u32 n; const Vtx* v = gfx::malha(d.mesh[malha], n); const float s = (d.s0 + d.s1) * .5f; c.alto = gfx::info(d.mesh[malha]).mx.y * s + d.yoff; Mancha m; if (n) m = manchaDe(v, n, (.20f - d.yoff) / s, (1.10f - d.yoff) / s); if (!m.w) { /* so folha na altura do corpo (flor gigante): vale a roda do registro */ const float R = std::max(.1f, d.r) * MANCHA_N; const int q = (int)std::ceil(R); m.x0 = m.z0 = -q; m.w = m.h = q * 2; m.m.resize((size_t)m.w * m.h); for (int z = 0; z < m.h; z++) for (int x = 0; x < m.w; x++) m.m[z * m.w + x] = std::hypot(x + .5f - q, z + .5f - q) <= R; }
    const int B = 14; c.w = m.w + B * 2; c.h = m.h + B * 2; c.x0 = m.x0 - B; c.z0 = m.z0 - B; const size_t N = (size_t)c.w * c.h; vector<float> fora(N, 1e8f), dentro(N, 0); for (int z = 0; z < m.h; z++) for (int x = 0; x < m.w; x++) if (m.m[z * m.w + x]) { const size_t i = (size_t)(z + B) * c.w + x + B; fora[i] = 0; dentro[i] = 1e8f; }
    menorDist(fora, c.w, c.h); menorDist(dentro, c.w, c.h); c.d.resize(N); for (size_t i = 0; i < N; i++) c.d[i] = (fora[i] > 0 ? std::sqrt(fora[i]) - .5f : .5f - std::sqrt(dentro[i])) / MANCHA_N + .03f; /* a mancha e tirada por cima: devolve meia celula */ return &c;
}
float Corpo::dist(float x, float z) const { if (!w) return 9; const float X = x * MANCHA_N - .5f - x0, Z = z * MANCHA_N - .5f - z0; if (X < 0 || Z < 0 || X >= w - 1 || Z >= h - 1) return 9; const int i = (int)X, j = (int)Z; const float a = X - i, b = Z - j; const float* p = &d[(size_t)j * w + i]; return (p[0] * (1 - a) + p[1] * a) * (1 - b) + (p[w] * (1 - a) + p[w + 1] * a) * b; }
