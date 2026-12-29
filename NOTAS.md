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
- `world` camadas de células (chão, nível, bloco, dados, objeto) e malha por pedaço 16x16. `objs` registro de objetos (362).
- `art_*` modelos: natureza, construções, props, personagens (17 ossos), armas, criaturas (15 rigs).
- Convenções: x = leste, z = sul, y = altura; 1 célula = 1 unidade = 16 px; altura 12 px por unidade.

## Desenho do jogo
- Mundo: superfície 1536x1536 com 9 regiões 3x3 e 3 camadas de caverna do mesmo tamanho, interiores, masmorras e Abismo infinito.
- Regiões: NO Véu de Cristal, N Serra Gélida, NE Reino Oco, O Bosque Murmurante, C Vale das Brasas (início), L Ermos de Osso,
  SO Brejo dos Enforcados, S Costa Cinzenta, SE Terras de Cinza. Dificuldade: C1 O2 S3 SO3 L4 N5 SE6 NO7 NE8.
- Cidades: Vila Brasa, Raizfunda, Lodoçal, Porto Naufrágio, Caravançará, Pico Alvo, Cinzaforte, Observatório do Véu, Vigília, Karak Fundo (secreta).
- Objetivo: 8 Brasas Primordiais (chefes de região) reacendem a Grande Forja -> O Rei Oco -> Abismo sem fim.
- 31 metais, 8 gemas, 16 tipos de arma com habilidade própria, 54 traços, reforja, +n, fusão com sinergias (códice), 36 lendários.
- Chefes: Velho Carvalho, Mãe-Sapo, Capitão Maré-Morta, Leviatã de Ossos, Jarl Gélido, Ignaroth, Vesper, Rei Oco; opcional Rei Geleia;
  secretos: Coelho Sanguinário, Dama do Lago, O Sineiro, Primeiro Ferreiro, Vyrkhan, Devorador de Estrelas.
- Aconchego: dia/noite de 20 min, clima, bichos, pesca, horta, cozinha, alquimia, mascotes, casa com nota de aconchego, eventos.
- Controles: WASD, mouse mira, E interage, Espaço rola, botão direito = habilidade, Q/R gira câmera, Tab inventário, M mapa, J diário.

## Estado (29/12/2026, versao 1.2)
- Tudo compila e roda: título, criação de personagem, mundo, combate, chefes, lojas, forja, fusão, mapa, diário, salvar/carregar.
- `rosto.cpp`: retrato 2D (112x112) mostrado só na conversa, pintado por código a partir do mesmo `Look` do modelo 3D. Cada pixel guarda material e tom; a cor sai no fim de rampas curtas e escuras. Olhos e nariz sao moldes desenhados pixel a pixel (`OLHO_CA`, `OLHO_LA`, `NARIZ`: cada letra e um tom); a pele e quase lisa, com poucas sombras em `tomPele`. `jeitoDe` (npc.cpp) diz idade, expressão e cenário; `ui::cara` (uidraw.cpp) pinta os quatro quadros (três bocas e o piscar) fora da thread do jogo. Para ver todos os moradores: comando `rostos arquivo colunas` do roteiro.
- `audio.cpp`: efeitos sintetizados, 24 climas de música generativa e ambiente. `build/forge-and-chill --som pasta/` grava amostras em .wav.
- Testes automáticos: `build/forge-and-chill --roteiro arquivo.txt --w 1280 --h 720` (comandos em `dev.cpp`); `--dev` = bancada antiga da engine.
- O código, o jogo pronto (`dist/`) e os prints moram em https://github.com/ddmelo0104/forge-and-chill.

## Testado (29/12/2026)
- Historia 0 a 99, duelos com os 15 chefes, eventos, 9 cidades, 9 covis, Abismo, segredos.
- Construir, plantar, dormir, fornalha, bigorna, reforja, joalheria, fusao, criacao, cozinha, alquimia, pesca, loja, contratos,
  pedra de viagem, obras da vila, morte; salvar e carregar bate byte a byte (`confere`).
- Comeco do jogo com um robo novato em 4 sementes: Brunhilda, Mina-Escola, 12 minerios, fornalha, bigorna, primeira arma.
- Jogo aleatorio (`fuzz`) com verificacao de memoria (`./build.sh asan`): zero erros.
- O .exe final jogado pelo Wine com mouse e teclado: criar, andar, F11, F12, salvar e fechar, reabrir e continuar.
- Som pelo caminho de verdade (placa virtual PulseAudio, Linux e Wine): sem cortes nem estouros; passeio perto de -22 LUFS, luta perto de -15.
- Alcance (`alcance`, `presos`, 6 sementes): todo ponto, cidade, casa, bau e altar alcancavel; masmorras com solucao; 30 andares do Abismo; nenhum buraco sem saida pela conta dos degraus (com o heroi subindo de verdade, so uma cratera foi testada).
- Fontes (`receitas`, `nasce`): todo item tem de onde sair e toda criatura nasce em alguma tabela.
- Pasta de dados com acento no nome do usuario; disco cheio (avisa e nao fecha); jornada da 1.0 aberta na 1.1.
- NAO testado: Windows de verdade com placa de video real, controle de videogame fisico; som medido, nunca ouvido.

## Alvos de build
- `win` = entrega (macro SEM_TESTE, sem roteiros); `wint` = Windows com roteiros, para o Wine; `asan` = verificacao de memoria.
- `res/` tem icone, versao e manifesto; `tools/mkicon.py` refaz o icone (precisa das imagens do comando `icone` do roteiro).
- `tools/build_raylib.sh` desliga a captura de tela e o gravador de GIF da raylib (o jogo tem o F12 proprio).
- Pacote (`tools/pacote.sh`): `dist/ForgeAndChill-windows.zip` = pasta "Forge and Chill" com o .exe e o LEIA-ME.txt (UTF-8 com BOM, CRLF).

## Regras que nao podem quebrar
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
