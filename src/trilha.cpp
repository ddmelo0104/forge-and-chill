// Caminho a pe, casa por casa, do jeito que o heroi anda: serve para o bicho dourado, os viajantes e as cenas so mandarem alguem a um lugar onde da para chegar
#include "vida.h"
#include "objs.h"
namespace vida {
bool trilha(V3 de, float mn, float mx, vector<V3>& pts, const std::function<float(int, int, int)>& nota, int janela) {
    Layer& l = *G.cur; const int R = janela, N = R * 2 + 1, cx = ifloor(de.x), cz = ifloor(de.z); static vector<short> di; static vector<int> pai, fila; di.assign(N * N, -1); pai.assign(N * N, -1); fila.clear(); auto id = [&](int x, int z) { return (z - cz + R) * N + x - cx + R; };
    auto anda = [&](int x, int z) { return l.in(x, z) && freeSpot(l, x, z) && !isLiquid(l.g(x, z)); }; fila.push_back(id(cx, cz)); di[fila[0]] = 0; float melhor = 0; int fim = -1;
    for (size_t h = 0; h < fila.size(); h++) { const int i = fila[h], x = i % N - R + cx, z = i / N - R + cz, d = di[i]; if (d >= mn) { const float n = nota(x, z, d); if (n > melhor) { melhor = n; fim = i; } } if (d >= mx) continue;
        for (int k = 0; k < 4; k++) { static const int DX[4] = { 1, -1, 0, 0 }, DZ[4] = { 0, 0, 1, -1 }; const int X = x + DX[k], Z = z + DZ[k]; if (std::abs(X - cx) > R || std::abs(Z - cz) > R || di[id(X, Z)] >= 0 || !anda(X, Z) || std::abs(l.L(X, Z) - l.L(x, z)) > 1) continue; di[id(X, Z)] = (short)(d + 1); pai[id(X, Z)] = i; fila.push_back(id(X, Z)); } }
    if (fim < 0) return false; pts.clear(); for (int i = fim; i >= 0; i = pai[i]) { const int x = i % N - R + cx, z = i / N - R + cz; pts.push_back(V3(x + .5f, (float)l.L(x, z), z + .5f)); } std::reverse(pts.begin(), pts.end());
    for (int volta = 0; volta < 2; volta++) for (size_t i = 1; i + 1 < pts.size(); i++) { const V3 m = (pts[i - 1] + pts[i + 1]) * .5f; if (m.y == pts[i].y && anda(ifloor(m.x), ifloor(m.z)) && l.L(ifloor(m.x), ifloor(m.z)) == (int)pts[i].y) { pts[i].x = m.x; pts[i].z = m.z; } } // tira a escadinha
    return true;
}
}
