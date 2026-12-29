#include "core.h"
#include <cstdarg>
#include <chrono>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <unistd.h>
#include <signal.h>
#include <dirent.h>
#endif

Rng grng(20261229);

Col hsv(float h, float s, float v) {
    h = fractf(h) * 6; s = clampf(s); v = clampf(v);
    int i = (int)h; float f = h - i, p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
    float r, g, b;
    switch (i % 6) { case 0: r = v; g = t; b = p; break; case 1: r = q; g = v; b = p; break; case 2: r = p; g = v; b = t; break;
        case 3: r = p; g = q; b = v; break; case 4: r = t; g = p; b = v; break; default: r = v; g = p; b = q; }
    return Col((int)(r * 255 + .5f), (int)(g * 255 + .5f), (int)(b * 255 + .5f));
}
void rgb2hsv(Col c, float& h, float& s, float& v) {
    float r = c.r / 255.f, g = c.g / 255.f, b = c.b / 255.f, mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b)), d = mx - mn;
    v = mx; s = mx > 0 ? d / mx : 0; h = 0;
    if (d > 1e-5f) { if (mx == r) h = (g - b) / d; else if (mx == g) h = 2 + (b - r) / d; else h = 4 + (r - g) / d; h /= 6; if (h < 0) h += 1; }
}
Col shade(Col c, float k) {
    float h, s, v; rgb2hsv(c, h, s, v);
    float target = k < 0 ? 0.70f : 0.13f, amt = std::fabs(k) * 0.22f;
    float d = target - h; if (d > .5f) d -= 1; if (d < -.5f) d += 1;
    if (s > 0.04f) h = fractf(h + d * amt + 1);
    if (k < 0) { v *= 1 + k * 0.85f; s = clampf(s * (1 - k * 0.25f)); }
    else { v = v + (1 - v) * k * 0.75f; s *= 1 - k * 0.35f; }
    Col o = hsv(h, s, v); o.a = c.a; return o;
}
Col hueShift(Col c, float dh, float ds, float dv) { float h, s, v; rgb2hsv(c, h, s, v); Col o = hsv(h + dh + 1, clampf(s + ds), clampf(v + dv)); o.a = c.a; return o; }

float vnoise(float x, float y, u32 seed) {
    int xi = ifloor(x), yi = ifloor(y); float fx = x - xi, fy = y - yi;
    fx = fx * fx * fx * (fx * (fx * 6 - 15) + 10); fy = fy * fy * fy * (fy * (fy * 6 - 15) + 10);
    float a = hash01(xi, yi, seed), b = hash01(xi + 1, yi, seed), c = hash01(xi, yi + 1, seed), d = hash01(xi + 1, yi + 1, seed);
    return lerpf(lerpf(a, b, fx), lerpf(c, d, fx), fy);
}
float fbm(float x, float y, u32 seed, int oct) {
    float s = 0, a = 0.5f, t = 0;
    for (int i = 0; i < oct; i++) { s += a * vnoise(x, y, seed + i * 131); t += a; a *= 0.5f; float nx = x * 1.6f - y * 1.2f + 17.3f, ny = x * 1.2f + y * 1.6f + 9.1f; x = nx; y = ny; }
    return s / t;
}
float ridge(float x, float y, u32 seed, int oct) {
    float s = 0, a = 0.5f, t = 0;
    for (int i = 0; i < oct; i++) { float n = 1 - std::fabs(vnoise(x, y, seed + i * 77) * 2 - 1); s += a * n * n; t += a; a *= 0.5f; float nx = x * 1.6f - y * 1.2f + 3.7f, ny = x * 1.2f + y * 1.6f + 5.9f; x = nx; y = ny; }
    return s / t;
}
float worley(float x, float y, u32 seed, float* second, u32* id) {
    int xi = ifloor(x), yi = ifloor(y); float d1 = 9, d2 = 9; u32 best = 0;
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) {
        u32 h = hash2(xi + i, yi + j, seed); float px = xi + i + (h & 0xFFFF) / 65536.f, py = yi + j + (h >> 16) / 65536.f;
        float dx = px - x, dy = py - y, d = std::sqrt(dx * dx + dy * dy);
        if (d < d1) { d2 = d1; d1 = d; best = h; } else if (d < d2) d2 = d;
    }
    if (second) *second = d2; if (id) *id = best; return d1;
}

