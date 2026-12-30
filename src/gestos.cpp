// Gestos do heroi: guardar e sacar a peca, beber, comer, jogar, colher, abrir bau, erguer um achado; e a capa, que balanca por conta propria.
#include "game.h"
static float semUso = 0, durG = 1, capV = 0, capLV = 0; static int pecaAnt = -9; static Item itemG; static float yawG = 0; static bool temY = false;
void usaGesto(int tipo, float dur, const Item* it) { if (P.dead >= 0 || montado() || P.rollT >= 0) return; P.an.usa = 0; temY = false; P.an.usaT = tipo; durG = std::max(.1f, dur); itemG = it ? *it : Item(); if (itemG.ok()) itemG.n = 1; }
void gestoOlha(V3 p) { const float dx = p.x - P.p.x, dz = p.z - P.p.z; if (P.an.usa != 0 || dx * dx + dz * dz < .04f) return; yawG = std::atan2(dx, dz); temY = true; } // vira o heroi para o que ele acabou de mexer: ninguem abre bau de costas
const Item* gestoItem() { return P.an.usa >= 0 && itemG.ok() && (P.an.usaT != US_JOGA || P.an.usa < .40f) && (P.an.usaT != US_COME || P.an.usa < .84f) ? &itemG : nullptr; } // o que esta na mao direita durante o gesto
void gestosHeroi(float dt, int t, bool perigo, bool nada, float giro) {
    AnimIn& a = P.an; const float h = std::min(dt, .033f); if (a.usa >= 0) { a.usa += dt / durG; if (a.usa >= 1 || P.rollT >= 0 || P.atkT >= 0 || P.dead >= 0 || P.dashT > 0 || montado()) a.usa = -1; else if (temY && a.spd < .5f) P.yaw = angDamp(P.yaw, yawG, 17, dt); }
    // guardar e sacar: sem perigo e sem uso a peca vai para as costas ou para a cintura; atacar, trocar de peca ou um inimigo por perto traz de volta
    const bool sabe = t >= 0 && guardaT(t), luta = P.atkT >= 0 || P.spinT > 0 || P.act == 1 || P.act == 2, uso = luta || P.fish > 0 || perigo; semUso = uso ? 0 : semUso + dt; if (t != pecaAnt) { if (sabe && pecaAnt != -9) a.bainha = 1; semUso = 0; pecaAnt = t; }
    const bool guarda = sabe && !luta && (nada || montado() || P.act == 9 || a.sit > .2f || G.cena || (!uso && semUso > 7)); const float b0 = a.bainha; if (!sabe) a.bainha = 0; else a.bainha = guarda ? std::min(1.f, b0 + dt * 2.1f) : std::max(0.f, b0 - dt * (luta ? 15.f : perigo ? 6.5f : 3.9f));
    if (sabe && G.play > 2 && (b0 < .5f) != (a.bainha < .5f)) snd::play("equip", P.p, luta ? .10f : .16f, b0 < .5f ? .80f : 1.25f);
    // capa: atrasa na arrancada, passa do ponto na parada e abre nas curvas
    const float af = clampf(a.acc * .30f, -.30f, .34f) - (a.air > 0 ? .10f : 0), al = clampf(giro * -.055f, -.42f, .42f); capV += ((af - a.capF) * 95 - capV * 8.5f) * h; a.capF = clampf(a.capF + capV * h, -.30f, .70f); capLV += ((al - a.capL) * 80 - capLV * 6.5f) * h; a.capL = clampf(a.capL + capLV * h, -.50f, .50f);
}
