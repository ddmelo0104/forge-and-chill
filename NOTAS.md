# Forge & Chill — notas do projeto

> **Contém segredos do jogo** (chefes, cidade e salas escondidas). Se você ainda vai jogar, pare por aqui.

Jogo de PC (executável, C++17) de mineração, forja e batalha: dark fantasy medieval e aconchegante, mundo em 3D
visto de cima com acabamento de pixel art. Todo o texto do jogo em português do Brasil. Uso pessoal.

## Como compilar
- Numa cópia nova, rode `tools/build_raylib.sh` uma vez antes de tudo.
- `./build.sh linux` gera `build/forge-and-chill`; `./build.sh win -O2` gera `build/ForgeAndChill.exe` (precisa de `x86_64-w64-mingw32-g++-posix`).
- `third_party/raylib` = raylib 5.5 (baixar do GitHub se faltar) e `tools/build_raylib.sh` cria `build/libraylib-{linux,win}.a`.
- `src/gen_fonts.h` é gerado por `tools/mkfonts.py` a partir de Jersey 10, Silkscreen, Jacquard 12 e Jacquard 24 (Google Fonts).
- Teste sem monitor: `xvfb-run -a -s "-screen 0 1920x1080x24" build/forge-and-chill ...` com `FORGE_DIR` apontando para a pasta de dados.

## Arquitetura (src/)
- `core` matemática, cor, aleatório, ruído, arquivos. `mesh` construtor de malhas (MB, encadeável). `tex` texturas por código.
- `gfx` + `shaders.h`: G-buffer em baixa resolução, luz adiada, sombras do sol e de luzes, água com reflexo, contornos, bloom, partículas.
- `world` camadas de células (chão, nível, bloco, dados, objeto) e malha por pedaço 16x16. `objs` registro de objetos (540).
- `art_*` modelos: natureza, construções, props, personagens (17 ossos), armas, criaturas (15 rigs).
- Convenções: x = leste, z = sul, y = altura; 1 célula = 1 unidade = 16 px; altura 12 px por unidade.

## Arquivos da 1.2
- `poder` brilho, pele e efeito de cada metal; `art_cidade` casas e enfeites das cidades; `rosto`/`rosto_amor.inl` retratos 2D das conversas; `pares*`/`amor.inl` romance.
- `passos` passada de cada bicho; `montaria` as 14 montarias; `arena`; `feitos` metas, renome e trofeus; `estrada` encontros de estrada; `tesouro` mapas do tesouro; `vagalume` a Noite dos Vaga-lumes; `corrida` a volta das cidades (pista sai da semente do mundo + cidade; `G.corrida` = decimos*4 + medalha); `boss` golpes dos chefes.

## Desenho do jogo
- Mundo: superficie 2304x2304 com 10 regioes e 3 camadas de caverna do mesmo tamanho, interiores, masmorras e Abismo infinito. Jornadas da 1.0/1.1 guardam o mapa delas (1536).
- Cidades: Vila Brasa, Raizfunda, Lodoçal, Porto Naufrágio, Caravançará, Pico Alvo, Cinzaforte, Observatório do Véu, Vigília, Lumieira (capital, no centro), Ninhal (Mata dos Gigantes) e Karak Fundo (secreta, camada 2).
- Objetivo: 8 Brasas Primordiais (chefes de regiao) reacendem a Grande Forja -> O Rei Oco -> Abismo sem fim.
- 64 metais, 8 gemas, 16 tipos de arma com habilidade propria, reforja, +n, fusao com 32 sinergias (codice), 53 lendarios, 130 criaturas.
- Chefes: Velho Carvalho, Mãe-Sapo, Capitão Maré-Morta, Leviatã de Ossos, Jarl Gélido, Ignaroth, Vesper, Rei Oco; opcional Rei Geleia;
  secretos: Coelho Sanguinário, Dama do Lago, O Sineiro, Primeiro Ferreiro, Vyrkhan, Devorador de Estrelas e Melífera, a Rainha do Âmbar (Favo Real na clareira da Mata).
