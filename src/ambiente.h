// O que passa por cima e por perto: sombra de bicho voando, rajada de vento, fumaca alta de acampamento, pegadas que levam a algum lugar e vozes de longe, tudo por regiao (frente vida)
#pragma once
#include "vida.h"
namespace amb { void quadro(float dt); void desenha(); void zera(); void comandos(); void sombra(int tipo = -1); void rajada(); bool pegadas(V3 p); }
