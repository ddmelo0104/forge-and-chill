#include "mesh.h"

V3 MB::nrmDir(V3 n) const {
    V3 a(M.m[0], M.m[1], M.m[2]), b(M.m[4], M.m[5], M.m[6]), d(M.m[8], M.m[9], M.m[10]);
    V3 ca = cross(b, d), cb = cross(d, a), cc = cross(a, b); float det = dot(a, ca); float s = det < 0 ? -1.f : 1.f;
    return norm((ca * n.x + cb * n.y + cc * n.z) * s);
}
void MB::vert(V3 p, V3 n, float u, float vv) {
    V3 w = M.pt(p), k = nrmDir(n); Vtx o; o.x = w.x; o.y = w.y; o.z = w.z;
    o.nx = (i8)std::lround(k.x * 127); o.ny = (i8)std::lround(k.y * 127); o.nz = (i8)std::lround(k.z * 127); o.bone = bn;
    o.r = c.r; o.g = c.g; o.b = c.b; o.a = (u8)clampT((int)(em * 255), 0, 255); o.u = u; o.v = vv; o.cx = o.cy = 0; o.layer = lay; o.flags = (u8)(mc | (sw << 4)); v.push_back(o);
}
static void varyFace(MB& m, size_t from) {
    if (m.var <= 0) return; float k = 1 + m.rng.f(-m.var, m.var);
    for (size_t i = from; i < m.v.size(); i++) { m.v[i].r = (u8)clampT((int)(m.v[i].r * k), 0, 255); m.v[i].g = (u8)clampT((int)(m.v[i].g * k), 0, 255); m.v[i].b = (u8)clampT((int)(m.v[i].b * k), 0, 255); }
}
MB& MB::tri(V3 a, V3 b, V3 d) {
    size_t f = v.size(); V3 n = norm(cross(b - a, d - a)); V3 t = std::fabs(n.y) < 0.9f ? norm(cross(V3(0, 1, 0), n)) : V3(1, 0, 0), bt = cross(n, t);
    for (V3 p : { a, b, d }) vert(p, n, dot(p, t) * 16, dot(p, bt) * 16);
    varyFace(*this, f); return *this;
}
MB& MB::quad(V3 a, V3 b, V3 d, V3 e) {
    size_t f = v.size(); V3 n = norm(cross(b - a, d - a)); if (len(cross(b - a, d - a)) < 1e-7f) n = norm(cross(d - a, e - a));
    V3 t = std::fabs(n.y) < 0.9f ? norm(cross(V3(0, 1, 0), n)) : V3(1, 0, 0), bt = cross(n, t);
    if (std::fabs(n.y) < 0.9f && bt.y > 0) bt = -bt;
    auto V = [&](V3 p) { vert(p, n, dot(p, t) * 16, dot(p, bt) * 16); };
    V(a); V(b); V(d); V(a); V(d); V(e); varyFace(*this, f); return *this;
}
MB& MB::quadUV(V3 a, V3 b, V3 d, V3 e, V2 ua, V2 ub, V2 ud, V2 ue) {
    size_t f = v.size(); V3 n = norm(cross(b - a, d - a));
    vert(a, n, ua.x, ua.y); vert(b, n, ub.x, ub.y); vert(d, n, ud.x, ud.y); vert(a, n, ua.x, ua.y); vert(d, n, ud.x, ud.y); vert(e, n, ue.x, ue.y); varyFace(*this, f); return *this;
}
MB& MB::box(V3 o, V3 s, float bv) {
    V3 h = s * 0.5f; float bx = std::min(bv, h.x * .95f), by = std::min(bv, h.y * .95f), bz = std::min(bv, h.z * .95f);
    float X = h.x, Y = h.y, Z = h.z, x = X - bx, y = Y - by, z = Z - bz;
    auto P = [&](float a, float b, float d) { return o + V3(a, b, d); };
    quad(P(-x, Y, z), P(x, Y, z), P(x, Y, -z), P(-x, Y, -z));
    quad(P(-x, -Y, -z), P(x, -Y, -z), P(x, -Y, z), P(-x, -Y, z));
    quad(P(-x, -y, Z), P(x, -y, Z), P(x, y, Z), P(-x, y, Z));
    quad(P(x, -y, -Z), P(-x, -y, -Z), P(-x, y, -Z), P(x, y, -Z));
    quad(P(X, -y, z), P(X, -y, -z), P(X, y, -z), P(X, y, z));
    quad(P(-X, -y, -z), P(-X, -y, z), P(-X, y, z), P(-X, y, -z));
    if (bv <= 0) return *this;
    for (int i = -1; i <= 1; i += 2) for (int j = -1; j <= 1; j += 2) {
        quad(P(-x, i * Y, j * z), P(x, i * Y, j * z), P(x, i * y, j * Z), P(-x, i * y, j * Z));
        quad(P(i * X, -y, j * z), P(i * X, y, j * z), P(i * x, y, j * Z), P(i * x, -y, j * Z));
        quad(P(i * x, j * Y, -z), P(i * x, j * Y, z), P(i * X, j * y, z), P(i * X, j * y, -z));
        for (int k = -1; k <= 1; k += 2) tri(P(i * x, k * Y, j * z), P(i * X, k * y, j * z), P(i * x, k * y, j * Z));
    } return *this;
}
MB& MB::ell(V3 o, V3 r, int su, int sv) {
    size_t f = v.size();
    auto pt = [&](int i, int j) { float a = TAU * i / su, b = PIF * j / sv; return V3(std::sin(b) * std::cos(a), std::cos(b), std::sin(b) * std::sin(a)); };
    for (int j = 0; j < sv; j++) for (int i = 0; i < su; i++) {
        V3 a = pt(i, j), b = pt(i + 1, j), d = pt(i + 1, j + 1), e = pt(i, j + 1);
        auto V = [&](V3 n, int ii, int jj) { vert(o + n * r, V3(n.x / std::max(r.x, 1e-4f), n.y / std::max(r.y, 1e-4f), n.z / std::max(r.z, 1e-4f)), ii * r.x * TAU * 16 / su, jj * r.y * PIF * 16 / sv); };
        if (j > 0) { V(a, i, j); V(b, i + 1, j); V(d, i + 1, j + 1); }
        if (j < sv - 1) { V(a, i, j); V(d, i + 1, j + 1); V(e, i, j + 1); }
    }
    varyFace(*this, f); return *this;
}
static void basis(V3 d, V3& t, V3& b) { t = std::fabs(d.y) < 0.95f ? norm(cross(V3(0, 1, 0), d)) : V3(1, 0, 0); b = norm(cross(d, t)); }
MB& MB::cyl(V3 a, V3 b, float r0, float r1, int seg, bool caps) {
    size_t f = v.size(); V3 d = norm(b - a), t, bt; basis(d, t, bt); float L = len(b - a), sl = L > 1e-5f ? (r0 - r1) / L : 0;
    for (int i = 0; i < seg; i++) {
        float x0 = TAU * i / seg, x1 = TAU * (i + 1) / seg; V3 n0 = t * std::cos(x0) + bt * std::sin(x0), n1 = t * std::cos(x1) + bt * std::sin(x1);
        V3 m0 = norm(n0 + d * sl), m1 = norm(n1 + d * sl); float u0 = i * r0 * TAU * 16 / seg, u1 = (i + 1) * r0 * TAU * 16 / seg, vl = L * 16;
        vert(a + n0 * r0, m0, u0, vl); vert(a + n1 * r0, m1, u1, vl); vert(b + n1 * r1, m1, u1, 0);
        vert(a + n0 * r0, m0, u0, vl); vert(b + n1 * r1, m1, u1, 0); vert(b + n0 * r1, m0, u0, 0);
        if (caps) {
            if (r0 > 0.001f) { vert(a, -d, 0, 0); vert(a + n1 * r0, -d, n1.x * r0 * 16, n1.z * r0 * 16); vert(a + n0 * r0, -d, n0.x * r0 * 16, n0.z * r0 * 16); }
            if (r1 > 0.001f) { vert(b, d, 0, 0); vert(b + n0 * r1, d, n0.x * r1 * 16, n0.z * r1 * 16); vert(b + n1 * r1, d, n1.x * r1 * 16, n1.z * r1 * 16); }
        }
    }
    varyFace(*this, f); return *this;
}
MB& MB::cap(V3 a, V3 b, float r0, float r1, int seg) {
    cyl(a, b, r0, r1, seg, false); float vv = var; var = 0;
    ell(a, V3(r0, r0, r0), seg, 5); ell(b, V3(r1, r1, r1), seg, 5); var = vv; return *this;
}
MB& MB::tube(const vector<V3>& p, const vector<float>& r, int seg, bool caps) {
    size_t f = v.size(); int n = (int)p.size(); if (n < 2) return *this; vector<V3> T(n), B(n), D(n);
    for (int i = 0; i < n; i++) D[i] = norm(p[std::min(i + 1, n - 1)] - p[std::max(i - 1, 0)]);
    basis(D[0], T[0], B[0]);
    for (int i = 1; i < n; i++) { V3 t = T[i - 1] - D[i] * dot(T[i - 1], D[i]); T[i] = norm(t); B[i] = norm(cross(D[i], T[i])); }
    float L = 0;
    for (int i = 0; i + 1 < n; i++) {
        float sl = len(p[i + 1] - p[i]);
        for (int k = 0; k < seg; k++) {
            float x0 = TAU * k / seg, x1 = TAU * (k + 1) / seg; V3 a0 = T[i] * std::cos(x0) + B[i] * std::sin(x0), a1 = T[i] * std::cos(x1) + B[i] * std::sin(x1), b0 = T[i + 1] * std::cos(x0) + B[i + 1] * std::sin(x0), b1 = T[i + 1] * std::cos(x1) + B[i + 1] * std::sin(x1);
            float u0 = k * r[0] * TAU * 16 / seg, u1 = (k + 1) * r[0] * TAU * 16 / seg, v0 = L * 16, v1 = (L + sl) * 16;
            vert(p[i] + a0 * r[i], a0, u0, v0); vert(p[i] + a1 * r[i], a1, u1, v0); vert(p[i + 1] + b1 * r[i + 1], b1, u1, v1);
            vert(p[i] + a0 * r[i], a0, u0, v0); vert(p[i + 1] + b1 * r[i + 1], b1, u1, v1); vert(p[i + 1] + b0 * r[i + 1], b0, u0, v1);
        }
        L += sl;
    }
    if (caps) for (int e = 0; e < 2; e++) { int i = e ? n - 1 : 0; if (r[i] < .01f) continue; V3 d = e ? D[i] : -D[i];
        for (int k = 0; k < seg; k++) { float x0 = TAU * k / seg, x1 = TAU * (k + 1) / seg; vert(p[i], d); vert(p[i] + (T[i] * std::cos(x0) + B[i] * std::sin(x0)) * r[i], d); vert(p[i] + (T[i] * std::cos(x1) + B[i] * std::sin(x1)) * r[i], d); } }
    varyFace(*this, f); return *this;
}
MB& MB::lathe(const vector<V2>& P, int seg) {
    size_t f = v.size();
    for (size_t j = 0; j + 1 < P.size(); j++) {
        V2 a = P[j], b = P[j + 1]; V2 d = b - a; V2 n2 = norm(V2(d.y, -d.x)); if (len(d) < 1e-6f) continue;
        for (int i = 0; i < seg; i++) {
            float x0 = TAU * i / seg, x1 = TAU * (i + 1) / seg, c0 = std::cos(x0), s0 = std::sin(x0), c1 = std::cos(x1), s1 = std::sin(x1);
            V3 A0(a.x * c0, a.y, a.x * s0), A1(a.x * c1, a.y, a.x * s1), B0(b.x * c0, b.y, b.x * s0), B1(b.x * c1, b.y, b.x * s1), N0(n2.x * c0, n2.y, n2.x * s0), N1(n2.x * c1, n2.y, n2.x * s1);
            float u0 = i * 16.f * TAU * a.x / seg, u1 = (i + 1) * 16.f * TAU * a.x / seg;
            if (a.x > 1e-4f) { vert(A0, N0, u0, a.y * -16); vert(A1, N1, u1, a.y * -16); vert(B1, N1, u1, b.y * -16); }
            if (b.x > 1e-4f) { vert(A0, N0, u0, a.y * -16); vert(B1, N1, u1, b.y * -16); vert(B0, N0, u0, b.y * -16); }
        }
    }
    varyFace(*this, f); return *this;
}
vector<int> triangulate(const vector<V2>& P) {
    vector<int> out, idx; int n = (int)P.size(); float A = 0;
    for (int i = 0; i < n; i++) { V2 a = P[i], b = P[(i + 1) % n]; A += a.x * b.y - b.x * a.y; }
    for (int i = 0; i < n; i++) idx.push_back(A > 0 ? i : n - 1 - i);
    auto cr = [&](V2 a, V2 b, V2 c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); };
    int guard = 0;
    while (idx.size() > 2 && guard++ < 2000) {
        bool cut = false; int m = (int)idx.size();
        for (int i = 0; i < m; i++) {
            int a = idx[(i + m - 1) % m], b = idx[i], c = idx[(i + 1) % m]; if (cr(P[a], P[b], P[c]) <= 1e-9f) continue;
            bool ok = true; for (int k : idx) if (k != a && k != b && k != c) { V2 p = P[k]; if (cr(P[a], P[b], p) >= 0 && cr(P[b], P[c], p) >= 0 && cr(P[c], P[a], p) >= 0) { ok = false; break; } }
            if (!ok) continue; out.push_back(a); out.push_back(b); out.push_back(c); idx.erase(idx.begin() + i); cut = true; break;
        }
        if (!cut) idx.erase(idx.begin());
    }
    return out;
}
MB& MB::extrude(const vector<V2>& P, float z0, float z1) {
    size_t f = v.size(); auto T = triangulate(P);
    for (size_t i = 0; i + 2 < T.size(); i += 3) {
        for (int k = 0; k < 3; k++) vert({ P[T[i + k]].x, P[T[i + k]].y, z1 }, { 0, 0, 1 }, P[T[i + k]].x * 16, -P[T[i + k]].y * 16);
        for (int k = 2; k >= 0; k--) vert({ P[T[i + k]].x, P[T[i + k]].y, z0 }, { 0, 0, -1 }, P[T[i + k]].x * 16, -P[T[i + k]].y * 16);
    }
    varyFace(*this, f); int n = (int)P.size();
    float A = 0; for (int i = 0; i < n; i++) { V2 a = P[i], b = P[(i + 1) % n]; A += a.x * b.y - b.x * a.y; }
    for (int i = 0; i < n; i++) { V2 a = P[i], b = P[(i + 1) % n]; if (A < 0) std::swap(a, b); quad({ a.x, a.y, z1 }, { a.x, a.y, z0 }, { b.x, b.y, z0 }, { b.x, b.y, z1 }); } return *this;
}
MB& MB::extrudeBevel(const vector<V2>& P, float hT, float eT) {
    // centro de massa grosso, bordas finas: boa para laminas
    V2 g(0, 0); for (V2 p : P) g = g + p; g = g * (1.f / P.size()); int n = (int)P.size();
    float A = 0; for (int i = 0; i < n; i++) { V2 a = P[i], b = P[(i + 1) % n]; A += a.x * b.y - b.x * a.y; }
    for (int i = 0; i < n; i++) { V2 a = P[i], b = P[(i + 1) % n]; if (A < 0) std::swap(a, b);
        V2 ia = a + (g - a) * 0.35f, ib = b + (g - b) * 0.35f;
        quad({ a.x, a.y, eT }, { b.x, b.y, eT }, { ib.x, ib.y, hT }, { ia.x, ia.y, hT }); quad({ b.x, b.y, -eT }, { a.x, a.y, -eT }, { ia.x, ia.y, -hT }, { ib.x, ib.y, -hT });
        tri({ ia.x, ia.y, hT }, { ib.x, ib.y, hT }, { g.x, g.y, hT }); tri({ ib.x, ib.y, -hT }, { ia.x, ia.y, -hT }, { g.x, g.y, -hT });
        if (eT > 0.002f) quad({ a.x, a.y, eT }, { a.x, a.y, -eT }, { b.x, b.y, -eT }, { b.x, b.y, eT }); } return *this;
}
MB& MB::rock(V3 o, V3 r, u32 seed, float rough, int sub) {
    static const float t = 1.618034f; vector<V3> P = { {-1,t,0},{1,t,0},{-1,-t,0},{1,-t,0},{0,-1,t},{0,1,t},{0,-1,-t},{0,1,-t},{t,0,-1},{t,0,1},{-t,0,-1},{-t,0,1} };
    vector<std::array<int, 3>> F = { {0,11,5},{0,5,1},{0,1,7},{0,7,10},{0,10,11},{1,5,9},{5,11,4},{11,10,2},{10,7,6},{7,1,8},{3,9,4},{3,4,2},{3,2,6},{3,6,8},{3,8,9},{4,9,5},{2,4,11},{6,2,10},{8,6,7},{9,8,1} };
    for (auto& p : P) p = norm(p);
    for (int s = 0; s < sub; s++) { std::map<std::pair<int, int>, int> mid; vector<std::array<int, 3>> G; auto M2 = [&](int a, int b) { auto k = std::make_pair(std::min(a, b), std::max(a, b)); auto it = mid.find(k); if (it != mid.end()) return it->second; P.push_back(norm(P[a] + P[b])); return mid[k] = (int)P.size() - 1; };
        for (auto& f : F) { int a = M2(f[0], f[1]), b = M2(f[1], f[2]), d = M2(f[2], f[0]); G.push_back({ f[0],a,d }); G.push_back({ f[1],b,a }); G.push_back({ f[2],d,b }); G.push_back({ a,b,d }); } F = G; }
    for (size_t i = 0; i < P.size(); i++) { float k = 1 + (hash01((int)i, 3, seed) * 2 - 1) * rough; P[i] = o + P[i] * r * k; }
    for (auto& f : F) tri(P[f[0]], P[f[1]], P[f[2]]); return *this;
}
MB& MB::crystal(V3 b, V3 dir, float L, float r, int n, float tip) {
    V3 d = norm(dir), t, bt; basis(d, t, bt); V3 m = b + d * (L * (1 - tip)), e = b + d * L; Col base = c; float eb = em;
    for (int i = 0; i < n; i++) { float a0 = TAU * i / n, a1 = TAU * (i + 1) / n; V3 n0 = t * std::cos(a0) + bt * std::sin(a0), n1 = t * std::cos(a1) + bt * std::sin(a1);
        float k = 0.82f + 0.36f * ((i * 7 + 3) % n) / (float)n; c = mulc(base, k);
        quad(b + n0 * r * 0.8f, b + n1 * r * 0.8f, m + n1 * r, m + n0 * r); c = mulc(base, k * 1.15f); em = std::min(1.f, eb * 1.2f); tri(m + n0 * r, m + n1 * r, e); em = eb; }
    c = base; return *this;
}
MB& MB::torus(V3 o, V3 ax, float R, float r, int s0, int s1) {
    size_t f = v.size(); V3 d = norm(ax), t, b; basis(d, t, b);
    auto P = [&](int i, int j, V3& n) { float a = TAU * i / s0, k = TAU * j / s1; V3 e = t * std::cos(a) + b * std::sin(a); n = e * std::cos(k) + d * std::sin(k); return o + e * R + n * r; };
    for (int i = 0; i < s0; i++) for (int j = 0; j < s1; j++) { V3 n0, n1, n2, n3; V3 a = P(i, j, n0), b2 = P(i + 1, j, n1), c2 = P(i + 1, j + 1, n2), d2 = P(i, j + 1, n3); vert(a, n0); vert(b2, n1); vert(c2, n2); vert(a, n0); vert(c2, n2); vert(d2, n3); }
    varyFace(*this, f); return *this;
}
MB& MB::card(V3 o, float w, float h, V3 n, int idx, bool flip) {
    size_t f = v.size(); float u0 = (idx % 16) / 16.f, v0 = (idx / 16) / 16.f, d = 1 / 16.f; u8 fl = lay; lay = 0; float x = clampf(w * 16, 1, 126), y = clampf(h * 16, 1, 126);
    float uu0 = flip ? u0 + d : u0, uu1 = flip ? u0 : u0 + d;
    float P[6][4] = { {-1,-1,uu0,v0 + d},{1,-1,uu1,v0 + d},{1,1,uu1,v0},{-1,-1,uu0,v0 + d},{1,1,uu1,v0},{-1,1,uu0,v0} };
    for (auto& q : P) { vert(o, n, q[2], q[3]); Vtx& t = v.back(); t.cx = (i8)(q[0] * x); t.cy = (i8)(q[1] * y); t.flags |= VF_CARD; }
    lay = fl; varyFace(*this, f); return *this;
}
MB& MB::gable(V3 a, V3 b, float h, float ov, float th, bool ax) {
    // a..b = caixa da parede (y = b.y e o topo); cumeeira ao longo de x (ax) ou z
    float y = b.y; if (ax) { float zc = (a.z + b.z) / 2, sl = h / ((b.z - a.z) / 2), yo = y - ov * sl; float x0 = a.x - ov, x1 = b.x + ov, z0 = a.z - ov, z1 = b.z + ov;
        quad({ x0,yo,z1 }, { x1,yo,z1 }, { x1,y + h,zc }, { x0,y + h,zc }); quad({ x1,yo,z0 }, { x0,yo,z0 }, { x0,y + h,zc }, { x1,y + h,zc });
        Col k = c; c = mulc(k, .62f); quad({ x0,yo - th,z1 }, { x1,yo - th,z1 }, { x1,yo,z1 }, { x0,yo,z1 }); quad({ x0,yo - th,z0 }, { x1,yo - th,z0 }, { x1,yo,z0 }, { x0,yo,z0 });
        for (float x : { x0, x1 }) { quad({ x,yo - th,z1 }, { x,yo,z1 }, { x,y + h,zc }, { x,y + h - th,zc }); quad({ x,yo - th,z0 }, { x,yo,z0 }, { x,y + h,zc }, { x,y + h - th,zc }); } c = k; }
    else { float xc = (a.x + b.x) / 2, sl = h / ((b.x - a.x) / 2), yo = y - ov * sl; float x0 = a.x - ov, x1 = b.x + ov, z0 = a.z - ov, z1 = b.z + ov;
        quad({ x1,yo,z1 }, { x1,yo,z0 }, { xc,y + h,z0 }, { xc,y + h,z1 }); quad({ x0,yo,z0 }, { x0,yo,z1 }, { xc,y + h,z1 }, { xc,y + h,z0 });
        Col k = c; c = mulc(k, .62f); quad({ x1,yo - th,z1 }, { x1,yo - th,z0 }, { x1,yo,z0 }, { x1,yo,z1 }); quad({ x0,yo - th,z1 }, { x0,yo - th,z0 }, { x0,yo,z0 }, { x0,yo,z1 });
        for (float z : { z0, z1 }) { quad({ x1,yo - th,z }, { x1,yo,z }, { xc,y + h,z }, { xc,y + h - th,z }); quad({ x0,yo - th,z }, { x0,yo,z }, { xc,y + h,z }, { xc,y + h - th,z }); } c = k; } return *this;
}
MB& MB::append(const MB& o) { for (Vtx q : o.v) { V3 p = M.pt({ q.x,q.y,q.z }), n = nrmDir({ q.nx / 127.f,q.ny / 127.f,q.nz / 127.f }); q.x = p.x; q.y = p.y; q.z = p.z; q.nx = (i8)(n.x * 127); q.ny = (i8)(n.y * 127); q.nz = (i8)(n.z * 127); if (bn) q.bone = bn; v.push_back(q); }  return *this; }
void MB::gradY(float y0, float y1, float k, size_t from) { for (size_t i = from; i < v.size(); i++) { float yy = v[i].y + v[i].cy / 32.f * 0.6f; float t = clampf((yy - y0) / (y1 - y0)), m = lerpf(k, 1.f, t); v[i].r = (u8)(v[i].r * m); v[i].g = (u8)(v[i].g * m); v[i].b = (u8)std::min(255.f, v[i].b * lerpf(m, 1.f, 0.12f)); } }
void MB::tintRange(size_t f, Col k, float t) { for (size_t i = f; i < v.size(); i++) { Col q(v[i].r, v[i].g, v[i].b); q = mix(q, k, t); v[i].r = q.r; v[i].g = q.g; v[i].b = q.b; } }
void MB::bounds(V3& a, V3& b) const { a = V3(1e9f, 1e9f, 1e9f); b = V3(-1e9f, -1e9f, -1e9f); for (auto& q : v) { float e = std::max(std::abs((int)q.cx), std::abs((int)q.cy)) / 32.f; a.x = std::min(a.x, q.x - e); a.y = std::min(a.y, q.y - e); a.z = std::min(a.z, q.z - e); b.x = std::max(b.x, q.x + e); b.y = std::max(b.y, q.y + e); b.z = std::max(b.z, q.z + e); } }
