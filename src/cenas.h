// Cenas vivas no caminho (frente vida): uma por vez, sempre a frente de quem anda e fora da tela; deixam rastro no mundo
#pragma once
#include "vida.h"
namespace cena {
void cria(); void quadro(float dt); void desenha(); void zera(); bool ativa(); int vistas(); void zeraVistas(); int tipos(); const char* nome(int t);
bool meu(const Npc& n); void npc(Npc& n, float dt); void menu(int i, const string& texto); void conversa(int i, bool primeira); bool pinta(Npc& n, bool foco); // desvios de estrada.cpp para os ids 9101 a 9104
void firmes(const std::function<void(V3, float)>& f); string forca(int tipo); string diz(); V3 onde(); int tipo(); bool anda(Npc& n, V3 alvo, float v, float dt, float perto = .4f); /* gente andando com desvio */ void puxa(); // so nas provas
}