- Romance: 2 mulheres e 2 homens adultos por cidade (`people` com id `7000 + cidade*8 + k`): conversa, presente, passeio, namoro, casamento.
- Estrada: cerco, viagem, roda quebrada, duelo (4 duelistas com tecnica propria), ferreira, menestrel, dados e pedagio. Uma cena por vez, a primeira depois de 4 min de jogo; pedagio e duelo so com `story >= 4`. Os dados devolvem cerca de 5% a quem joga bem.
- Arena da guilda (Lumieira): 4 ligas, rodada a cada chamada, chefe a cada 10; nada de la vai para o disco alem do recorde.
- Eventos da noite: Lua de Sangue, Chuva de Estrelas, neblina, festival (dia multiplo de 7), vaga-lumes (certo no dia 2); invasao goblin de dia.
- Controles: WASD, mouse mira, E interage, Espaço rola, botão direito = habilidade, G monta, Q/R gira câmera, Tab inventário, M mapa, J diário.

## Estado (29/12/2026, versao 1.2)
- Tudo compila e roda: título, criação de personagem, mundo, combate, chefes, lojas, forja, fusão, mapa, diário, salvar/carregar.
- `rosto.cpp`: retrato 2D (112x112) mostrado só na conversa, pintado por código a partir do mesmo `Look` do modelo 3D. Cada pixel guarda material e tom; a cor sai no fim de rampas curtas e escuras. Olhos e nariz sao moldes desenhados pixel a pixel (`OLHO_CA`, `OLHO_LA`, `NARIZ`: cada letra e um tom); a pele e quase lisa, com poucas sombras em `tomPele`. `jeitoDe` (npc.cpp) diz idade, expressão e cenário; `ui::cara` (uidraw.cpp) pinta os quatro quadros (três bocas e o piscar) fora da thread do jogo. Para ver todos os moradores: comando `rostos arquivo colunas` do roteiro.
- `audio.cpp`: efeitos sintetizados, 24 climas de música generativa e ambiente. `build/forge-and-chill --som pasta/` grava amostras em .wav.
- Testes automáticos: `build/forge-and-chill --roteiro arquivo.txt --w 1280 --h 720` (comandos em `dev.cpp`); `--dev` = bancada antiga da engine.
- O código, o jogo pronto (`dist/`) e os prints moram em https://github.com/ddmelo0104/forge-and-chill.

## Testado (30/12/2026)
- Historia, duelos com os 16 chefes, duelistas, arena, eventos, 12 cidades, covis, Abismo, segredos, romance, montarias, feitos, encomendas, tesouro e vaga-lumes por roteiro (`dev.cpp`).
- Comeco do jogo com um robo novato em 4 sementes; alcance de pontos, cidades, casas, baus e altares.
- Jogo aleatorio (`fuzz`) com verificacao de memoria (`./build.sh asan`), inclusive dentro da arena e nas cenas de estrada: zero erros; salvar e carregar bate byte a byte (`confere`).
- Jornadas de teste da 1.1 a 1.4 abertas com codigo mais novo; as da 1.3 e da 1.4 com o da 1.5.
- NAO testado: Windows de verdade com placa de video real, controle de videogame fisico; som medido, nunca ouvido.

## Alvos de build
- `win` = entrega (macro SEM_TESTE, sem roteiros); `wint` = Windows com roteiros, para o Wine; `asan` = verificacao de memoria.
- `res/` tem icone, versao e manifesto; `tools/mkicon.py` refaz o icone (precisa das imagens do comando `icone` do roteiro).
- `tools/build_raylib.sh` desliga a captura de tela e o gravador de GIF da raylib (o jogo tem o F12 proprio).
- Pacote (`tools/pacote.sh`): `dist/ForgeAndChill-windows.zip` = pasta "Forge and Chill" com o .exe e o LEIA-ME.txt (UTF-8 com BOM, CRLF).

