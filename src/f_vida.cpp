// Vida da 2.0: fauna, lugares pequenos e acontecimentos no caminho
#include "vida.h"
#include "lugares.h"
#include "fauna.h"
#include "cenas.h"
#include "viajantes.h"
#include "folhas.h"
#include "colheita.h"
#include "ambiente.h"
#include "ar.h"
Layer& genSup(Gen& g); WorldInfo& genMundo(Gen& g); // gen.cpp
namespace fauna { bool naTela(); }
namespace vida {
static vector<int> N, U; int& conta(int i) { if ((int)N.size() <= i) N.resize(i + 1, 0); return N[i]; } int& usos(int i) { if ((int)U.size() <= i) U.resize(i + 1, 0); return U[i]; }
void usou(int t, V3 p) { usos(t)++; folha::talvez(p, .2f); }
bool algoVivo() { return fauna::naTela() || cena::ativa(); } int cenasVistas() { return cena::vistas(); } void zeraConta() { cena::zeraVistas(); } string resumo() { return cena::diz(); }
static void io(Ar& a) { auto v = [&](vector<int>& q) { a.vec(q, [&](int& x) { a& x; }); }; v(N); v(U); viaj::io(a); folha::io(a); }
static void zera() { N.clear(); U.clear(); lug::zera(); fauna::zera(); cena::zera(); viaj::zera(); folha::zera(); amb::zera(); }
static void quadro(float dt) { provaQuadro(dt); if (!G.cur) return; lug::quadro(dt); fauna::quadro(dt); cena::quadro(dt); viaj::quadro(dt); folha::quadro(dt); colhe::quadro(dt); amb::quadro(dt); }
static void desenha() { lug::desenha(); fauna::desenha(); cena::desenha(); viaj::desenha(); folha::desenha(); amb::desenha(); }
static bool tela(int sc) { return sc == SC_VIDA && folha::tela(); }
static void botoes(); static void objetos() { lug::objetos(); folha::objetos(); colhe::objetos(); provaComandos(); viaj::comandos(); folha::comandos(); colhe::comandos(); amb::comandos(); }
static void criaturas() { fauna::criaturas(); botoes(); }
static void naFrente(const std::function<bool(V3)>& f, const char* nao) { ui::close(); if (!G.cur || G.cur->id != LID_SURF) { toast("Isso só existe na superfície"); return; } const V3 d = fwd(P.yaw); for (float r = 4; r < 9; r += .8f) for (int k = 0; k < 7; k++) { const float a = (k & 1 ? 1 : -1) * ((k + 1) / 2) * .42f; const V3 q = P.p + V3(d.x * std::cos(a) - d.z * std::sin(a), 0, d.x * std::sin(a) + d.z * std::cos(a)) * r; if (G.cur->in(ifloor(q.x), ifloor(q.z)) && f(V3(q.x, floorAt(*G.cur, q.x, q.z), q.z))) return; } toast(nao); }
static void botoes() {
    auto& v = acoesLivres(); auto bt = [&](const char* g, const string& n, const string& d, std::function<void()> f) { v.push_back({ g, n, d, f }); };
    for (int t = 1; t < cena::tipos(); t++) bt("Mundo vivo: cenas", cena::nome(t), "Acontece ali na frente, a uns trinta passos.", [t] { ui::close(); const string r = cena::forca(t); if (!cena::ativa()) { toast("Sem espaço por perto. Ande um pouco e tente de novo"); return; } const V3 c = cena::onde() - P.p; static const char* R8[8] = { "a leste","a sudeste","ao sul","a sudoeste","a oeste","a noroeste","ao norte","a nordeste" }; toast(string(cena::nome(t)) + ": " + R8[((int)std::lround(std::atan2(c.z, c.x) / (PIF / 4)) + 8) % 8] + fmt(", %.0f passos", len(c))); });
    static const char* BI[] = { "pato","garca","garca_rubra","ourico","esquilo","tartaruga","capivara","pinguim","foca","suricato","dromedario","macaco","tucano","arara","tatu_brasa","rena","auroque","lebre_neve","lebre_areia","gato_pedra","cavalo_fantasma","corvo_anel","mariposa_tumulo","rei_rato","urso_soneca","duelo","coelho_ouro","esquilo_ouro","ourico_ouro","raposa_ouro","suricato_ouro","tatu_ouro","cervo_ouro","gato_ouro","macaco_ouro" };
    for (auto k : BI) { const int m = monId(k); if (m < 0 || m >= (int)mons.size() || mons[m].name.empty()) continue; const string key = k; bt("Mundo vivo: bichos", mons[m].name, string(k).find("_ouro") != string::npos ? "Raro. Siga sem espantar." : "Aparece ali na frente. Comida na mão ajuda.", [key] { naFrente([&](V3 q) { const int x = ifloor(q.x), z = ifloor(q.z); return freeSpot(*G.cur, x, z) && fauna::prova(key, q); }, "Sem espaço na sua frente"); }); }
    static const char* CE[][2] = { { "bando","Revoada" },{ "peixe","Peixe Saltando" },{ "golfinho","Golfinhos" },{ "arraia","Arraias do Vento" },{ "arraia_luz","Arraias de Luz" },{ "baleia","Baleia-Nuvem" } }; for (auto& c : CE) { const string key = c[0]; bt("Mundo vivo: bichos", c[1], "Passa ali na frente.", [key] { naFrente([&](V3 q) { return fauna::prova(key, q); }, "Aqui não cabe"); }); }
    for (int v = 0; v < viaj::tipos(); v++) bt("Mundo vivo: viajantes", viaj::nome(v), viaj::oficio(v), [v] { ui::close(); const string r = viaj::prova(v); if (r != viaj::nome(v)) toast("Aqui não cabe: " + r); });
    for (int t = 0; t < lug::tipos(); t++) bt("Mundo vivo: lugares", lug::nome(t), "Monta o lugar na sua frente.", [t] { naFrente([&](V3 q) { const int x = ifloor(q.x), z = ifloor(q.z); return lug::monta(*G.cur, t, x, z, grng.next(), G.cur->reg(x, z)); }, "Falta chão livre na sua frente"); });
    ajudas().push_back({ "Beira de caminho", "O mapa guarda lugares pequenos entre uma cidade e outra. Cada um pede um gesto só, e quase todos devolvem algo. Uns recompensam quem volta outro dia." });
    ajudas().push_back({ "Bichos mansos", "Segure a comida de que o bicho gosta e fique parado: ele vem. Depois de comer ele anda com você um tempo e acha coisas no chão. Ninguém precisa matar bicho manso para nada." });
    bt("Mundo vivo: folhas", "Folha ao vento", "Uma folha passa voando. Corra atrás.", [] { naFrente([&](V3 q) { folha::solta(q + V3(0, 1.2f, 0)); return true; }, "Aqui não cabe"); }); bt("Mundo vivo: folhas", "Achar uma folha", "A próxima folha de diário.", [] { ui::close(); if (!folha::da(P.p)) toast("Você já tem todas"); }); bt("Mundo vivo: folhas", "Todas as folhas", "As quarenta e quatro, para ler no diário.", [] { ui::close(); folha::todas(); toast("Todas as folhas estão no diário, na página Folhas"); });
    bt("Mundo vivo: ambiente", "Sombra passando", "O bicho que voa nesta região.", [] { ui::close(); amb::sombra(); }); bt("Mundo vivo: ambiente", "Sombra de dragão", "Só a sombra. Só.", [] { ui::close(); amb::sombra(4); }); bt("Mundo vivo: ambiente", "Sombra de baleia", "Ela se perdeu.", [] { ui::close(); amb::sombra(3); }); bt("Mundo vivo: ambiente", "Rajada de vento", "Nos Ermos vem com bola de capim.", [] { ui::close(); amb::rajada(); }); bt("Mundo vivo: ambiente", "Pegadas", "Um rastro que leva a algum lugar.", [] { naFrente([&](V3 q) { return amb::pegadas(q); }, "Aqui não dá para seguir nada"); });
    bt("Mundo vivo: colheita", "Plantas daqui", "As que só crescem nesta região.", [] { naFrente([&](V3 q) { const int r = curReg(); int n = 0; for (int i = 0; i < 6; i++) { const int k = colhe::daRegiao(r, i % 3); if (k < 0) continue; V3 v; if (nearFree(*G.cur, q, 0, 3.5f, grng, v)) { colhe::planta(k, v); n++; } } return n > 0; }, "Aqui não nasce nada"); }); bt("Mundo vivo: colheita", "Uma de cada", "As dezenove plantas, direto na mochila.", [] { ui::close(); for (int i = 0; i < colhe::tipos(); i++) colhe::daMochila(i); toast("Dezenove plantas na mochila. Cabe numa panela"); });
    ajudas().push_back({ "Colheita", "Cada região tem plantas que só crescem ali. Chegue perto e aperte E. Na panela, cada uma tem um efeito; na bancada de alquimia, viram poção. Elas brotam de novo em dois dias." });
    ajudas().push_back({ "Folhas de diário", "Gente que passou por aqui deixou folhas para trás: nos lugares da beira do caminho e, às vezes, voando. Cada série completa rende um enfeite para a casa. Leia tudo na página Folhas." });
    ajudas().push_back({ "Viajantes", "Quatorze pessoas andam de cidade em cidade pela estrada. De dia caminham, de noite acampam ao lado do fogo. Todas têm um serviço, um boato para o seu mapa e uma história que continua a cada novo encontro." });
    ajudas().push_back({ "Gente no caminho", "Longe das cidades, às vezes a cena já começou quando você chega. Dá para ajudar, atrapalhar ou só olhar. Alguns lembram de você dias depois." });
}
static void pronto() { viaj::pronto(); auto it = G.layers.find(LID_SURF); if (it != G.layers.end() && it->second) { Layer& l = *it->second; if (!conta(16)) { conta(16) = 1; if (!colhe::tem(l)) colhe::semeia(l, G.W, G.W.seed + 6161, true); } if (conta(12)) return; conta(12) = 1; for (auto& e : l.ents) if (e.second.kind == TE_LUGAR) return; lug::semeia(l, G.W, G.W.seed + 5151, true); } } // jornada antiga ganha os lugares onde ninguem passou
static void gera(Gen& g, int passo) { if (passo == 2) { lug::semeia(genSup(g), genMundo(g), genMundo(g).seed + 5151, false); colhe::semeia(genSup(g), genMundo(g), genMundo(g).seed + 6161, false); } }
}
Frente frenteVida() { Frente f; f.nome = "vida"; f.objetos = vida::objetos; f.quadro = vida::quadro; f.criaturas = vida::criaturas; f.pronto = vida::pronto; f.desenha = vida::desenha; f.io = vida::io; f.zera = vida::zera; f.rotulo = lug::rotulo; f.usa = lug::usa; f.gera = vida::gera; f.tela = vida::tela; f.itens = colhe::itens; f.receitas = colhe::receitas; f.quebrou = colhe::quebrou; return f; }