string fmt(const char* f, ...) { char b[4096]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); return b; }
#ifdef _WIN32
// pasta AppData em bytes que o fopen entende, mesmo quando o nome de usuario tem letras fora da pagina de codigos (ai vale o nome curto 8.3)
static string roaming() {
    wchar_t w[1024], c[1024]; DWORD n = GetEnvironmentVariableW(L"APPDATA", w, 1000); if (!n || n >= 1000) return "";
    auto conv = [](const wchar_t* s, string& o) { char b[4096]; BOOL bad = FALSE; bool u8 = GetACP() == CP_UTF8; if (WideCharToMultiByte(CP_ACP, u8 ? 0 : WC_NO_BEST_FIT_CHARS, s, -1, b, sizeof b, nullptr, u8 ? nullptr : &bad) <= 0 || bad) return false; o = b; return true; };
    string o; if (conv(w, o)) return o; n = GetShortPathNameW(w, c, 1000); if (n && n < 1000 && conv(c, o)) return o; return "";
}
#else
static string homeDir() { const char* h = getenv("FORGE_DIR"); if (!h) h = getenv("HOME"); return h ? h : "."; }
#endif
string dataDir() {
    static string dir;
    if (!dir.empty()) return dir;
#ifdef _WIN32
    string ap = roaming(); auto works = [](const string& d) { _mkdir(d.c_str()); FILE* t = fopen((d + "\\log.txt").c_str(), "a"); if (t) fclose(t); return t != nullptr; };
    dir = ap + "\\ForgeAndChill"; if (ap.empty() || !works(dir)) { dir = "ForgeAndChill"; works(dir); } dir += "\\"; // sem acesso ao AppData: guarda ao lado do jogo
#else
    dir = homeDir() + "/.forge-and-chill"; mkdir(dir.c_str(), 0755); dir += "/";
#endif
    return dir;
}
void logf(const char* f, ...) {
    static FILE* fp = nullptr; static bool tried = false;
    if (!tried) { tried = true; fp = fopen((dataDir() + "log.txt").c_str(), "w"); }
    char b[4096]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a);
    if (fp) { fputs(b, fp); fputc('\n', fp); fflush(fp); }
#ifndef _WIN32
    fprintf(stderr, "%s\n", b);
#endif
}
bool writeFile(const string& path, const void* data, size_t n) {
    string tmp = path + ".tmp"; FILE* f = fopen(tmp.c_str(), "wb"); if (!f) return false;
    bool ok = fwrite(data, 1, n, f) == n; ok = fclose(f) == 0 && ok; if (!ok) { remove(tmp.c_str()); return false; }
#ifdef _WIN32
    return MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING) != 0;
#else
    return rename(tmp.c_str(), path.c_str()) == 0;