## Regras que nao podem quebrar
- Salvamento por secoes: campo novo entra sempre no FIM da secao. Sao guardados por indice e so crescem no fim: `uniques`, `feitos()`, montarias, sinergias, blocos e chaos. Objeto, item e criatura sao casados pela chave.
- `chefesTab()` nunca muda de tamanho nem de ordem: a posicao e o bit em `G.bosses`. A Rainha usa o bit 20, por fora.
- `G.conta`: 0 esquivas, 1 encomendas, 2 arena, 3 batismos, 4 passos, 5 caravanas, 6 duelos, 7 tesouros, 8 enxames, 9 menu livre ja aberto, 10 ruinas ja postas, 11 despojos ja vistos, 12 e 13 melhor prato comido e feito, 14 masmorras vencidas, 15 masmorras que brotaram.
- Recorte do heroi: `q.pad` (altura do objeto) vira a profundidade do objeto inteiro em relacao ao heroi no sombreador. Usar valor absoluto quebra, porque o mundo tem 2304 de lado.
- Gente da estrada usa cidade -3 e ids 9002 a 9007; as celulas das cenas levam `CEL_ESTRADA`.
- `ui::open`, `ui::openDialog` e `ui::close` chamam `flushPending`: item na mao, na bigorna ou na fusao volta para a mochila.
- Achados no chao vao no salvamento; lendarios e Brasas nunca somem do chao; ao trocar de lugar o que nao coube segue o jogador.
- `breakCell` limita o nivel do chao cavado a +-1 do jogador, para todo tunel poder ser subido.
- Todo framebuffer que usa texturas do alvo (inclusive `fboAlb` e `fboBC`, so de cor) nasce em `gfx::setWindow` e morre em `freeTargets`. Guardar por id de textura faz a agua sumir quando o GL reaproveita o id.
- `moveBody` encosta de vez na parede e so desvia de quina a menos de .3; o jogador sobe 2 degraus depois de insistir .28 s (`pushT`/`upT`). Sem isso, crateras viram armadilha.
- O recorte que mostra o heroi so abre no terreno quando ele esta mesmo escondido (`setCut(..., terr)`), com piso por baixo (`slab`).
- Parede de masmorra nao se cava, menos a marcada com `CF_CRACK` (passagem para a sala secreta); bombas abrem qualquer uma.
- Ate a 1.1 o jogo se chamava Brasa & Breu. `importOld` (core.cpp) copia jornadas, opcoes e fotos da pasta antiga uma vez so e deixa o arquivo-marca `veio-do-brasa-e-breu.txt`. Nome e versao ficam em `JOGO` e `VERSAO` (core.h), `res/` e `build.sh`.
- Se `saveGame` falhar, `saveNow` avisa e nao deixa sair. Formato de salvamento: VER=1 e o que os jogadores tem; mudou, sobe VER e continua lendo o antigo.
- `build.sh` para com "FALHOU" quando algum arquivo nao compila. `tools/pacote.sh` monta o zip de entrega.
- Menu livre: poderes e viagens em `livre.cpp`, telas em `ui_livre.cpp`, ganchos por `livre::on` no resto do codigo. Os poderes nunca vao para o disco. A copia da jornada e `jornadaN_guardada.brs` (save.cpp); apagar a jornada ou comecar outra no lugar apaga a copia.
- `P.pet` vai de 0 a 4; ate a 1.2 guardava o numero da criatura, e `setupAfterLoad` converte.

## Masmorras, ruinas e cozinha livre (1.4)
- `Masm` (gen.h) e a ficha de uma masmorra; a lista fica em `G.W.masm` e vai no fim da secao do mundo. Ids: fixas de 50000, as que brotam de 60000 (`ehMasm`). Tipos, plantas, condicoes, salas e `TEnt` sao gravados por numero e so crescem no fim.
- `gen_masm.inl` monta a camada (7 plantas, 8 tipos, 16 salas). `limpa()` garante o caminho: acha a rota com menos moveis no meio e tira esses moveis. `masmorras.cpp` cuida do que acontece dentro e das entradas que se montam.
- Forca escondida: `forcaAgora()` transforma arma, armadura e pericia num nivel de criatura; efeito passageiro nao conta. `G.forca` sobe na hora e desce devagar. Nunca aparece para o jogador, so no menu livre.
- `gen_ruina.inl` espalha ruinas e masmorras fixas numa grade tremida, longe do que ja existe. Jornadas de antes da 1.4 recebem tudo ao abrir, so onde o jogador ainda nao passou (`masmConfere`).
- Guardioes usam `Mob::livro` para escolher os golpes (`guarda1` a `guarda8`, em boss.cpp); "@" chama gente da propria masmorra.
- Roteiros uteis: `masm reg tipo planta grau nivel condicoes semente`, `surge`, `masmorras n` (gera e confere), `enigma`, `passeia n`, `ruinas`, `mapapng arquivo passo`, `abre n`, `forca`.

