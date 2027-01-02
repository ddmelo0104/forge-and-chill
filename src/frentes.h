// Frentes da 2.0: cada parte nova do jogo mora no proprio arquivo e se liga ao resto por estes ganchos. Quem chama tudo, na ordem, e frentes.cpp.
#pragma once
#include "game.h"
#include "ar.h"
#include <map>
struct Gen; struct Hit;
struct Frente { // todo gancho pode ficar vazio
    const char* nome = "";
    void (*objetos)() = nullptr;                 // ObjDef novos: novoObj(...)
    void (*itens)() = nullptr;                   // ItemDef novos: novoItem(...)
    void (*receitas)() = nullptr;                // novaReceita(...)
    void (*criaturas)() = nullptr;               // MonDef novos: novoMon(...)
    void (*zera)() = nullptr;                    // jornada nova, carregada ou fechada: volta tudo ao comeco
    void (*io)(Ar& a) = nullptr;                 // grava e le o que e seu (bloco proprio: pode crescer no fim; em jornada antiga nao le nada e fica o que zera() deixou)
    void (*pronto)() = nullptr;                  // mundo carregado (jornada nova ou continuada), antes do primeiro quadro: e a hora de semear conteudo novo em jornada antiga
    void (*entrou)(Layer& l) = nullptr;          // o heroi chegou a uma camada
    void (*dia)() = nullptr;                     // dormiu: dia novo
    void (*quadro)(float dt) = nullptr;          // jogo correndo
    void (*desenha)() = nullptr;                 // modelos e luzes no mundo
    void (*painel)() = nullptr;                  // desenho 2D por cima do mundo, por baixo das telas
    bool (*tela)(int sc) = nullptr;              // desenha a Screen; true = era sua
    string (*rotulo)(Layer& l, int x, int z, const ObjDef& d, TileEnt* e) = nullptr; // objetos com inter = IN_<FRENTE>
    bool (*usa)(Layer& l, int x, int z, const ObjDef& d, TileEnt* e) = nullptr;
    void (*atributos)(Stats& s) = nullptr;       // fim de recalcStats
    void (*acertou)(Mob& m, const Hit& h, float dano, bool crit) = nullptr; // o heroi feriu alguem
    void (*apanhou)(float& dano, Mob* quem, int elem) = nullptr;            // antes de tirar a vida do heroi
    void (*rolou)(bool perfeita) = nullptr;      // comecou um rolamento (false) ou esquivou no ultimo instante (true)
    void (*morreu)(Mob& m) = nullptr;            // criatura derrotada, antes do saque
    void (*quebrou)(Layer& l, int x, int z, const ObjDef& d) = nullptr;       // objeto quebrado pelo heroi
    void (*cavou)(Layer& l, int x, int z, int bloco, int metal) = nullptr;    // parede cavada pelo heroi (metal -1: pedra comum)
    void (*gera)(Gen& g, int passo) = nullptr;   // gerador: 0 depois das cidades e estradas, antes do mato | 1 depois do mato | 2 depois das cavernas. Roda fora da linha principal: nada de G, fx ou malha aqui
};
namespace frentes {
    void objetos(); void itens(); void receitas(); void criaturas(); void zera(); void io(Ar& a); void pronto(); void entrou(Layer& l); void dia(); void quadro(float dt); void desenha(); void painel(); bool tela(int sc); string rotulo(Layer& l, int x, int z, const ObjDef& d, TileEnt* e); bool usa(Layer& l, int x, int z, const ObjDef& d, TileEnt* e);
    void atributos(Stats& s); void acertou(Mob& m, const Hit& h, float dano, bool crit); void apanhou(float& dano, Mob* quem, int elem); void rolou(bool perfeita); void morreu(Mob& m); void quebrou(Layer& l, int x, int z, const ObjDef& d); void cavou(Layer& l, int x, int z, int bloco, int metal); void gera(Gen& g, int passo);
}
// listas que as telas comuns mostram: preencha no gancho objetos() da sua frente
struct AcaoLivre { const char* grupo; string nome, dica; std::function<void()> f; }; vector<AcaoLivre>& acoesLivres();     // menu livre (F1), aba Novidades
struct Ajuda { string titulo, texto; }; vector<Ajuda>& ajudas();                                                               // diario, pagina Ajuda
struct Pagina { const char* nome; int fig; std::function<float(float x, float y, float w, float h)> f; bool (*novo)() = nullptr; /* true: tem coisa esperando ali (ponto de exclamacao na aba) */ }; vector<Pagina>& paginas(); // diario: paginas novas. y ja vem com a rolagem; devolve a altura usada
#ifndef SEM_TESTE
std::map<string, std::function<void(const vector<string>&)>>& comandosDev(); // roteiro: a[0] e o nome, a[1..] os argumentos
#endif
// cadastro
ObjDef& novoObj(const string& chave, const string& nome, const vector<MB>& malhas, int hp = 3, int ferramenta = 4 /* TL_NONE */, const vector<Drop>& drops = {}); // malhas: uma por variacao
ItemDef& novoItem(const string& chave, const string& nome, int tipo, int icone, u32 c, u32 c2, int valor, const string& desc);
MonDef& novoMon(const char* chave, const char* nome, int ai, float hp, float dmg, float spd, float size, int lvl, u32 fl, const vector<u8>& regs, const vector<Drop>& drops);
MonDef& visualMon(MonDef& d, int rig, int var, u32 a, u32 b, u32 c, u32 e, float brilho); MonDef& visualGente(MonDef& d, std::function<void(Look&)> f, int arma = -1, u32 wc = 0xb8c0d0, u32 wh = 0xf0f4ff, u32 w2 = 0xb08040); MonDef& jeitoMon(MonDef& d, int elem, int proj, float alcance, float atkT, const char* lore, float w = 1);
void novaReceita(const string& sai, int n, const vector<std::pair<string, int>>& entra, int oficina, const char* aba, int tier = 0);
