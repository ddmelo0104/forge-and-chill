// Desenho grosso do continente da 2.0: um mar no meio, a capital numa ilha dentro dele e as outras regioes em volta, tortas e desiguais.
// Tudo em casas de 4 celulas e so com contas (nada de camada, objeto ou G): o gerador (gen.cpp) le daqui e poe o detalhe fino.
#pragma once
#include "mapa.h"
struct Mundo {
    static constexpr int K = 4, M = WORLD / K, NR = REGS; u32 s = 1; static size_t at(int i, int j) { return (size_t)j * M + i; } static float pos(int i) { return i * (float)K + 2; } static bool in(int i, int j) { return i >= 0 && j >= 0 && i < M && j < M; }
    vector<float> ds;   // M*M*NR: quao longe a casa esta de cada regiao (ordem de regIx), ja com a borda torta
    vector<float> mar;  // distancia ate a agua: > 0 terra, < 0 agua
    vector<u8> dentro;  // agua: 1 mar de dentro, estreitos e fiordes; 2 oceano
    vector<float> cume; // serras de dentro das regioes: > 0 rocha
    vector<u8> sub;     // SubReg de cada casa
    vector<float> forca; // 0 na borda da mancha, 1 no meio dela
    vector<u8> firme;   // 1 = faz parte de uma terra grande (e nao de uma ilhota)
    vector<V2> tw;      // torcao ja pronta de cada casa
    struct Passo { float x, z, r; int a, b; bool tunel; V2 n; string nome; }; vector<Passo> passos; // vao nas serras de divisa
    struct Mancha { float x, z, rx, rz, a; int sub; }; vector<Mancha> manchas; V2 marco[REGS]; V2 vulcao, ilha; // ilha = centro de Lumieira
    struct Rio { vector<V2> p; float w; u8 tipo; }; vector<Rio> rios; // rios grandes, da nascente ate a foz. tipo: 0 comum, 1 canion
    struct Ponte { vector<V2> p; float w; int a, b; string nome; }; vector<Ponte> pontes; V2 cidade[16]; // pontes de pedra e o lugar de cada cidade (ordem de TownId)
    int ilhaRubra = 0; V2 torce(float x, float z) const; // da posicao de verdade para a da regua
    V2 acha(float u, float v, int reg, float folga, float marMin, float marMax = 1e9f, float raio = 420) const; // a casa da regiao mais perto do ponto da regua que tenha folga ate a divisa e distancia certa do mar
    void faz(u32 seed); // tudo de uma vez (~0,3 s)
    float le(const vector<float>& f, float x, float z) const { const float u = clampf((x - 2) / K, 0, M - 1.001f), v = clampf((z - 2) / K, 0, M - 1.001f); const int i = (int)u, j = (int)v; const float a = u - i, b = v - j; const float* p = &f[at(i, j)]; return lerpf(lerpf(p[0], p[1], a), lerpf(p[M], p[M + 1], a), b); }
    void dist(float x, float z, float* d) const { const float u = clampf((x - 2) / K, 0, M - 1.001f), v = clampf((z - 2) / K, 0, M - 1.001f); const int i = (int)u, j = (int)v; const float a = u - i, b = v - j, w0 = (1 - a) * (1 - b), w1 = a * (1 - b), w2 = (1 - a) * b, w3 = a * b; const float* p = &ds[at(i, j) * NR], * q = p + (size_t)M * NR; for (int r = 0; r < NR; r++) d[r] = p[r] * w0 + p[r + NR] * w1 + q[r] * w2 + q[r + NR] * w3; }
    void perto(const float* d, int& a, int& b, float& bd) const { a = 0; b = 1; float m = 1e9f, n = 1e9f; for (int r = 0; r < NR; r++) if (d[r] < m) { n = m; b = a; m = d[r]; a = r; } else if (d[r] < n) { n = d[r]; b = r; } bd = (n - m) * .5f; } // a = regiao, b = a vizinha, bd = distancia ate a divisa
    float vao(float x, float z) const; // 0 no meio de uma passagem, 1 longe delas
    struct Divisa { u8 tipo; float larg; }; Divisa divisa(int a, int b) const; // ordem de regIx
};
enum DivTipo : u8 { DV_SUAVE = 0, DV_SERRA, DV_FALESIA, DV_MURO /* serra grossa, so a passagem marcada */, DV_RIO };
inline int ixReg(int k) { return k < 9 ? k : R_MATA + k - 9; } // o contrario de regIx
inline V2 tremida(float x, float z, u32 s) { return V2(x + (vnoise(x * .055f, z * .055f, s + 42) - .5f) * 18 + (vnoise(x * .17f, z * .17f, s + 43) - .5f) * 5, z + (vnoise(x * .055f + 9, z * .055f, s + 44) - .5f) * 18 + (vnoise(x * .17f + 9, z * .17f, s + 45) - .5f) * 5); } // borda das casas grossas com cara de natureza; o gerador e mapa::sub usam a mesma
inline size_t casaDe(V2 p) { return Mundo::at(clampT(ifloor(p.x / Mundo::K), 0, Mundo::M - 1), clampT(ifloor(p.y / Mundo::K), 0, Mundo::M - 1)); }
namespace mapa { void recebe(const Mundo& m); } // f_mapa.cpp: o gerador entrega o desenho pronto; daqui sai o que fica gravado na jornada