## Personagens e criacao (1.5)
- `corpo.cpp` monta o corpo do `Look`: pecas chanfradas (`casca`, `mecha`, `fio`), cabelo em mechas por cima de uma base (`touca`), chapeus em `chapeu`. Eixos: +z frente, +y cima, +x ESQUERDA do personagem; o heroi e destro.
- `pose.cpp` da a pose de cada quadro: descanso, guarda e costas por tipo de arma, passo e corrida, golpes por familia, rolamento. `gestos.cpp` cuida de comer, beber, arremessar, plantar, colocar, abrir e do item que aparece na mao. `gestoOlha` vira o heroi para o que ele acabou de usar.
- Roupa comprida: por baixo da barra, a coxa e o joelho tem a cor do tecido, para o passo largo nao mostrar a calca atraves do pano (`corpo.cpp`, laco das pernas).
- `gfx::covered` abre a parede que tampa o heroi. `MeshInfo::quadrado` marca as malhas de quatro cantos cheios (casas), que tambem abrem pela lateral.
- `criacao.cpp` e o palco e o painel. O mesmo codigo serve a jornada nova (`novo`) e o espelho do menu de pausa (`edita`). A malha do heroi usa `gfx::dynMesh` e so e refeita quando `chaveDe(Look)` muda. `Env::passo` corrige a espessura do contorno na escala do palco.
- Campos novos do `Look` (forma, olho, sobr, marca, corM, alt) sao gravados por `ioRosto`, no fim das secoes de resumo e do jogador; jornadas antigas abrem com os valores de antes.
- Cabelos dos moradores ficam entre 0 e 9: `rosto.cpp` so desenha esses no retrato da conversa.
- Roteiros uteis: `criar`, `espelho`, `look campo valor`, `abac n`, `atua n`, `prova tipo`, `gira angulo`, `fere n`, `semente`. Galerias da bancada: `perto0` a `perto2`, `seguraN`, `golpeN`, `andaN`, `gestoN`, `rola0`.

