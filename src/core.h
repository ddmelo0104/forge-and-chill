// Forge & Chill - nucleo: tipos, matematica, aleatorio, ruido, arquivos
#pragma once
#include <cstdint>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>
#include <map>
#include <functional>
#include <set>
#include <algorithm>
#include <memory>

#define JOGO "Forge & Chill"
#define VERSAO "2.0 prévia 2"

typedef uint8_t u8; typedef int8_t i8; typedef uint16_t u16; typedef int16_t i16;
typedef uint32_t u32; typedef int32_t i32; typedef uint64_t u64; typedef int64_t i64;
using std::string; using std::vector;

constexpr float TAU = 6.28318530718f;
constexpr float PIF = 3.14159265359f;

template<class T> inline T clampT(T v, T a, T b) { return v < a ? a : (v > b ? b : v); }
inline float clampf(float v, float a = 0.f, float b = 1.f) { return v < a ? a : (v > b ? b : v); }
inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }
inline float smooth(float a, float b, float x) { float t = clampf((x - a) / (b - a)); return t * t * (3 - 2 * t); }
inline float approach(float v, float target, float step) { return v < target ? std::min(v + step, target) : std::max(v - step, target); }
inline float damp(float v, float target, float k, float dt) { return target + (v - target) * std::exp(-k * dt); }
inline float fractf(float x) { return x - std::floor(x); }
inline float wrapAngle(float a) { while (a > PIF) a -= TAU; while (a < -PIF) a += TAU; return a; }
inline float angDamp(float a, float t, float k, float dt) { return a + wrapAngle(t - a) * (1.f - std::exp(-k * dt)); }
inline int ifloor(float x) { return (int)std::floor(x); }
inline int imod(int a, int b) { int r = a % b; return r < 0 ? r + b : r; }

struct V2 { float x = 0, y = 0; V2() {} V2(float a, float b) : x(a), y(b) {} };
inline V2 operator+(V2 a, V2 b) { return { a.x + b.x, a.y + b.y }; }
inline V2 operator-(V2 a, V2 b) { return { a.x - b.x, a.y - b.y }; }
inline V2 operator*(V2 a, float s) { return { a.x * s, a.y * s }; }
inline float dot(V2 a, V2 b) { return a.x * b.x + a.y * b.y; }
inline float len(V2 a) { return std::sqrt(dot(a, a)); }
inline V2 norm(V2 a) { float l = len(a); return l > 1e-6f ? a * (1.f / l) : V2(0, 0); }

