// Fila unica de avisos: letreiro, aviso curto, cartao de achado, maestria, nome de lugar, entrada de masmorra e dica passam todos por aqui
#pragma once
#include "core.h"
// Regra: um aviso por vez, com uma folga entre um e outro. Quem vale mais fala antes (letreiro e mundo > achado > maestria > nome de lugar > dica);
// maestria, nome de lugar e dica se recolhem para o letreiro passar e voltam depois. No meio da briga, so o que e da briga aparece.
namespace avisos {
    enum Canal { LETREIRO, AVISO /* toast: o mundo fala */, CARTAO, MAESTRIA, LUGAR, GIGANTE, ENTRADA, DICA, FALA, TECLA, CANAIS, NOTICIA = CANAIS, LEMBRETE, FILAS };
    bool vez(int canal); // pergunte a cada quadro enquanto tiver o que mostrar: true = e a sua vez; false = espere com o relogio parado
    bool calmo(); // ninguem falando nem esperando para falar
    void faixa(const std::string& a, const std::string& b, Col c, bool ja = false); void faixaJa(const std::string& a, const std::string& b, Col c); void faixaLugar(const std::string& a, const std::string& b, Col c); void calaLugar(); void calaFaixa(); float faixaT(); // letreiro: o de banner() entra na fila; "ja" passa na frente (perigo, queda, largada); nome de lugar so vale o mais novo, e some ao trocar de camada
    void curto(const std::string& s); void noticia(const std::string& s); void dica(const std::string& s); // aviso curto: o de toast() | novidade que pode esperar (nivel, descoberta, feito) | explicacao, so quando nao ha mais nada
    void quadro(float dt); void parado(float dt); void zera(); // mundo correndo | tela aberta | jornada trocada
#ifndef SEM_TESTE
    void visto(int canal, const std::string& s, float x, float y, float w, float h); void pedido(int canal, const std::string& s); void som(const char* n); void olha(float dt); // so para medir
#else
    inline void visto(int, const std::string&, float, float, float, float) {} inline void pedido(int, const std::string&) {} inline void som(const char*) {} inline void olha(float) {}
#endif
}