## Versao 2.0: seis frentes
- `frentes.h/.cpp`: cada frente e um modulo (`f_saque`, `f_armas`, `f_masm`, `f_minas`, `f_mapa`, `f_vida`) que entrega uma `Frente` com ganchos: `objetos`, `itens`, `receitas`, `criaturas`, `zera`, `io`, `pronto`, `entrou`, `dia`, `quadro`, `desenha`, `painel`, `tela`, `rotulo/usa`, `atributos`, `acertou`, `apanhou`, `rolou`, `morreu`, `quebrou`, `cavou`, `gera`. O nucleo chama todas na mesma ordem; a ordem e tambem a dos blocos da jornada (secoes 12 e 13), cada um com o proprio tamanho. Frente nova entra no fim.
- Registros que qualquer frente usa: `acoesLivres()` (aba Novidades do F1), `ajudas()`, `paginas()` (paginas do diario), `comandosDev()` (so nos testes), `novoObj/novoItem/novoMon/novaReceita` (sempre no fim das tabelas; a jornada casa por chave).
- Faixas reservadas: peca (`TileEnt`) 40-49 saque, 50-59 armas, 60-79 masmorras, 80-99 minas, 100-109 mapa, 110-139 vida. `Item.ex[4]`: 0 conjunto+1, 1 origem+1, 2 armas, 3 livre.
- Mapa: `mundo.cpp` faz o relevo das 12 terras (serras na divisa, quatro pontes, gargantas, tuneis) e as 36 sub-regioes (`mapa::sub`); marcos em `marcos.cpp`; tela em `mapa_tela.cpp`. Jornada antiga fica com o mapa dela (`mapa::novo()` falso). O gerador chama `frentes::gera` em tres passos: 0 relevo, 1 depois do mato, 2 depois das cavernas.
- Saque: `saque::poe` poe um bau, `saque::rola` sorteia, `saque::mostra` abre a tela, `saque::escolha` da um de tres. Reliquias em `reliquias.cpp` (numeros no texto e no efeito saem da mesma conta), conjuntos em `conjuntos.cpp`, lendarias de bau em `lendas.cpp`.
- Armas: sequencias e equilibrio em `golpes.cpp` (tabela `EQ`: dano e quanto o resto do grupo leva), maestria em `maestria.cpp`.
- Masmorras: salas em `gen_salas.inl` e `salas2.cpp`, bencaos em `bencao.cpp` (valem ate sair; alvo de forca: +35% com quatro, +45% com as de preco), caras em `tex`/`gen_masm.inl`, guardioes em `guardioes.cpp`, andares e formas em `gen_alto.inl` e `formas.cpp`, covis em `covis.cpp`.
- Minas: lugares em `minas_bio.cpp`, minas antigas em `minas_velha.cpp`, cavar em `minas_cavar.cpp` e `minas_golpe.cpp`, criaturas em `minas_fera.cpp` e `minas_bicho.cpp`, gente em `minas_gente.cpp`, livro em `minas_livro.cpp`. Jornada antiga ganha tudo ao abrir.
- Vida: lugares em `lugares.cpp`, bichos em `fauna.cpp`, cenas em `cenas.cpp`, viajantes, folhas, colheita e ambiente nos arquivos de mesmo nome. Regra de ouro, medida por `ouro`: lugar novo em 30 s e algo a fazer em 60 s de caminhada, em todas as terras.
- Avisos: tudo que aparece na tela passa pela fila de `avisos.cpp` (perigo, historia e lugar, achado, dica; um de cada vez). Aviso novo usa `avisos::noticia` (novidade), `avisos::dica`, `toast` (resposta ao que o jogador fez), `avisos::faixaLugar` ou `avisos::faixaJa` (perigo). Contador de prova: `avisos` nos testes.
- Comeco calmo: ate a segunda arma nao ha folha, cena, viajante, bicho dourado, evento de mina nem masmorra que brota. A raridade da que brota sobe com as masmorras vencidas, so em jornada nova.
- Lendaria de bau: depois de uma, a chance cai a um quinto e volta inteira em 25 min; 85% das vezes vem uma que o heroi nunca teve. Chefe e guardiao ficam fora da conta.
- Nenhuma criatura passa de 40 casas por segundo (`mobs.cpp`): um passo de centenas de casas congela o jogo.
- Provas uteis: `confere` (grava, le e compara), `masmorras n` (sorteia n e confere o caminho), `fuzz n semente` (mexe ao acaso), `duelo`, `ouro`, `mundo`. Com fuzz a jornada pode acabar no titulo: `gravou 0` ai nao e erro.

## Regioes novas e dificuldade (1.7)
- `R_CEU` (14, nivel 12) e `R_RUBRO` (15, nivel 25) so nascem em jornadas novas. Cidades `TW_CEU` e `TW_RUBRO`; as antigas ficam com 12 cidades e o mapa delas: nunca supor o tamanho, usar `W.towns.size()` e `l.w`.
- Ilhas: `G_VOID` com nivel `NUVEM` e o mar de nuvens (liquido 5 no shader). `regioes.cpp` cuida dos sopros de vento, do resgate de quem cai na nuvem, da Fonte Rubra e do pisoteio. So a Raposa-do-Vento (montaria 14) anda na nuvem.
- Chefes: Vharok (`grifo`, oferenda `apito_ceu`) e Valdoren (`conde_rosas`, `convite_rubro`). Ataques B_FURA, B_JARDIM, B_PETALAS e B_DRENO. `limpo` em `lairs()` impede copa por cima da luta.
- Metais 64 a 79 em `data.cpp`; poderes deles em `poder2.cpp`.
- `dificuldade.cpp` junta tudo: `aperto(nivel)` e a curva, `aprendiz()` protege o comeco (sem chefe vencido e ate o dia 7), `corpo2` da corpo as criaturas do nivel 4 ao 10, `esperaCura`, `folgaGolpe`, `vezDeAtacar`, `respiroChefe`.
- Fardo: `G.fardo`, um so. Camada que some (Abismo, arena, masmorra que surge) manda o fardo para a saida dela.
- Guardiao de masmorra: `vesteGuardiao`. Acima do nivel 24 o golpe cresce devagar, senao passa dos chefes de regiao.
- Medir luta: `equipa TIER arma qualidade` e `duelo chave nivel quadros n elite grau+1`. Criatura da noite some de dia: medir com `hora 21`.