#endif
}
bool readFile(const string& path, vector<u8>& out) {
    FILE* f = fopen(path.c_str(), "rb"); if (!f) return false;
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); out.resize(n > 0 ? n : 0);
    size_t r = n > 0 ? fread(out.data(), 1, n, f) : 0; fclose(f); return (long)r == n;
}
bool fileExists(const string& path) { struct stat st; return stat(path.c_str(), &st) == 0; }
// ate a 1.1 o jogo se chamava Brasa & Breu: na primeira abertura copia jornadas, opcoes e fotos da pasta antiga, que fica como estava.
// Nunca passa por cima de nada; o arquivo-marca so nasce quando tudo foi copiado, para jornada apagada depois nao voltar
void importOld() {
    string to = dataDir(), mark = to + "veio-do-brasa-e-breu.txt"; if (fileExists(mark)) return; vector<string> from; int n = 0; bool ok = true;
#ifdef _WIN32
    string ap = roaming(); if (!ap.empty()) from.push_back(ap + "\\BrasaEBreu\\"); from.push_back("BrasaEBreu\\");
    auto photos = [](const string& d) { vector<string> v; WIN32_FIND_DATAA e; HANDLE h = FindFirstFileA((d + "foto_*.png").c_str(), &e); if (h != INVALID_HANDLE_VALUE) { do v.push_back(e.cFileName); while (FindNextFileA(h, &e)); FindClose(h); } return v; };
#else
    from.push_back(homeDir() + "/.brasa-e-breu/");
    auto photos = [](const string& d) { vector<string> v; if (DIR* h = opendir(d.c_str())) { while (dirent* e = readdir(h)) { string s = e->d_name; if (s.size() > 9 && s.compare(0, 5, "foto_") == 0 && s.compare(s.size() - 4, 4, ".png") == 0) v.push_back(s); } closedir(h); } return v; };
#endif
    for (auto& f : from) {
        auto copy = [&](const string& s) { if (!fileExists(f + s)) return; vector<u8> b; if (readFile(f + s, b) && writeFile(to + s, b.data(), b.size())) n++; else { ok = false; logf("nao consegui copiar %s da pasta antiga", s.c_str()); } };
        for (int s = 1; s <= 3; s++) { string j = fmt("jornada%d.brs", s); if (fileExists(to + j) || fileExists(to + j + ".bak")) continue; copy(j + ".bak"); copy(j); }
        for (auto& s : photos(f)) if (!fileExists(to + s)) copy(s);
        if (!fileExists(to + "opcoes.txt")) copy("opcoes.txt");
    }
    if (n) logf("%d arquivos trazidos da pasta do Brasa & Breu%s", n, ok ? "" : ", faltaram alguns");
    if (n && ok) { string t = "As jornadas, opções e fotos desta pasta vieram da pasta BrasaEBreu, de quando\r\no jogo se chamava Brasa & Breu. A pasta antiga continua como estava. Se tudo\r\nestiver certo no Forge & Chill, ela pode ser apagada.\r\n\r\nNão apague este arquivo: sem ele, o jogo copiaria tudo de novo.\r\n"; writeFile(mark, t.data(), t.size()); }
}
void removeFile(const string& path) { remove(path.c_str()); }
double nowSec() { using namespace std::chrono; static auto t0 = steady_clock::now(); return duration<double>(steady_clock::now() - t0).count(); }
string romanNum(int n) { static const int v[] = { 1000,900,500,400,100,90,50,40,10,9,5,4,1 }; static const char* s[] = { "M","CM","D","CD","C","XC","L","XL","X","IX","V","IV","I" }; string r; for (int i = 0; i < 13; i++) while (n >= v[i]) { r += s[i]; n -= v[i]; } return r; }

#ifdef _WIN32
void showFatal(const char* title, const char* msg) { MessageBoxA(NULL, msg, title, MB_OK | MB_ICONERROR); }
static LONG WINAPI crashFilter(EXCEPTION_POINTERS* e) {
    HMODULE base = GetModuleHandleA(NULL);
    logf("ERRO FATAL: codigo 0x%08lx em +0x%llx", (unsigned long)e->ExceptionRecord->ExceptionCode, (unsigned long long)((char*)e->ExceptionRecord->ExceptionAddress - (char*)base));
    string m = "O jogo encontrou um erro e precisou fechar.\nSeu ultimo salvamento automatico esta seguro.\n\nDetalhes em:\n" + dataDir() + "log.txt";
    MessageBoxA(NULL, m.c_str(), JOGO, MB_OK | MB_ICONERROR);
    return EXCEPTION_EXECUTE_HANDLER;
}
void installCrashHandler() { SetUnhandledExceptionFilter(crashFilter); }
#else
void showFatal(const char* title, const char* msg) { fprintf(stderr, "%s: %s\n", title, msg); }
void installCrashHandler() {}
#endif
