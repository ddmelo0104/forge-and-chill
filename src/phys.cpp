// Colisao, caminhos e linha de visao
#include "game.h"
#include <queue>
static bool noVao(const ObjDef& d, int X, int Z, int ox, int oz) { return d.vao && std::abs(d.fw > d.fd ? X - ox : Z - oz) <= d.vao / 2; } // passagem de um portao
static bool objHit(const Layer& l, int X, int Z, float x, float z, float r) {
    int o = l.obj[l.idx(X, Z)]; if (!o) return false; int ox = X, oz = Z; if (o == O_REF) { if (!objOrigin(l, ox, oz)) return false; o = l.o(ox, oz); } const ObjDef& d = objDef(o); if (d.small || d.r <= 0 || noVao(d, X, Z, ox, oz)) return false;
    if (d.fw > 1 || d.fd > 1 || d.solid) { float cx = clampf(x, X + .04f, X + .96f), cz = clampf(z, Z + .04f, Z + .96f); return (x - cx) * (x - cx) + (z - cz) * (z - cz) < r * r; }
    V3 c = objPos(l, ox, oz, d); float R = d.r * objScale(l, ox, oz, d) + r; return (x - c.x) * (x - c.x) + (z - c.z) * (z - c.z) < R * R;
}
float floorAt(const Layer& l, float x, float z) { return groundY(l, ifloor(x), ifloor(z)); }
static float g_climb = 1.05f; static bool g_swim = true;
bool solidAt(const Layer& l, float x, float z, float y, float r, bool fly, bool ghost) {
    int x0 = ifloor(x - r), x1 = ifloor(x + r), z0 = ifloor(z - r), z1 = ifloor(z + r); if (x0 < 1 || z0 < 1 || x1 >= l.w - 1 || z1 >= l.h - 1) return true; if (ghost) return false;
    for (int Z = z0; Z <= z1; Z++) for (int X = x0; X <= x1; X++) { float cx = clampf(x, (float)X, X + 1.f), cz = clampf(z, (float)Z, Z + 1.f); if ((x - cx) * (x - cx) + (z - cz) * (z - cz) >= r * r) continue; u32 i = l.idx(X, Z); if (l.blk[i]) return true; int g = l.gnd[i]; float gy = l.lvl[i]; if (!fly) { if (g == G_VOID) return true; if (gy - y > g_climb || y - gy > 2.3f) return true; if (!g_swim && (g == G_DEEPBED || g == G_LAVABED)) return true; } else if (gy - y > 2.2f) return true; }
    if (!fly) for (int Z = ifloor(z - r - .6f); Z <= ifloor(z + r + .6f); Z++) for (int X = ifloor(x - r - .6f); X <= ifloor(x + r + .6f); X++) if (l.in(X, Z) && l.obj[l.idx(X, Z)] && objHit(l, X, Z, x, z, r)) return true; return false;
}
bool moveBody(Layer& l, V3& p, float r, float dx, float dz, float climb, bool fly, bool ghost, bool swim) {
    if (livre::on.fantasma && &p == &P.p) fly = ghost = true; g_climb = climb; g_swim = swim; float L = std::sqrt(dx * dx + dz * dz); if (L < 1e-6f) return true; int n = std::max(1, (int)std::ceil(L / .12f)); dx /= n; dz /= n; bool full = true; bool stuck = solidAt(l, p.x, p.z, p.y, r, fly, ghost);
    for (int i = 0; i < n; i++) { float y = fly ? p.y : l.L(ifloor(p.x), ifloor(p.z)); if (stuck) { // solta quem ficou preso
            p.x += dx; p.z += dz; stuck = solidAt(l, p.x, p.z, y, r, fly, ghost); if (stuck && l.b(ifloor(p.x), ifloor(p.z))) { p.x -= dx; p.z -= dz; full = false; } continue; }
        auto S = [&](float X, float Z) { return solidAt(l, X, Z, y, r, fly, ghost); };
        auto reach = [&](float a, bool ax) { float ok = 0, no = a; for (int k = 0; k < 4; k++) { float m = (ok + no) * .5f; if (ax ? S(p.x + m, p.z) : S(p.x, p.z + m)) no = m; else ok = m; } return ok; }; // encosta de vez na parede, sem deixar fresta
        bool okx = !S(p.x + dx, p.z); p.x += okx ? dx : reach(dx, true); bool okz = !S(p.x, p.z + dz); p.z += okz ? dz : reach(dz, false);
        // quina: so desvia quando a menos de um palmo para o lado o caminho em frente esta mesmo livre
        auto slip = [&](float d, bool ax) { float f = d > 0 ? .1f : -.1f, q = std::fabs(d) * .75f; for (float t : { .1f, .2f, .3f }) for (float s : { 1.f, -1.f }) { float o = t * s; if (ax ? !S(p.x, p.z + o) && !S(p.x + f, p.z + o) : !S(p.x + o, p.z) && !S(p.x + o, p.z + f)) { float w = std::min(q, t) * s; if (ax ? !S(p.x, p.z + w) : !S(p.x + w, p.z)) (ax ? p.z : p.x) += w; return; } } };
        if (!okx && std::fabs(dx) > std::fabs(dz) * 1.5f) { full = false; slip(dx, true); }
        if (!okz && std::fabs(dz) > std::fabs(dx) * 1.5f) { full = false; slip(dz, false); }
        if (!okx && !okz) full = false; }
    return full;
}
bool freeSpot(const Layer& l, int x, int z) { if (!l.in(x, z)) return false; u32 i = l.idx(x, z); int g = l.gnd[i]; if (l.blk[i] || g == G_VOID || g == G_LAVABED || g == G_DEEPBED) return false; int o = l.obj[i]; if (!o) return true; int ox = x, oz = z; if (o == O_REF) { if (!objOrigin(l, ox, oz)) return true; o = l.o(ox, oz); } const ObjDef& d = objDef(o); return d.small || d.r <= 0 || noVao(d, x, z, ox, oz); }
bool nearFree(const Layer& l, V3 c, float r0, float r1, Rng& r, V3& out) { for (int t = 0; t < 40; t++) { float a = r.f(0, TAU), d = r.f(r0, r1); int x = ifloor(c.x + std::cos(a) * d), z = ifloor(c.z + std::sin(a) * d); if (freeSpot(l, x, z) && std::abs(l.L(x, z) - l.L(ifloor(c.x), ifloor(c.z))) <= 3) { out = V3(x + .5f, groundY(l, x, z), z + .5f); return true; } } return false; }
bool sight(const Layer& l, V3 a, V3 b) { float d = distXZ(a, b); int n = std::max(1, (int)(d * 3)); for (int i = 1; i < n; i++) { V3 p = lerp(a, b, i / (float)n); int x = ifloor(p.x), z = ifloor(p.z); if (!l.in(x, z)) return false; u32 k = l.idx(x, z); if (l.blk[k]) return false; if (l.lvl[k] > std::max(a.y, b.y) + 1.6f) return false; } return true; }
bool findPath(const Layer& l, V3 a, V3 b, vector<V3>& out, int maxN) {
    out.clear(); int ax = ifloor(a.x), az = ifloor(a.z), bx = ifloor(b.x), bz = ifloor(b.z); if (!l.in(ax, az) || !l.in(bx, bz)) return false; struct N { int x, z, p; float g; }; static vector<N> ns; ns.clear(); static std::unordered_map<u32, int> ix; ix.clear(); typedef std::pair<float, int> Q; std::priority_queue<Q, vector<Q>, std::greater<Q>> q;
    auto H = [&](int x, int z) { int dx = std::abs(x - bx), dz = std::abs(z - bz); return std::max(dx, dz) + .414f * std::min(dx, dz); }; ns.push_back({ ax,az,-1,0 }); ix[l.idx(ax, az)] = 0; q.push({ H(ax, az),0 }); int best = 0; float bh = H(ax, az); vector<u8> closed; closed.assign(1, 0); bool goal = false;
    while (!q.empty() && (int)ns.size() < maxN * 4) { int c = q.top().second; q.pop(); if (closed[c]) continue; closed[c] = 1; N n = ns[c]; float h = H(n.x, n.z); if (h < bh) { bh = h; best = c; } if (h < 1.2f) { best = c; goal = true; break; } if ((int)ns.size() > maxN) break; int lv = l.L(n.x, n.z);
        for (int k = 0; k < 8; k++) { static const int DX[8] = { 1,-1,0,0,1,1,-1,-1 }, DZ[8] = { 0,0,1,-1,1,-1,1,-1 }; int x = n.x + DX[k], z = n.z + DZ[k]; if (!freeSpot(l, x, z) || std::abs(l.L(x, z) - lv) > 1) continue; if (k >= 4 && (!freeSpot(l, n.x + DX[k], n.z) || !freeSpot(l, n.x, n.z + DZ[k]))) continue; float g = n.g + (k < 4 ? 1.f : 1.414f) + (isLiquid(l.g(x, z)) ? 1.5f : 0) + (l.lvl[l.idx(x, z)] != lv ? .3f : 0); u32 id = l.idx(x, z); auto f = ix.find(id); if (f != ix.end()) { if (ns[f->second].g <= g + .001f || closed[f->second]) continue; ns[f->second].g = g; ns[f->second].p = c; q.push({ g + H(x, z), f->second }); } else { ix[id] = (int)ns.size(); ns.push_back({ x,z,c,g }); closed.push_back(0); q.push({ g + H(x, z), (int)ns.size() - 1 }); } } }
    for (int c = best; c > 0; c = ns[c].p) out.push_back(V3(ns[c].x + .5f, groundY(l, ns[c].x, ns[c].z), ns[c].z + .5f)); std::reverse(out.begin(), out.end()); return goal;
}