| Luta (Normal, espada do nivel, qualidade 1) | tempo | vidas perdidas sem desviar |
|---|---|---|
| Rei Geleia 3, Mae Sapo 9, Leviata 13 | 55 s, 77 s, 96 s | 3, 7, 7 |
| Vharok 15, Jarl 16, Vesper 22 | 96 s, 103 s, 91 s | 9, 9, 9 |
| Rei Oco 25, Valdoren 28, Devorador 34 | 103 s, 108 s, 118 s | 10, 15, 15 |
| Guardiao grau 1, 3, 5 | 35 s, 69 s, 105 s | 1, 8, 16 (no campo; la os lacaios dele batem mais que na masmorra, onde `masmForca` acerta) |

## Comeco e jornadas (1.6)
- `comeco.cpp`: `G.inicio[0]` = 0 jornada antiga, 1 falar com a ferreira, 2 forjar a primeira arma, 3 mostrar, 4 seguir `G.story`. Alvo, texto, seta, trilha e dicas saem todos dali; `comecoFoco` decide se a tecla E fica com a bigorna ou a fornalha.
- Mina-Escola: `fazEscola` limpa a sala em volta da primeira descida de `LID_CAVE1`, so em jornada nova. `naEscola` tira os bichos e baixa o perigo.
- `G.inicio`: 1 dicas aprendidas, 2 final visto, 3 ondas da invasao, 4 lingotes dados, 5 oferenda do chefe em luta.
- Jornada: a secao `FIM.` leva a soma do arquivo; 7777 marca as antigas (ate a 1.5.1), que abrem pelo descompressor `Cauto`, com limites conferidos.
- Nunca entregar recompensa dentro de `later`: a fila some ao salvar, sair ou trocar de camada. Entregue na hora e atrase so o efeito.
- `consertaMundo` repoe guia e quadro que faltem numa cidade e tira arvore da frente de porta.

## Colisoes (1.5.1)
- O que barra sai do desenho: `corpos.cpp` tira a mancha da malha entre 0,20 e 1,10 de altura (folha nao conta) e guarda a distancia ate a borda. `ObjDef::r` so decide se barra (r > 0, `solid` ou `firme`) e serve ao gerador: nao mexer, as masmorras mudariam.
- `phys.cpp`: `moveBody` empurra para fora pela normal. Quem ja esta dentro so pode sair (nunca afundar mais). `desencosta` roda todo quadro; `tiraDeDentro` desliza quem ficou no miolo.
- Morador, bicho grande, chefe e encontro de estrada seguram o heroi (`juntaVivos`). Insistir 0,7 s contra um morador abre passagem por 1,6 s. Investida atravessa criatura.
- `abreCantos`: ao entrar numa masmorra confere os caminhos com a regra antiga e deixa mais finas (`Layer::finos`) so as pecas que fechariam um.
- Roteiros: `empurra parte de` (todo objeto, 24 lados, 5 modos), `folga` e `folgas a b` (o que deixou de ser alcancado), `ronda quadros semente modo` (heroi de verdade; modo 1 montado, 2 fica no lugar), `corta chave`.

## Ideias para depois
- Magia com base nos minerios: cada metal ja tem elemento e traco, entao o feitico pode nascer deles.
