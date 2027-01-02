// Coisa para colher em cada regiao: dezenove plantas que so crescem num canto do mundo. Cada uma tem jeito proprio na panela e serve na alquimia (frente vida)
#pragma once
#include "vida.h"
struct Ingr;
namespace colhe {
void objetos(); void itens(); void receitas(); bool malha(const string& chave, MB& m); // figura do item, usada por itemMesh
void semeia(Layer& l, WorldInfo& w, u32 seed, bool antiga); bool tem(const Layer& l); // antiga: so onde ninguem passou
void quebrou(Layer& l, int x, int z, const ObjDef& d); void quadro(float dt); /* brilho discreto de quem esta por perto */ void comandos(); void planta(int i, V3 p); int tipos(); int daRegiao(int reg, int n); void daMochila(int i);
}
