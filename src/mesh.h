// Construtor de malhas procedurais
#pragma once
#include "core.h"

// codigos de material (vao para o G-buffer)
enum MatCode : u8 { MC_DEFAULT = 0, MC_FOLIAGE = 1, MC_METAL = 2, MC_SOFT = 3, MC_WINDOW = 4, MC_CRYSTAL = 5, MC_GRASS = 6, MC_GHOST = 7 };
enum VFlag : u8 { VF_CARD = 8 };

#pragma pack(push, 1)
struct Vtx { float x, y, z; i8 nx, ny, nz; u8 bone; u8 r, g, b, a; float u, v; i8 cx, cy; u8 layer, flags; };
#pragma pack(pop)
static_assert(sizeof(Vtx) == 32, "Vtx");

struct MB {
    vector<Vtx> v;
    M4 M = M4::id(); vector<M4> stack;
    Col c; u8 bn = 0, lay = 0, mc = 0, sw = 0; float em = 0, var = 0; u8 cut = 0;
    Rng rng{ 7 };
    // estado (encadeavel)
    MB& bone(int b) { bn = (u8)b; return *this; }
    MB& col(Col k, float emissive = 0) { c = k; em = emissive; return *this; }
    MB& col(u32 h, float emissive = 0) { return col(hex(h), emissive); }
    MB& tex(int layer) { lay = (u8)layer; return *this; }
    MB& mat(MatCode m) { mc = m; if (lay >= 200 && m != MC_METAL && m != MC_CRYSTAL) lay = 0; return *this; } // a pele animada so vale para o metal
    MB& sway(int s) { sw = (u8)clampT(s, 0, 15); return *this; }
    MB& vary(float a) { var = a; return *this; }
    MB& push() { stack.push_back(M); return *this; }
    MB& pop() { M = stack.back(); stack.pop_back(); return *this; }
    MB& mul(const M4& k) { M = M * k; return *this; }
    MB& T(float x, float y, float z) { return mul(M4::T({ x, y, z })); }
    MB& RX(float a) { return mul(M4::RX(a)); }
    MB& RY(float a) { return mul(M4::RY(a)); }
    MB& RZ(float a) { return mul(M4::RZ(a)); }
    MB& S(float s) { return mul(M4::S(s)); }
    MB& S(float x, float y, float z) { return mul(M4::S(V3(x, y, z))); }
    V3 nrmDir(V3 n) const;
    // primitivas
    void vert(V3 p, V3 n, float u = 0, float vv = 0);
    MB& tri(V3 a, V3 b, V3 d);                    // normal da face
    MB& quad(V3 a, V3 b, V3 d, V3 e);             // a,b,d,e em volta; uv = mapeamento planar
    MB& quadUV(V3 a, V3 b, V3 d, V3 e, V2 ua, V2 ub, V2 ud, V2 ue);
    MB& box(V3 ctr, V3 size, float bevel = 0);
    MB& boxMM(V3 a, V3 b, float bevel = 0) { return box((a + b) * 0.5f, b - a, bevel); }
    MB& ell(V3 ctr, V3 r, int su = 10, int sv = 7);
    MB& cyl(V3 a, V3 b, float r0, float r1, int seg = 8, bool caps = true);
    MB& cap(V3 a, V3 b, float r0, float r1, int seg = 8);  // capsula
    MB& tube(const vector<V3>& p, const vector<float>& r, int seg = 6, bool caps = true);
    MB& lathe(const vector<V2>& prof, int seg = 10);       // (raio, y)
    MB& extrude(const vector<V2>& poly, float z0, float z1);
    MB& extrudeBevel(const vector<V2>& poly, float halfT, float edgeT); // lamina: centro grosso, borda fina
    MB& rock(V3 ctr, V3 r, u32 seed, float rough = 0.25f, int sub = 1);
    MB& crystal(V3 base, V3 dir, float length, float r, int sides = 6, float tip = 0.35f);
    MB& torus(V3 ctr, V3 axis, float R, float r, int s0 = 12, int s1 = 6);
    MB& card(V3 ctr, float w, float h, V3 n, int atlasIdx, bool flip = false); // sempre virado p/ camera; w,h em unidades (<=7)
    MB& gable(V3 mn, V3 mx, float h, float over, float th, bool alongX); // telhado de duas aguas
    MB& append(const MB& o);
    // pos-processamento
    void gradY(float y0, float y1, float kLow, size_t from = 0);           // escurece embaixo
    void tintRange(size_t from, Col k, float t);
    void bounds(V3& mn, V3& mx) const;
};
vector<int> triangulate(const vector<V2>& poly);
