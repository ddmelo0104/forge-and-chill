// Passos: pe firme no chao, joelho que dobra sozinho e o ritmo de cada corpo
#include "minas.h"
#include "chars.h"
// ciclo de um pe: u em voltas (0 = pe embaixo do corpo), d = parte da volta com o pe no chao; z de .5 (frente) a -.5 (tras), y de 0 a 1 no ar
void pisada(float u, float d, float& z, float& y) {
    u -= std::floor(u + .5f); if (std::fabs(u) <= d * .5f) { z = -u / d; y = 0; return; }
    float v = clampf(((u > 0 ? u : u + 1) - d * .5f) / (1 - d)); z = -.5f + v * v * (3 - 2 * v); y = std::sin(PIF * std::pow(v, .82f));
}
// dobra uma perna de dois pedacos de tamanho L ate o pe: h = altura do quadril, z = pe a frente, y = altura do pe; s = 1 joelho para a frente, -1 para tras
void dobra(float L, float h, float z, float y, float s, float& a, float& b) {
    float d = std::max(.02f, h - y), D = std::sqrt(d * d + z * z), q = std::acos(clampf(D / (2 * L), .24f, .9995f)); a = std::atan2(-z, d) - s * q; b = s * 2 * q;
}
static V3 gira(V3 a, V3 b, float t) { // de uma direcao a outra pelo caminho mais curto
    a = norm(a); b = norm(b); const float c = clampf(dot(a, b), -1, 1); if (c > .9995f) return norm(a + (b - a) * t); V3 e = b - a * c; if (len(e) < 1e-3f) e = cross(a, std::fabs(a.y) < .9f ? V3(0, 1, 0) : V3(1, 0, 0)); const float an = std::acos(c) * t; return a * std::cos(an) + norm(e) * std::sin(an);
}
HPose misturaPose(const HPose& a, const HPose& b, float t) {
    if (t <= 0) return a; if (t >= 1) return b; HPose p; auto f = [&](float x, float y) { return x + (y - x) * t; }; auto v = [&](V3 x, V3 y) { return x + (y - x) * t; };
    p.root = v(a.root, b.root); p.yaw = f(a.yaw, b.yaw); p.pitch = f(a.pitch, b.pitch); p.roll = f(a.roll, b.roll); p.bacia = v(a.bacia, b.bacia); p.torso = v(a.torso, b.torso); p.head = v(a.head, b.head); p.armL = v(a.armL, b.armL); p.armR = v(a.armR, b.armR); p.legL = v(a.legL, b.legL); p.legR = v(a.legR, b.legR); p.foreL = f(a.foreL, b.foreL); p.foreR = f(a.foreR, b.foreR); p.shinL = f(a.shinL, b.shinL); p.shinR = f(a.shinR, b.shinR); p.cape = f(a.cape, b.cape); p.cape2 = f(a.cape2, b.cape2); p.cape3 = f(a.cape3, b.cape3); p.capeL = f(a.capeL, b.capeL); p.jaw = f(a.jaw, b.jaw); p.squash = f(a.squash, b.squash); p.incF = f(a.incF, b.incF); p.incL = f(a.incL, b.incL);
    auto alvo = [&](V3 x, float kx, V3 y, float ky) { return kx <= 0 ? y : ky <= 0 ? x : v(x, y); }; auto rumo = [&](V3 x, float kx, V3 y, float ky) { return kx <= 0 ? y : ky <= 0 ? x : gira(x, y, t); }; // sem alvo de um lado, vale o alvo do outro
    p.mR = alvo(a.mR, a.kR, b.mR, b.kR); p.cR = alvo(a.cR, a.kR, b.cR, b.kR); p.kR = f(a.kR, b.kR); p.mL = alvo(a.mL, a.kL, b.mL, b.kL); p.cL = alvo(a.cL, a.kL, b.cL, b.kL); p.kL = f(a.kL, b.kL); p.aY = rumo(a.aY, a.kA, b.aY, b.kA); p.aX = rumo(a.aX, a.kA, b.aX, b.kA); p.kA = f(a.kA, b.kA); p.bY = rumo(a.bY, a.kB, b.bY, b.kB); p.bX = rumo(a.bX, a.kB, b.bX, b.kB); p.kB = f(a.kB, b.kB);
    p.seg = alvo(a.seg, a.kS, b.seg, b.kS); p.kS = f(a.kS, b.kS); p.segE = a.kS > 0 && (b.kS <= 0 || t < .5f) ? a.segE : b.segE; p.fL = v(a.fL, b.fL); p.fR = v(a.fR, b.fR); p.kF = f(a.kF, b.kF); p.gL = f(a.gL, b.gL); p.gR = f(a.gR, b.gR); p.oL = f(a.oL, b.oL); p.oR = f(a.oR, b.oR); return p;
}
float passadaHum(float spd) { return lerpf(8.2f, 4.1f, smooth(.50f, .85f, spd)); } // radianos do ciclo por casa andada: o pe apoiado anda junto com o chao
float ritmoHum(int j, float s) { return j == J_PEDRA ? 5.2f : j == J_MORTO ? 8.6f : j == J_GOBLIN ? lerpf(8.4f, 5.6f, smooth(.5f, .85f, s)) : j == J_PLACA ? lerpf(7.8f, 4.6f, smooth(.5f, .85f, s)) : j == J_COGU ? 9.f : j == J_MANTO ? lerpf(8.2f, 5.8f, smooth(.5f, .85f, s)) : passadaHum(s); }
int jeitoDe(const CLook& k) { const Look& l = k.hum; switch (l.body) { case BD_BONES: return J_OSSO; case BD_ROCK: case BD_ICE: case BD_CRYSTAL: case BD_MAGMA: case BD_BARK: return J_PEDRA; case BD_PLATE: return J_PLACA; case BD_RAGS: return l.ears ? J_GOBLIN : J_MORTO; case BD_ROBE: return J_MANTO; default: return l.hat == HT_SHROOM ? J_COGU : J_NORMAL; } }
float passada(const CLook& k, float spd) {
    float s = clampf(spd); switch (k.rig) {
    case RG_HUM: return ritmoHum(jeitoDe(k), s);
    case RG_QUAD: { float H = pernaQuad(k.var), C = k.var == QV_BUNNY ? lerpf(.62f, 1.25f, s) : lerpf(lerpf(2.2f * H + .15f, 2.9f * H + .20f, smooth(.18f, .42f, s)), 4.3f * H + .25f, smooth(.62f, .90f, s)); return TAU / std::max(.62f, C); }
    case RG_VIDA: { extern float faunaPassada(int); return faunaPassada(k.var); } case RG_MINA: return minas::feraPassada(k.var); case RG_SPIDER: return 6.6f; case RG_HEN: return 11.f; case RG_WORM: return 3.4f; case RG_DRAGON: return 2.6f; default: return 3.3f; }
}
