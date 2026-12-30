// Entrada unificada: teclado, mouse, controle e piloto automatico de testes
#pragma once
#include "core.h"
struct Input { V2 mv, mouse, aimDir; bool pad = false, lmb = false, lmbP = false, rmb = false, rmbP = false, roll = false, use = false, abil2 = false, heal = false, rotL = false, rotR = false, turn = false; int hot = -1, wheel = 0, zoom = 0; bool inv = false, craft = false, map = false, journal = false, esc = false; bool run = false, monta = false, trocaM = false, livre = false; int atalho = 0; };
extern Input In; void readInput();
