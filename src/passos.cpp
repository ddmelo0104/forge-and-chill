// Passos: pe firme no chao, joelho que dobra sozinho e o ritmo de cada corpo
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
HPose misturaPose(const HPose& a, const HPose& b, float t) {
    if (t <= 0) return a; if (t >= 1) return b; HPose p; auto f = [&](float x, float y) { return x + (y - x) * t; }; auto v = [&](V3 x, V3 y) { return x + (y - x) * t; }; auto w = [&](float x, float y) { return x < -5 || y < -5 ? (t < .5f ? x : y) : f(x, y); };
    p.root = v(a.root, b.root); p.yaw = f(a.yaw, b.yaw); p.pitch = f(a.pitch, b.pitch); p.roll = f(a.roll, b.roll); p.torso = v(a.torso, b.torso); p.head = v(a.head, b.head); p.armL = v(a.armL, b.armL); p.armR = v(a.armR, b.armR); p.legL = v(a.legL, b.legL); p.legR = v(a.legR, b.legR); p.foreL = f(a.foreL, b.foreL); p.foreR = f(a.foreR, b.foreR); p.shinL = f(a.shinL, b.shinL); p.shinR = f(a.shinR, b.shinR); p.cape = f(a.cape, b.cape); p.cape2 = f(a.cape2, b.cape2); p.jaw = f(a.jaw, b.jaw); p.handR = v(a.handR, b.handR); p.handL = v(a.handL, b.handL); p.squash = f(a.squash, b.squash); p.th = w(a.th, b.th); p.thL = w(a.thL, b.thL); p.giro = f(a.giro, b.giro); p.incF = f(a.incF, b.incF); p.incL = f(a.incL, b.incL); return p;
}
float passadaHum(float spd) { return lerpf(6.0f, 3.3f, smooth(.50f, .85f, spd)); } // radianos do ciclo por casa andada
int jeitoDe(const CLook& k) { const Look& l = k.hum; switch (l.body) { case BD_BONES: return J_OSSO; case BD_ROCK: case BD_ICE: case BD_CRYSTAL: case BD_MAGMA: case BD_BARK: return J_PEDRA; case BD_PLATE: return J_PLACA; case BD_RAGS: return l.ears ? J_GOBLIN : J_MORTO; case BD_ROBE: return J_MANTO; default: return l.hat == HT_SHROOM ? J_COGU : J_NORMAL; } }
float passada(const CLook& k, float spd) {
    float s = clampf(spd); switch (k.rig) {
    case RG_HUM: { int j = jeitoDe(k); return j == J_PEDRA ? 4.2f : j == J_MORTO ? 5.2f : j == J_GOBLIN ? 5.0f : j == J_PLACA ? lerpf(5.4f, 4.0f, s) : passadaHum(s); }
    case RG_QUAD: { float H = pernaQuad(k.var), C = k.var == QV_BUNNY ? lerpf(.62f, 1.25f, s) : lerpf(lerpf(2.2f * H + .15f, 2.9f * H + .20f, smooth(.18f, .42f, s)), 4.3f * H + .25f, smooth(.62f, .90f, s)); return TAU / std::max(.62f, C); }
    case RG_SPIDER: return 6.6f; case RG_HEN: return 11.f; case RG_WORM: return 3.4f; case RG_DRAGON: return 2.6f; default: return 3.3f; }
}
