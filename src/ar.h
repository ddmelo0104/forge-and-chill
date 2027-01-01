// Arquivador simetrico do salvamento: a mesma funcao grava e le. Campo novo entra sempre no fim do bloco.
#pragma once
#include "core.h"
#include <cstring>
typedef vector<u8> Buf;
struct Ar { bool wr = true, bad = false; Buf b; const u8* p = nullptr, * e = nullptr;
    void raw(void* d, size_t n) { if (wr) { const u8* s = (const u8*)d; b.insert(b.end(), s, s + n); } else if ((size_t)(e - p) < n) p = e; else { memcpy(d, p, n); p += n; } }
    template<class T> Ar& operator&(T& v) { raw(&v, sizeof(T)); return *this; } Ar& operator&(bool& v) { u8 k = v; raw(&k, 1); if (!wr) v = k != 0; return *this; } Ar& operator&(string& s) { u32 n = wr ? (u32)s.size() : 0; raw(&n, 4); if (wr) raw(&s[0], n); else { if (n > (size_t)(e - p)) { n = 0; bad = true; } s.assign((const char*)p, n); p += n; } return *this; }
    template<class T, class F> void vec(vector<T>& v, F f) { u32 n = wr ? (u32)v.size() : 0; raw(&n, 4); if (!wr) { if (n > (size_t)(e - p)) { n = 0; bad = true; } v.clear(); v.resize(n); } for (auto& x : v) f(x); } template<class T> void pod(vector<T>& v) { vec(v, [&](T& x) { raw(&x, sizeof(T)); }); } };
struct Item; void arItem(Ar& a, Item& i); // save.cpp: grava e le um item inteiro, casando pela chave
void arObj(Ar& a, u16& o); void arMon(Ar& a, int& m); void arIt(Ar& a, u16& it); // indices que mudam de versao para versao: casados pela chave
