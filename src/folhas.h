// Folhas soltas de diario: nove series de gente que ja passou por aqui. Aparecem nos lugares de beira de caminho e, as vezes, voando (frente vida)
#pragma once
#include "vida.h"
struct Ar;
namespace folha {
void objetos(); void talvez(V3 p, float chance); // sorteia uma folha ali (com garantia: nunca mais de cinco lugares sem nenhuma)
bool da(V3 p); int quantas(); int total(); void todas(); // da a proxima folha | quantas ja achou | menu livre
void quadro(float dt); void desenha(); bool tela(); float pagina(float x, float y, float w, float h); bool novidade(); void zera(); void io(Ar& a); void solta(V3 p); void comandos();
}