struct V3 { float x = 0, y = 0, z = 0; V3() {} V3(float a, float b, float c) : x(a), y(b), z(c) {} };
inline V3 operator+(V3 a, V3 b) { return { a.x + b.x, a.y + b.y, a.z + b.z }; }
inline V3 operator-(V3 a, V3 b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
inline V3 operator-(V3 a) { return { -a.x, -a.y, -a.z }; }
inline V3 operator*(V3 a, float s) { return { a.x * s, a.y * s, a.z * s }; }
inline V3 operator*(V3 a, V3 b) { return { a.x * b.x, a.y * b.y, a.z * b.z }; }
inline V3& operator+=(V3& a, V3 b) { a = a + b; return a; }
inline V3& operator-=(V3& a, V3 b) { a = a - b; return a; }
inline V3& operator*=(V3& a, float s) { a = a * s; return a; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { float l = len(a); return l > 1e-6f ? a * (1.f / l) : V3(0, 1, 0); }
inline V3 lerp(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline float distXZ(V3 a, V3 b) { float x = a.x - b.x, z = a.z - b.z; return std::sqrt(x * x + z * z); }

// matriz 4x4 em ordem de coluna
struct M4 {
    float m[16];
    static M4 id() { M4 r; memset(r.m, 0, sizeof r.m); r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1; return r; }
    static M4 T(V3 p) { M4 r = id(); r.m[12] = p.x; r.m[13] = p.y; r.m[14] = p.z; return r; }
    static M4 S(V3 s) { M4 r = id(); r.m[0] = s.x; r.m[5] = s.y; r.m[10] = s.z; return r; }
    static M4 S(float s) { return S(V3(s, s, s)); }
    static M4 RX(float a) { M4 r = id(); float c = std::cos(a), s = std::sin(a); r.m[5] = c; r.m[6] = s; r.m[9] = -s; r.m[10] = c; return r; }
    static M4 RY(float a) { M4 r = id(); float c = std::cos(a), s = std::sin(a); r.m[0] = c; r.m[2] = -s; r.m[8] = s; r.m[10] = c; return r; }
    static M4 RZ(float a) { M4 r = id(); float c = std::cos(a), s = std::sin(a); r.m[0] = c; r.m[1] = s; r.m[4] = -s; r.m[5] = c; return r; }
    V3 pt(V3 p) const { return { m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12], m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13], m[2] * p.x + m[6] * p.y + m[10] * p.z + m[14] }; }
    V3 dir(V3 p) const { return { m[0] * p.x + m[4] * p.y + m[8] * p.z, m[1] * p.x + m[5] * p.y + m[9] * p.z, m[2] * p.x + m[6] * p.y + m[10] * p.z }; }
};
inline M4 operator*(const M4& a, const M4& b) {
    M4 r;
    for (int c = 0; c < 4; c++) for (int i = 0; i < 4; i++)
        r.m[c * 4 + i] = a.m[i] * b.m[c * 4] + a.m[4 + i] * b.m[c * 4 + 1] + a.m[8 + i] * b.m[c * 4 + 2] + a.m[12 + i] * b.m[c * 4 + 3];
    return r;
}

// ---------- cor ----------
struct Col {
    u8 r = 255, g = 255, b = 255, a = 255;
    Col() {} Col(int R, int G, int B, int A = 255) : r((u8)clampT(R, 0, 255)), g((u8)clampT(G, 0, 255)), b((u8)clampT(B, 0, 255)), a((u8)clampT(A, 0, 255)) {}
};
inline Col hex(u32 h, int a = 255) { return Col((h >> 16) & 255, (h >> 8) & 255, h & 255, a); }
inline Col mix(Col a, Col b, float t) { t = clampf(t); return Col((int)std::lround(lerpf(a.r, b.r, t)), (int)std::lround(lerpf(a.g, b.g, t)), (int)std::lround(lerpf(a.b, b.b, t)), (int)std::lround(lerpf(a.a, b.a, t))); }
inline Col mulc(Col a, float s) { return Col((int)(a.r * s), (int)(a.g * s), (int)(a.b * s), a.a); }
inline V3 toV3(Col c) { return { c.r / 255.f, c.g / 255.f, c.b / 255.f }; }
inline Col withA(Col c, int a) { c.a = (u8)clampT(a, 0, 255); return c; }
Col hsv(float h, float s, float v);
void rgb2hsv(Col c, float& h, float& s, float& v);
Col shade(Col c, float k); // k<0 escurece puxando p/ azul-roxo, k>0 clareia puxando p/ amarelo
Col hueShift(Col c, float dh, float ds = 0, float dv = 0);

// ---------- aleatorio ----------
inline u32 hashU(u32 x) { x ^= x >> 16; x *= 0x7feb352dU; x ^= x >> 15; x *= 0x846ca68bU; x ^= x >> 16; return x; }
inline u32 hash2(int x, int y, u32 seed = 0) { return hashU((u32)x * 0x9E3779B1U ^ hashU((u32)y * 0x85EBCA77U ^ seed * 0xC2B2AE3DU)); }
inline float hash01(int x, int y, u32 seed = 0) { return (hash2(x, y, seed) >> 8) * (1.f / 16777216.f); }
struct Rng {
    u32 s;
    explicit Rng(u32 seed = 1) : s(hashU(seed + 0x9E3779B9U) | 1u) {}
    u32 next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    float f() { return (next() >> 8) * (1.f / 16777216.f); }
    float f(float a, float b) { return a + (b - a) * f(); }
    int i(int a, int b) { return b <= a ? a : a + (int)(next() % (u32)(b - a + 1)); } // inclusivo
    bool chance(float p) { return f() < p; }
    template<class T> const T& pick(const vector<T>& v) { return v[next() % v.size()]; }
    V3 inSphere() { for (;;) { V3 p(f(-1, 1), f(-1, 1), f(-1, 1)); if (dot(p, p) <= 1) return p; } }
    V2 inCircle() { for (;;) { V2 p(f(-1, 1), f(-1, 1)); if (dot(p, p) <= 1) return p; } }
};
extern Rng grng; // aleatorio geral do jogo (efeitos, combate)

// ---------- ruido ----------
float vnoise(float x, float y, u32 seed);            // 0..1
float fbm(float x, float y, u32 seed, int oct = 4);  // 0..1
float ridge(float x, float y, u32 seed, int oct = 4);// 0..1 (cristas)
float worley(float x, float y, u32 seed, float* second = nullptr, u32* id = nullptr); // distancia ao ponto mais proximo

// ---------- texto / arquivos ----------
string fmt(const char* f, ...);
void logf(const char* f, ...);
string dataDir();                       // pasta gravavel do jogo
void importOld();                       // traz as jornadas de quando o jogo se chamava Brasa & Breu
bool writeFile(const string& path, const void* data, size_t n);
bool readFile(const string& path, vector<u8>& out);
bool fileExists(const string& path);
void removeFile(const string& path);
double nowSec();
void showFatal(const char* title, const char* msg);
void installCrashHandler();
string romanNum(int n);
