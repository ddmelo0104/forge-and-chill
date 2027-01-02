// Viajantes: gente com nome que anda de uma cidade a outra pelas estradas, dorme ao lado do fogo, conta boato e lembra de quem encontrou (frente vida)
#pragma once
#include "vida.h"
struct Ar;
namespace viaj {
int tipos(); const char* nome(int v); const char* oficio(int v); int laco(int v); string onde(int v); bool esperaRecado(int v); int conhecidos(); // para o diario
void cria(); bool meu(const Npc& n); void npc(Npc& n, float dt); void conversa(int i, bool primeira); void menu(int i, const string& texto); // desvios de cenas.cpp para os ids 9301 a 9303
void quadro(float dt); void desenha(); void zera(); void io(Ar& a); void pronto(); void firmes(const std::function<void(V3, float)>& f); string prova(int v, V3 d = V3()); void comandos();
}
