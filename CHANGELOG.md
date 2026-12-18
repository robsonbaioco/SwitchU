# SwitchU 2.17.0

HOME and boot no longer freeze while the network service takes its time, and Send logs now carries what is needed to look into play time and sys-clk.

## English

The network status check could hold for up to 27 seconds. It ran on the daemon's main loop, where the HOME button and sleep waited behind it, and at boot on the menu's drawing loop: one log shows the menu frozen for 24 and 27 seconds.

- **No more long freezes waiting on the network.** The daemon and the menu now ask on a thread of their own. Any answer slower than one second is logged (`[net]`, `[net-probe]`).
- **No false "still awake" after a real sleep.** The sleep trace restarts its deadline on the first pass after waking.
- **Play time while asleep is now measured.** A console left asleep for a week with a game open gained about 166 hours of play time. When a game loses focus, the log says how long it stayed in front awake and asleep, and whether the system's play time grew with the sleep (`[playtime-trace]`). This release only measures; the fix waits on that result. Hours already counted stay in the system's records.
- **Send logs includes sys-clk.** If sys-clk is installed, the zip carries its `config.ini`, the end of its log, its version and the console model, to look into the slow menu in handheld mode and, later, per-game clocks. The confirmation says so before sending.

None of this has run on a console yet. To help: with a game on screen, sleep for more than 5 minutes, wake, press HOME, wait a few seconds and send the logs from Settings > System.

---

## Português

O HOME e o início não travam mais enquanto o serviço de rede demora, e o Enviar logs agora leva o que falta para investigar o tempo de jogo e o sys-clk.

A consulta do estado da rede podia segurar a resposta por até 27 segundos. Ela rodava no laço principal do daemon, onde o botão HOME e a suspensão esperavam atrás dela, e, no início, no laço de desenho do menu: um log mostra o menu congelado por 24 e 27 segundos.

- **Sem travadas longas esperando a rede.** O daemon e o menu agora perguntam numa thread própria. Toda resposta que passa de um segundo fica no log (`[net]`, `[net-probe]`).
- **Sem "still awake" falso depois de uma suspensão de verdade.** O rastreio da suspensão reinicia o prazo na primeira passada depois de acordar.
- **O tempo de jogo durante a suspensão agora é medido.** Um console que ficou uma semana suspenso com um jogo aberto somou cerca de 166 horas de jogo. Quando um jogo perde o foco, o log diz quanto tempo ele ficou na frente acordado e dormindo, e se o tempo de jogo do sistema cresceu junto com o sono (`[playtime-trace]`). Esta versão só mede; a correção espera esse resultado. As horas já somadas continuam no registro do sistema.
- **O Enviar logs inclui o sys-clk.** Se o sys-clk estiver instalado, o zip leva o `config.ini`, o fim do log, a versão dele e o modelo do console, para investigar o menu lento no modo portátil e, mais tarde, o clock por jogo. A confirmação avisa antes de enviar.

Nada disso rodou num console ainda. Para ajudar: com um jogo na tela, suspenda por mais de 5 minutos, acorde, aperte HOME, espere alguns segundos e envie os logs em Configurações > Sistema.

# SwitchU 2.16.2

If HOME crashes while a game is suspended, it now comes back by itself instead of leaving a black screen.

## English

When the menu died above a suspended game, the daemon would not start it again until the game was closed: the screen stayed black, with the game paused behind it. One known cause is a GPU fault on the way back to HOME, the same family as the 2.13.2 report where the menu closed by itself with a game suspended. Both fixes come from [OmniLaunch](https://github.com/ncarvalho99/omnilaunch).

- **The menu comes back above a suspended game.** If HOME closes unexpectedly while a game is suspended, the daemon starts it again, and the game stays suspended where you left it.
- **A GPU fault no longer kills the menu on the spot.** Once the graphics queue reports an error, every later call on it is skipped. That includes the calls made while shutting down, because any of them would abort the menu without writing a line. The menu leaves its drawing loop, saves, and exits cleanly, and the daemon relaunches it. The log says where the fault was seen (`[gpu-fault]`).

The 2.16.1 restore screen and this fix have not run on a console yet. If the menu closes by itself, send the logs from Settings > System.

---

## Português

Se o HOME cair com um jogo suspenso, ele agora volta sozinho em vez de deixar a tela preta.

Quando o menu morria por cima de um jogo suspenso, o daemon não o abria de novo até o jogo ser fechado: a tela ficava preta, com o jogo pausado por trás. Uma causa conhecida é uma falha da GPU na volta ao HOME, da mesma família do relato da 2.13.2 em que o menu fechou sozinho com um jogo suspenso. As duas correções vêm do [OmniLaunch](https://github.com/ncarvalho99/omnilaunch).

- **O menu volta por cima de um jogo suspenso.** Se o HOME fechar sem querer com um jogo suspenso, o daemon o abre de novo, e o jogo continua suspenso onde você parou.
- **Uma falha da GPU não derruba mais o menu na hora.** Depois que a fila gráfica acusa erro, toda chamada seguinte a ela é pulada, inclusive as do encerramento, porque qualquer uma delas abortaria o menu sem escrever uma linha. O menu sai do laço de desenho, salva e fecha direito, e o daemon o abre de novo. O log diz onde a falha foi vista (`[gpu-fault]`).

A tela de restauração da 2.16.1 e esta correção ainda não rodaram num console. Se o menu fechar sozinho, envie os logs em Configurações > Sistema.

# SwitchU 2.16.1

The first boot after a CNX pack update no longer sits on a black screen for minutes.

## English

Updating the CNX pack empties `/config`, SwitchU's settings included, and the next boot brings them back from `/backup/SwitchU`. Until now that copy ran before HOME appeared: on one console it was 1 GB and three and a half minutes of black screen, long enough to think the console had hung.

- **A progress screen while the settings come back.** HOME starts at once and shows "Restoring your settings", with a progress bar, the files and megabytes copied, and a reminder not to turn the console off. When the settings are back, HOME (or the tutorial, if it was never finished) opens by itself.
- **Downloaded artwork follows behind HOME.** SteamGridDB images and game artwork are copied while you already use the menu, with a small "Restoring artwork" notice at the top; the grid reloads when they are all back. If the console is turned off first, the rest comes back on the next boot.
- **A much smaller backup.** Caches SwitchU rebuilds on its own (decoded SteamGridDB images, preview caches, half-finished theme installs) and files rewritten at every boot are no longer backed up, and the ones already in the backup are removed from it on the first normal boot.
- The settings file now always comes back, even if some other file fails to copy. Holding it back made the tutorial start over and the next boot back up the empty settings over the real ones.
- The daemon logs any moment its main loop stalls for more than a second, and which step took the time: one boot's log showed HOME frozen for 48 seconds waiting on it.

After a pack update the launcher itself still has to be turned back on in SwitchU Manager: the pack deletes the HOME override on purpose. A suggestion to keep launchers like SwitchU across pack updates is open at [CostelaCNX/CNX#286](https://github.com/CostelaCNX/CNX/issues/286).

Not tested on a console yet. To see the progress screen, rename `sdmc:/config/SwitchU` and restart.

---

## Português

A primeira inicialização depois de atualizar o pacote CNX não fica mais minutos numa tela preta.

Atualizar o pacote CNX esvazia a pasta `/config`, inclusive as configurações do SwitchU, e a inicialização seguinte as traz de volta de `/backup/SwitchU`. Até agora essa cópia rodava antes de o HOME aparecer: num console foram 1 GB e três minutos e meio de tela preta, tempo suficiente para achar que o console tinha travado.

- **Uma tela de progresso enquanto as configurações voltam.** O HOME abre na hora e mostra "Restaurando suas configurações", com barra de progresso, os arquivos e megabytes copiados e um aviso para não desligar o console. Quando as configurações voltam, o HOME (ou o tutorial, se ele nunca foi concluído) abre sozinho.
- **As artes baixadas vêm depois, com o HOME já aberto.** As imagens do SteamGridDB e as artes dos jogos são copiadas enquanto você já usa o menu, com um aviso pequeno "Restaurando artes do backup" no topo; a grade recarrega quando tudo voltar. Se o console for desligado antes, o resto volta na inicialização seguinte.
- **Um backup bem menor.** Caches que o SwitchU refaz sozinho (imagens decodificadas do SteamGridDB, caches de prévia, instalações de tema pela metade) e arquivos reescritos a cada inicialização deixaram de ir para o backup, e os que já estavam lá são apagados na primeira inicialização normal.
- O arquivo de configurações agora sempre volta, mesmo que outro arquivo falhe na cópia. Retê-lo fazia o tutorial recomeçar e a inicialização seguinte gravar as configurações vazias por cima das verdadeiras no backup.
- O daemon registra no log qualquer momento em que o loop principal trava por mais de um segundo, e qual etapa demorou: o log de uma inicialização mostrou o HOME congelado por 48 segundos esperando por ele.

Depois de atualizar o pacote, o launcher em si ainda precisa ser reativado no SwitchU Manager: o pacote apaga o override do HOME de propósito. Uma sugestão para preservar launchers como o SwitchU nas atualizações está aberta em [CostelaCNX/CNX#286](https://github.com/CostelaCNX/CNX/issues/286).

Ainda não testado num console. Para ver a tela de progresso, renomeie `sdmc:/config/SwitchU` e reinicie.

# SwitchU 2.16.0

A port from PoloNX's SwitchU (up to c4416d4, 2026-11-15) and a few of ncarvalho99's OmniLaunch fixes, plus a closer look at sleep: the console seemed to only turn the screen off instead of really sleeping.

## English

### Sleep

- **The menu now gets out of the way before the console sleeps.** It pauses its music and stops drawing, and the system waits a moment for it before going to sleep. A menu that kept playing and presenting could keep the console from settling into sleep, with the screen dark and the battery draining.
- **Sleeping right after waking** (within the ten seconds the lock screen stays up) used to leave the menu drawing into the sleep. It now goes straight to black.
- **The logs now say whether the console really slept.** On wake they record how long it was away, how much of that time the system stayed awake, and the battery drop per hour, with a verdict. If sleep still looks wrong to you, sleep for ten minutes or more, wake the console and send the logs from Settings > System.

### Controllers

- **A single Joy-Con held sideways works in every menu**, its four buttons as A/B/X/Y, SL/SR as L/R and the stick turned to match.
- **GameCube and other external controllers** can drive HOME.

### Display and performance

- **Docking and undocking with HOME open** resizes the picture at once: 1920x1080 on the TV, 1280x720 handheld (handheld used the TV size before). Auto-sleep follows the right plan (TV or handheld) after the switch.
- **HOME draws at 30 frames per second after two seconds without input**, and back to 60 on the next press. This was meant to be there already but never kicked in.
- The SoC temperature is read on firmware 14 and later; the performance line in the log shows the GPU clock and temperature.
- The docked performance mode is kept when a game closes.

### Battery

- The **Batteries** tile and Quick Settings show the same charge, and the controller rings use your Joy-Cons' real colours (also when docked).

### Music

- **Music picks up where it stopped** when you come back to HOME from a game. Turn it off in Theme Shop > Sounds. The jump to the saved position happens off screen, so HOME stays responsive.

### Lock screen

- **Transitions:** None, Curtain, Dissolve (default, as before), Zoom or Wipe, with a soft wave over the clock and a breathing vignette. Settings > Sleep > Lock screen. Going to sleep always locks instantly.

### Themes and art

- **Manual themes:** a theme copied by hand to `switch/SwitchU/themes` shows up under Installed next to the Theme Shop ones (the shop copy wins if both have the same id). Automatic cleanup never touches that folder.
- **SteamGridDB backgrounds:** choose their quality (Off, Low, Medium, High) and blur in SwitchU Menu > SteamGridDB.
- **2x3 tiles** get their own high-resolution poster.

### Smaller fixes

- The HUD clock and HTTPS keep working when HOME starts before the system's time service; log lines show the uptime when there is no clock yet.
- Bluetooth audio search falls back to the daemon when the system refuses the menu.
- Resuming a suspended game reuses its launch splash.
- In edit mode, a moved title lands where you drop it.

None of this has run on a console yet. Both build variants compile.

---

## Português

Um port do SwitchU do PoloNX (até c4416d4, 15/11/2026) e de algumas correções do OmniLaunch do ncarvalho99, mais um olhar atento à suspensão: o console parecia só apagar a tela em vez de dormir de verdade.

### Suspensão

- **O menu agora sai da frente antes do console dormir.** Ele pausa a música e para de desenhar, e o sistema espera um instante por ele antes de suspender. Um menu que continuava tocando e desenhando podia impedir o console de dormir de verdade, com a tela apagada e a bateria descendo.
- **Suspender logo depois de acordar** (nos dez segundos em que a tela de bloqueio fica à mostra) deixava o menu desenhando dentro da suspensão. Agora ele vai direto para o preto.
- **Os logs agora dizem se o console dormiu de verdade.** Ao acordar, registram quanto tempo ele ficou fora, quanto desse tempo o sistema continuou acordado e a queda de bateria por hora, com um veredito. Se a suspensão ainda parecer errada, suspenda por dez minutos ou mais, acorde o console e envie os logs em Configurações > Sistema.

### Controles

- **Um Joy-Con sozinho de lado funciona em todos os menus**, com os quatro botões como A/B/X/Y, SL/SR como L/R e o direcional girado para combinar.
- **Controles de GameCube e outros externos** podem comandar o HOME.

### Tela e desempenho

- **Encaixar e tirar da base com o HOME aberto** ajusta a imagem na hora: 1920x1080 na TV, 1280x720 no portátil (antes o portátil usava o tamanho da TV). A suspensão automática segue a regra certa (TV ou portátil) depois da troca.
- **O HOME desenha a 30 quadros por segundo depois de dois segundos sem mexer**, e volta a 60 no próximo toque. Isso já devia existir, mas nunca funcionava.
- A temperatura do chip é lida no firmware 14 em diante; a linha de desempenho do log mostra o clock da GPU e a temperatura.
- O modo de desempenho da base é mantido quando um jogo fecha.

### Bateria

- O bloco **Baterias** e as Configurações rápidas mostram a mesma carga, e os anéis dos controles usam as cores reais dos seus Joy-Cons (também na base).

### Música

- **A música continua de onde parou** quando você volta de um jogo para o HOME. Desligue em Theme Shop > Sons. O salto para a posição salva acontece fora da tela, e o HOME continua respondendo.

### Tela de bloqueio

- **Transições:** Nenhuma, Cortina, Dissolver (padrão, como antes), Zoom ou Varrer, com uma onda suave sobre o relógio e uma vinheta que respira. Configurações > Suspensão > Tela de bloqueio. Ao suspender, o bloqueio é sempre instantâneo.

### Temas e arte

- **Temas manuais:** um tema copiado à mão para `switch/SwitchU/themes` aparece em Instalados junto com os da Theme Shop (se os dois tiverem o mesmo id, vale o da loja). A limpeza automática nunca mexe nessa pasta.
- **Fundos do SteamGridDB:** escolha a qualidade (Desligada, Baixa, Média, Alta) e o desfoque em Menu SwitchU > SteamGridDB.
- **Blocos 2x3** ganham pôster próprio em alta resolução.

### Correções menores

- O relógio do HUD e o HTTPS continuam funcionando quando o HOME abre antes do serviço de hora do sistema; as linhas do log mostram o tempo ligado quando ainda não há relógio.
- A busca de áudio Bluetooth passa pelo daemon quando o sistema recusa o menu.
- Retomar um jogo suspenso reaproveita a imagem de abertura dele.
- No modo de edição, um título movido cai onde você soltou.

Nada disso rodou num console ainda. As duas variantes compilam.

# SwitchU 2.15.1

Fixes the black screen 2.15.0 left on every console without Frame Tap.

## English

- **HOME no longer hangs on a black screen at start-up.** 2.15.0 asked the system for Frame Tap's service before drawing anything; on a console without Frame Tap that request never returns, so the menu waited forever. The menu now checks that the service exists first.
- **The boot guard now catches a menu that hangs, not only one that crashes.** A menu that has not drawn its first frame 60 seconds after starting (or after the console wakes) is ended and counted as a start-up failure, so the usual recovery follows: safe mode, then rolling a fresh update back to the previous version, then the stock HOME menu.

If 2.15.0 left your console on a black screen: hold Power for 12 seconds, then copy this zip to the root of the SD card from a computer.

---

## Português

Corrige a tela preta que a 2.15.0 deixava em todo console sem o Frame Tap.

- **O HOME não trava mais em tela preta ao iniciar.** A 2.15.0 pedia ao sistema o serviço do Frame Tap antes de desenhar qualquer coisa; num console sem o Frame Tap esse pedido nunca volta, e o menu ficava esperando para sempre. Agora o menu confere antes se o serviço existe.
- **A proteção de boot agora pega um menu que trava, não só um que fecha.** Um menu que não desenhou o primeiro quadro 60 segundos depois de abrir (ou depois que o console acorda) é encerrado e contado como falha de inicialização, e a recuperação de sempre entra: modo seguro, depois a volta de uma atualização recente para a versão anterior, depois o HOME original.

Se a 2.15.0 deixou seu console em tela preta: segure o Power por 12 segundos e copie este zip para a raiz do cartão SD pelo computador.

# SwitchU 2.15.0

A large port from PoloNX's SwitchU (up to 727435a, 2026-10-30): game posters in the single-row view, icon packs with an online shop, a reorganized Theme Shop, and a Battery Saver mode with a round of memory savings. Everything the fork already had stays.

## English

### Posters in the single-row view

- **Dynamic Line** can show SteamGridDB's tall 2:3 posters with the game's logo, instead of square icons. Turn it on or off, and choose where SteamGridDB art appears (grid, single row, folders), in **SwitchU Menu > SteamGridDB**.
- A poster is the same picture the fork already used as the **Cover** (same file in `config/SwitchU/covers`), so nothing is downloaded twice.
- **Folders** show a preview of the games inside, or a custom icon or poster of their own (Folder Options). Each folder can open as Grid, Single row or Auto.
- **ZL/ZR** jump between sections in the single row. Switching between grid and single row is animated.

### Tiles

- Games can be **1x1, 2x1, 4x2, 2x2 or 2x3**. 2x1 and 4x2 use SteamGridDB's wide art, 2x3 uses the poster.
- Moving a large tile onto others now trades places or packs them into the freed space, instead of refusing.
- The launch zoom matches the tile's shape, and the blue selection fits posters and wide tiles.
- Game Options can remove each kind of art (hero, logo, icon, poster, wide).

### Icon packs

- **SwitchU Menu > Icons** switches the icons of the side bar and HOME buttons: Default, the new Atmos pack, packs that come with a theme, and packs from the online shop (saved in `switch/SwitchU/icons`).
- Colour packs can be tinted (hue, saturation, lightness) per pack; icons can adapt their contrast to the theme.

### Theme Shop

- **Themes** and **Icons** each have an Installed shelf and a Shop shelf; options are split into **Sounds** and **Interface**.
- The fork's Animated Themes, Music, SteamGridDB, Update and Uninstall tabs and its theme catalogues are all still there.
- The catalogue is refreshed every time the shop opens (the SD copy is used offline).
- A theme song that is really AAC renamed to `.mp3` is skipped instead of freezing the menu.

### Battery Saver and memory

- **Battery Saver** (Quick Settings or SwitchU Menu > Interface) runs HOME with fewer artworks loaded and less GPU memory.
- Always on: the screen shown when you come back from a game is kept at half resolution and released after the fade; folder art and SteamGridDB caches are capped; the single-row background loads at 640x360.
- The CPU boost some games leave on (FastLoad) is switched off when the game closes, so HOME no longer feels slow after them.
- Frame Tap: when a Frame Tap viewer is connected, HOME switches to the light path by itself.

### Optional MTP sysmodule

- PoloNX's **SwitchU-MTP** (USB file transfer, based on Atmosphère's haze) is built as a separate optional package. It is **not** in the release zips and not part of the menu.

### Not taken

- PoloNX's limit on relaunching the menu after graphics failures (it would stop the fork's safe mode from engaging), the profile carousel, the Quick Settings music player, and the cursor-motion and page-transition options.

None of this has run on a console yet. If a view misbehaves, Minus goes back to the Grid; Settings > System > Send logs sends what is needed.

---

## Português

Um porte grande do SwitchU do PoloNX (até o 727435a, 30/10/2026): pôsteres dos jogos na visualização em linha, pacotes de ícones com loja online, uma Loja de Temas reorganizada e um modo Economia de Bateria com várias economias de memória. Tudo o que o fork já tinha continua.

### Pôsteres na visualização em linha

- A **Linha Dinâmica** pode mostrar os pôsteres verticais 2:3 do SteamGridDB com o logo do jogo, no lugar dos ícones quadrados. Ligue ou desligue, e escolha onde a arte do SteamGridDB aparece (grade, linha, pastas), em **Menu SwitchU > SteamGridDB**.
- O pôster é a mesma imagem que o fork já usava como **Capa** (mesmo arquivo em `config/SwitchU/covers`), então nada é baixado duas vezes.
- As **pastas** mostram uma prévia dos jogos de dentro, ou um ícone ou pôster próprio (Opções da pasta). Cada pasta pode abrir em Grade, Linha ou Automático.
- **ZL/ZR** pulam entre seções na linha. A troca entre grade e linha é animada.

### Blocos

- Os jogos podem ter **1x1, 2x1, 4x2, 2x2 ou 2x3**. 2x1 e 4x2 usam a arte larga do SteamGridDB, 2x3 usa o pôster.
- Mover um bloco grande para cima de outros agora troca de lugar ou acomoda os outros no espaço liberado, em vez de recusar.
- O zoom ao abrir segue o formato do bloco, e a seleção azul se ajusta a pôsteres e blocos largos.
- As Opções do jogo podem remover cada tipo de arte (fundo, logo, ícone, pôster, larga).

### Pacotes de ícones

- **Menu SwitchU > Ícones** troca os ícones da barra lateral e dos botões do HOME: Padrão, o novo pacote Atmos, pacotes que vêm com um tema e pacotes da loja online (salvos em `switch/SwitchU/icons`).
- Pacotes coloridos podem ser tingidos (matiz, saturação, luminosidade) por pacote; os ícones podem ajustar o contraste ao tema.

### Loja de Temas

- **Temas** e **Ícones** têm cada um uma prateleira de Instalados e uma de Loja; as opções foram divididas em **Sons** e **Interface**.
- As abas do fork (Temas Animados, Música, SteamGridDB, Atualizar e Desinstalar) e os catálogos de temas continuam todos lá.
- O catálogo é atualizado toda vez que a loja abre (sem internet, usa a cópia do SD).
- Uma música de tema que na verdade é AAC renomeado para `.mp3` é pulada em vez de travar o menu.

### Economia de Bateria e memória

- **Economia de Bateria** (Configurações rápidas ou Menu SwitchU > Interface) roda o HOME com menos artes carregadas e menos memória de GPU.
- Sempre ativo: a tela mostrada na volta de um jogo fica em meia resolução e é liberada depois do fade; as artes de pasta e os caches do SteamGridDB têm limite; o fundo da linha carrega em 640x360.
- O boost de CPU que alguns jogos deixam ligado (FastLoad) é desligado quando o jogo fecha, e o HOME não fica mais lento depois deles.
- Frame Tap: com um visualizador do Frame Tap conectado, o HOME passa sozinho para o modo leve.

### Sysmodule MTP opcional

- O **SwitchU-MTP** do PoloNX (transferência de arquivos por USB, baseado no haze do Atmosphère) é compilado como pacote opcional à parte. Ele **não** está nos zips da release nem faz parte do menu.

### O que ficou de fora

- O limite do PoloNX para reabrir o menu depois de falhas gráficas (impediria o modo seguro do fork de entrar), o carrossel de perfis, o player de música das Configurações rápidas e as opções de movimento do cursor e transição de página.

Nada disso rodou em console ainda. Se uma visualização se comportar mal, o Minus volta para a Grade; Configurações > Sistema > Enviar logs manda o que for preciso.

# SwitchU 2.14.0

Play offline no longer keeps the menu offline while its game is suspended, Send logs now carries Atmosphère's crash reports, and two rendering fixes from upstream.

## English

### Play offline only while you play

- A game set to play offline had the wireless turned off at launch and back on only when it **closed**. Left suspended under the menu, it kept the whole console offline: the update check, the Theme Shop and Send logs all failed for as long as it stayed suspended. That is why a console with such a game suspended for days never saw 2.13.3.
- Now **HOME gives the wireless back** while the game waits under the menu, and **resuming the game turns it off again** before the game is on screen.
- If you switch Airplane Mode on yourself from the menu in between, that choice is yours: the wireless stays off and closing the game will not turn it back on.
- On 2.13.0 to 2.13.3, close a game set to play offline before updating.

### Send logs includes crash reports

- **Settings > System > Send logs** now also sends the newest Atmosphère reports: up to 6 from `atmosphere/crash_reports` and 4 from `atmosphere/fatal_reports`. They name the program that crashed and where, which a log cut off mid-frame cannot. They have their own share of the archive, so the logs still fit.
- The README named the fatal reports folder wrong (`fatal_errors`); it is `fatal_reports`.

### Rendering

- **Text cache:** each new piece of text was stored twice, and once the cache was full it grew past its limit instead of reusing a slot. Each text now takes one slot and its memory is counted correctly. From ncarvalho99's OmniLaunch.
- One redundant GPU queue flush per frame is gone.
- **Waking from sleep:** the menu rebuilds its swapchain on wake, which PoloNX found going stale across sleep and freezing the menu on its last frame. The fork had not shown it yet; this keeps it that way. A `[power] console awake: swapchain rebuilt` line goes to the log.

---

## Português

Jogar sem internet não deixa mais o menu sem internet enquanto o jogo está suspenso, o envio de logs passa a levar os relatórios de crash do Atmosphère, e duas correções de renderização vindas do upstream.

### Sem internet só enquanto você joga

- Um jogo marcado para jogar sem internet desligava o Wi-Fi ao abrir e só religava quando ele **fechava**. Suspenso debaixo do menu, deixava o console inteiro sem internet: a busca de atualização, a Loja de Temas e o envio de logs falhavam enquanto ele ficasse suspenso. Foi por isso que um console com um jogo assim suspenso por dias nunca viu a 2.13.3.
- Agora o **HOME devolve o Wi-Fi** enquanto o jogo espera debaixo do menu, e **voltar ao jogo desliga de novo** antes de o jogo aparecer na tela.
- Se você ligar o Modo Avião no menu nesse meio-tempo, a escolha é sua: o Wi-Fi fica desligado e fechar o jogo não religa.
- Na 2.13.0 a 2.13.3, feche o jogo marcado para jogar sem internet antes de atualizar.

### O envio de logs leva os relatórios de crash

- **Configurações > Sistema > Enviar logs** agora também manda os relatórios mais recentes do Atmosphère: até 6 de `atmosphere/crash_reports` e 4 de `atmosphere/fatal_reports`. Eles dizem qual programa travou e onde, coisa que um log cortado no meio de um quadro não diz. Eles têm uma parte própria do arquivo, então os logs continuam cabendo.
- O README dava o nome errado da pasta de relatórios fatais (`fatal_errors`); é `fatal_reports`.

### Renderização

- **Cache de textos:** cada texto novo era guardado duas vezes, e com o cache cheio ele passava do limite em vez de reaproveitar uma vaga. Agora cada texto ocupa uma vaga e a memória dele é contada certo. Vem do OmniLaunch do ncarvalho99.
- Saiu um envio repetido da fila da GPU a cada quadro.
- **Ao acordar da suspensão:** o menu recria a swapchain ao acordar, que o PoloNX viu ficar inválida durante a suspensão e congelar o menu no último quadro. O fork ainda não tinha mostrado isso; assim continua. Uma linha `[power] console awake: swapchain rebuilt` vai para o log.

---

# SwitchU 2.13.3

The console now reconnects to the internet by itself after the connection drops, like the stock HOME menu.

## English

### Internet reconnects on its own

- The Switch only keeps a network connection while some program asks for it. The stock HOME menu keeps such a request open all the time, which is why the stock console reconnects after a drop. SwitchU replaces that menu and never asked, so after a drop — with no game running that wanted the internet — nothing asked to reconnect, and you had to reconnect by hand.
- The daemon now keeps a **persistent network request** open, as the stock menu does: when the connection drops, the system holds the request and keeps trying to bring the network back.
- Every change in that request and in the connection status is written to the log (`[net]`), so the next logs show when the connection dropped and how long it took to come back.
- **Play offline** keeps working: the request just waits while the game's wireless is off and resumes when it comes back on.

---

## Português

O console agora reconecta à internet sozinho depois que a conexão cai, como o menu HOME original.

### A internet reconecta sozinha

- O Switch só mantém uma conexão de rede enquanto algum programa pede por ela. O menu HOME original deixa um pedido desses aberto o tempo todo, e é por isso que o console original reconecta depois de uma queda. O SwitchU substitui esse menu e nunca pedia, então depois de uma queda — sem nenhum jogo aberto querendo internet — ninguém pedia para reconectar, e era preciso reconectar à mão.
- O daemon agora mantém um **pedido de rede persistente**, como o menu original: quando a conexão cai, o sistema segura o pedido e continua tentando trazer a rede de volta.
- Cada mudança nesse pedido e no estado da conexão vai para o log (`[net]`), então os próximos logs mostram quando a conexão caiu e quanto tempo levou para voltar.
- **Jogar sem internet** continua funcionando: o pedido só espera enquanto o Wi-Fi do jogo está desligado e volta quando ele religa.

---

# SwitchU 2.13.2

**Fixes 2.13.1, which does not boot.** 2.13.1 shrank the daemon's heap to 1 MB, and Horizon only accepts heap sizes in multiples of 2 MB: the daemon (SwitchU's replacement for the HOME menu) aborted before it could run anything, and the console stopped at error 2128-0100 (program 0100000000000023) on every boot. 2.13.1 has been pulled back to a pre-release. 2.13.2 uses 2 MB, which still gives 6 MB back to the System pool. Everything else in 2.13.1 is included.

## English

### If your console stops at 2128-0100 after 2.13.1

The console cannot reach SwitchU or the Homebrew Menu, so the files go onto the SD card from a PC:

1. Turn the console off (hold POWER for 12 seconds) and put the SD card in a PC — or boot hekate and use **Tools > USB Tools > SD Card** to mount it over USB.
2. Extract **SwitchU-2.13.2.zip** to the root of the SD card, overwriting the files (`atmosphere/` and `switch/` folders).
3. Boot normally.

### What is in 2.13.2

- Daemon heap: 2 MB (was 8 MB up to 2.13.0, 1 MB in the broken 2.13.1).
- New **Test Vibration** in Settings > Controllers: every connected controller vibrates for half a second, a message lists the players that accepted the command, and the log records each controller's answer. A controller listed there that did not move ignores the command itself — some third-party pads have their own vibration switch or intensity setting.
- From 2.13.1: Vibration in Quick Settings, L3 fallback and logging, SteamGridDB backdrop top-up, the "Restore default" notice.

---

## Português

**Corrige a 2.13.1, que não inicia.** A 2.13.1 reduziu o heap do daemon para 1 MB, e o Horizon só aceita tamanhos de heap múltiplos de 2 MB: o daemon (o substituto do SwitchU para o menu HOME) abortava antes de rodar qualquer coisa, e o console parava no erro 2128-0100 (programa 0100000000000023) em todo boot. A 2.13.1 voltou a ser pré-release. A 2.13.2 usa 2 MB, o que ainda devolve 6 MB ao pool System. Todo o resto da 2.13.1 está incluído.

### Se o seu console parou no 2128-0100 depois da 2.13.1

O console não chega ao SwitchU nem ao Homebrew Menu, então os arquivos vão para o cartão SD pelo PC:

1. Desligue o console (segure POWER por 12 segundos) e coloque o cartão SD no PC — ou entre no hekate e use **Tools > USB Tools > SD Card** para montá-lo pelo USB.
2. Extraia o **SwitchU-2.13.2.zip** na raiz do cartão SD, substituindo os arquivos (pastas `atmosphere/` e `switch/`).
3. Inicie normalmente.

### O que tem na 2.13.2

- Heap do daemon: 2 MB (era 8 MB até a 2.13.0, 1 MB na 2.13.1 quebrada).
- Novo **Testar vibração** em Configurações > Controles: cada controle conectado vibra por meio segundo, uma mensagem lista os jogadores que aceitaram o comando, e o log registra a resposta de cada controle. Um controle que aparece na lista e não mexeu ignora o comando por conta própria — alguns controles de terceiros têm o próprio liga/desliga ou ajuste de intensidade da vibração.
- Da 2.13.1: Vibração nas configurações rápidas, contorno e logs do L3, fundo do SteamGridDB completado, aviso do "Restaurar padrão".

---

# SwitchU 2.13.1

Vibration joins Quick Settings, a game whose SteamGridDB scan saved only a logo now gets its backdrop, "Restore default" says when there is nothing to restore, and the daemon gives 7 MB back to the memory pool games share with the system.

## English

### Quick Settings

- New **Vibration** switch, the same setting as Settings > Controllers > Vibration.
- L3 opens Quick Settings even when focus was left outside the menu tree after returning from a game (the same fix Plus already had). Every L3 press is now logged with where focus was and what, if anything, blocked it, for the cases where it still does not open.

### Artwork

- The SteamGridDB scan treated a game with only a logo as done, so a backdrop missing from an earlier attempt never arrived. Seen on a downgraded Zelda: it matched at full score but stayed with no backdrop. The scan now tops up a missing backdrop like it already did for logos and covers. Run SwitchU Menu > SteamGridDB > scan once to fill them in.
- **Restore default** (Customize / Active artwork, and inside the Gallery) now says when the game has no custom cover or background from the Gallery, instead of reporting a restore that changed nothing. SteamGridDB artwork is changed in its own picker.

### Memory (issue #2)

- The daemon's heap goes from 8 MB to 1 MB. Its high-water mark never passed 8 KB in 45 samples from a console, including game launches and an update install. Those 7 MB come out of the System pool, the one every sysmodule shares with the services a game starts.

---

## Português

A Vibração entra nas Configurações rápidas, um jogo cuja busca do SteamGridDB salvou só o logo agora recebe o fundo, o "Restaurar padrão" avisa quando não há nada para restaurar, e o daemon devolve 7 MB ao pool de memória que os jogos dividem com o sistema.

### Configurações rápidas

- Novo interruptor de **Vibração**, a mesma opção de Configurações > Controles > Vibração.
- O L3 abre as Configurações rápidas mesmo quando o foco ficou fora do menu depois de voltar de um jogo (a mesma correção que o + já tinha). Todo aperto do L3 agora vai para o log, com onde estava o foco e o que bloqueou, se algo bloqueou, para os casos em que ainda não abrir.

### Artes

- A busca do SteamGridDB considerava pronto um jogo só com logo, então um fundo que faltou numa tentativa anterior nunca chegava. Visto num Zelda com downgrade: casava com nota máxima e continuava sem fundo. A busca agora completa o fundo que falta, como já fazia com logo e capa. Rode a busca em Menu SwitchU > SteamGridDB uma vez para preencher.
- **Restaurar padrão** (Personalizar / Arte ativa, e dentro da Galeria) agora avisa quando o jogo não tem capa ou fundo personalizado da Galeria, em vez de dizer que restaurou sem mudar nada. A arte do SteamGridDB se troca no seletor dela.

### Memória (issue #2)

- O heap do daemon passa de 8 MB para 1 MB. O pico de uso nunca passou de 8 KB em 45 medições de um console, incluindo lançamentos de jogos e a instalação de uma atualização. Esses 7 MB saem do pool System, o que todos os sysmodules dividem com os serviços que um jogo inicia.

---

# SwitchU 2.13.0

Play a single game with the internet off, without putting the whole console in Airplane Mode. Also: the Vibration setting shows the console's real switch, renaming a game steers its SteamGridDB search, and the Theme Shop stops offering themes that could never download.

## English

### Play offline

- New in the game dossier: **Play offline: On/Off**. When a marked game starts, SwitchU switches the console's internet off; when it closes (or another game starts), the internet comes back.
- Only the internet goes off — the network half of Airplane Mode. Bluetooth and NFC stay on, so wireless controllers keep working. A wired connection through the dock is not affected.
- If Airplane Mode was already on, nothing changes and nothing is turned back on afterwards. If the console loses power mid-game, the internet is restored on the next boot.
- While the game is suspended in the background, the menu is offline too (Theme Shop, artwork, update check).

### Fixes

- **Vibration** in Settings > Controllers is now an on/off switch tied to the console's own "Controller Vibration" setting. It used to show the vibration volume, which stays at 100% when vibration is turned off, so it read "on" while no game vibrated.
- **Rename** now always changes the SteamGridDB search term. Before, it only did when the console reported no name at all, so a game SteamGridDB could not find under its reported name stayed without artwork. Each artwork search in the picker also writes what it found to the log.
- **Theme Shop**: ncarvalho99's server lists about sixty themes but refuses every download from this fork (HTTP 403). The shop now reads his public GitHub mirror instead — 8 themes, all installable — alongside PoloNX's catalogue.

---

## Português

Jogue um único jogo sem internet, sem colocar o console inteiro em modo avião. Também: a opção Vibração mostra o interruptor real do console, renomear um jogo muda a busca do SteamGridDB, e a Loja de Temas para de oferecer temas que nunca baixavam.

### Jogar sem internet

- Novo no dossiê do jogo: **Jogar sem internet: Sim/Não**. Quando um jogo marcado abre, o SwitchU desliga a internet do console; quando ele fecha (ou outro jogo abre), a internet volta.
- Só a internet desliga — a parte de rede do modo avião. Bluetooth e NFC continuam ligados, então os controles sem fio funcionam. Cabo de rede no dock não é afetado.
- Se o modo avião já estava ligado, nada muda e nada é religado depois. Se o console desligar no meio do jogo, a internet volta no próximo boot.
- Enquanto o jogo estiver suspenso em segundo plano, o menu também fica sem internet (Loja de Temas, artes, busca de atualização).

### Correções

- **Vibração** em Configurações > Controles agora é um interruptor liga/desliga ligado à opção "Vibração dos controles" do próprio console. Antes mostrava o volume de vibração, que fica em 100% com a vibração desligada, então aparecia "ligada" enquanto nenhum jogo vibrava.
- **Renomear** agora sempre muda o termo de busca do SteamGridDB. Antes só mudava quando o console não informava nome nenhum, então um jogo que o SteamGridDB não achava pelo nome informado ficava sem arte. Cada busca de arte no seletor também grava no log o que encontrou.
- **Loja de Temas**: o servidor do ncarvalho99 lista uns sessenta temas mas recusa todo download deste fork (HTTP 403). A loja agora lê o espelho público dele no GitHub — 8 temas, todos instaláveis — junto com o catálogo do PoloNX.

---

# SwitchU 2.12.1

A fix for the menu's own internet access, broken since 2.11.0: the Theme Shop, the update check and Send logs all failed with "no connection" while the console's Wi-Fi itself worked. The SwitchU Menu icon is back to the color palette.

## English

### Internet in the menu works again

- Since 2.11.0 the automatic clock sync ran a few seconds after boot, before anything else needed the network, and switched the console's socket service on without ever switching it off. libnx does not count those calls, so every later HTTP request — Theme Shop catalog and downloads, the update check, SteamGridDB, game details and Send logs — failed with `0x00000F59` (already initialized) for the rest of the session. The console's Wi-Fi, the clock sync and the connection applet were never affected.
- Both now share one reference-counted socket runtime: the first user switches it on, the last one switches it off. The clock sync holds it (and its NIFM session) only for the query.
- **Updating from 2.11.0 or 2.12.0:** the menu's own updater cannot download this release, since it is the thing that was broken. Open **SwitchU Manager** from the Homebrew Menu and update from there (it has its own network code), or copy the zip's `atmosphere/` and `switch/` folders to the SD card over MTP or a card reader.

### Icon

- The SwitchU Menu entry in the sidebar and the XMB view uses the color-palette icon again; 2.11.0 had replaced it with a Joy-Con artwork.

---

## Português

Uma correção para a internet do próprio menu, quebrada desde a 2.11.0: a Loja de Temas, a busca de atualização e o Enviar logs falhavam com "sem conexão" enquanto o Wi-Fi do console funcionava. O ícone do SwitchU Menu voltou a ser a paleta de cores.

### A internet do menu volta a funcionar

- Desde a 2.11.0 a sincronização automática do relógio rodava alguns segundos depois do boot, antes de qualquer outra coisa precisar da rede, e ligava o serviço de sockets do console sem nunca desligar. A libnx não conta essas chamadas, então toda requisição HTTP seguinte — catálogo e downloads da Loja de Temas, busca de atualização, SteamGridDB, detalhes de jogos e Enviar logs — falhava com `0x00000F59` (já inicializado) até o fim da sessão. O Wi-Fi do console, a sincronização do relógio e o applet de conexão nunca foram afetados.
- Os dois agora dividem um runtime de sockets com contagem de referência: o primeiro a usar liga, o último desliga. A sincronização do relógio segura o runtime (e a sessão do NIFM) só durante a consulta.
- **Atualizando da 2.11.0 ou 2.12.0:** o atualizador do menu não consegue baixar esta versão, porque é justamente ele que estava quebrado. Abra o **SwitchU Manager** pelo Homebrew Menu e atualize por lá (ele tem o próprio código de rede), ou copie as pastas `atmosphere/` e `switch/` do zip para o cartão SD por MTP ou leitor de cartão.

### Ícone

- A entrada SwitchU Menu na barra lateral e na visualização XMB voltou a usar o ícone da paleta de cores; a 2.11.0 tinha trocado por uma arte de Joy-Con.

---

# SwitchU 2.12.0

The Settings backlog closes: the console language, the TV audio format and the TV screen size are editable and apply on the spot, a confirmed action cleans up leftover theme folders, and the menu and daemon get leaner — the wallpaper's frames share big GPU blocks instead of one each, the five overlay render targets only exist once an overlay opens, and sounds decode when first played. The three remaining open questions now write their whole answer into the logs.

## English

### Settings

- **Console Language** has a Change button: the console's own language list in the searchable picker, with a confirmation, written with `setsysSetLanguageCode`. It applies at the next restart, and the dialog says so.
- **Speaker Auto-Mute** also applies immediately on firmware 13+ (audctl command 30 — libnx has no wrapper, so it is a one-byte raw call). The saved flag still covers the next boot.
- **TV Audio Output** applies immediately too (`audctlSetAudioOutputMode` on the TV target), besides being saved.
- **TV Screen Size (underscan)** is a live slider now; it had been written and commented out since 2.5.0. Only a TV can show the effect.

### Clean up theme files

- New in Settings > Storage (issue #3): scans `config/SwitchU/themes` when pressed, offers **only** folders holding no readable `theme.json`, shows their names and total size, and deletes after a confirmation, committing the card. Valid themes, the active theme, the built-ins and `theme_presets.ini` cannot be touched by construction.

### Memory (issue #2 plan)

- The menu's heap ladder tops at **384 MB** instead of 416 — the ~32 MB stay in the applet pool for the system.
- The animated wallpaper's frames now live in an **8 MB-chunk arena** instead of one GPU memory block per frame: a 300-frame sequence drops from 300 driver blocks to ~25, and the whole arena is freed at once when the theme changes. (600 individual blocks once crashed the console mid-load; this takes the class of problem away.)
- The five full-resolution offscreen targets (dialog and settings backdrops, the sharp blur pair, the frozen scene) are created **on the first overlay use** instead of at boot: ~18 MB back in any session that never opens one.
- The daemon slims down: main-thread stack 1 MB → 512 KB and the stratosphere heap 2 MB → 1 MB. Its 8 MB main heap waits for the high-water log (`heap=…KB peak=…KB`, written since 2.5.6) before shrinking.
- Sound effects decode on first play instead of all at preset load, and `menu.json` now declares the applet memory pool it actually lives in.

### The three open questions log their own answers

- **Wi-Fi**: the toggle writes a `[settings-wifi]` line with the live NIFM radio state before and after the saved flag, plus the connection status — one look says whether the radio drops immediately or only at the next boot.
- **Auto-sleep**: every change writes a `[settings-sleep]` transaction, and the daemon logs the plans it applies at boot — against the timestamped sleep requests, one test says whether a new delay counts immediately.
- **Old themes**: the installed-themes scan logs its result whenever it changes, orphan folders marked; a theme "deleted" before fork.11 coming back shows up by name, and deleting it again was already logged.
- After testing on a console, **Settings > System > Send logs to the developer** carries all of it.

---

## Português

A fila de Configurações fecha: o idioma do console, o formato de áudio da TV e o tamanho da tela são editáveis e valem na hora, uma ação confirmada limpa pastas de tema órfãs, e o menu e o daemon ficam mais magros — os quadros do papel de parede dividem blocos grandes de GPU em vez de um cada, os cinco alvos de overlay só existem depois que um overlay abre, e os sons decodificam no primeiro uso. As três perguntas abertas que restavam agora escrevem a resposta inteira nos logs.

### Configurações

- **Idioma do console** ganhou um botão Alterar: a lista de idiomas do próprio console no seletor com busca, com confirmação, gravada com `setsysSetLanguageCode`. Vale a partir do próximo reinício, e o diálogo avisa.
- **Auto-mute do alto-falante** também aplica na hora no firmware 13+ (comando 30 do audctl — a libnx não tem wrapper, então é uma chamada bruta de um byte). O flag salvo continua valendo para o próximo boot.
- **Saída de áudio da TV** também aplica na hora (`audctlSetAudioOutputMode` no alvo da TV), além de salvar.
- **Tamanho da tela (underscan)** virou um slider de verdade; estava escrito e comentado desde a 2.5.0. Só uma TV mostra o efeito.

### Limpar arquivos de tema

- Novo em Configurações > Armazenamento (issue #3): varre `config/SwitchU/themes` ao tocar, oferece **só** pastas sem um `theme.json` legível, mostra os nomes e o tamanho total, e apaga depois da confirmação, com commit do cartão. Temas válidos, o tema ativo, os embutidos e o `theme_presets.ini` são intocáveis por construção.

### Memória (plano da issue #2)

- A escada de heap do menu agora para em **384 MB** em vez de 416 — os ~32 MB ficam no pool de applets para o sistema.
- Os quadros do papel de parede animado agora vivem numa **arena de blocos de 8 MB** em vez de um bloco de GPU por quadro: uma sequência de 300 quadros cai de 300 blocos no driver para ~25, e a arena inteira é liberada de uma vez na troca de tema. (600 blocos individuais já derrubaram o console no meio do carregamento; isso elimina a classe do problema.)
- Os cinco alvos offscreen de resolução cheia (fundos de diálogo e configurações, o par de desfoque, a cena congelada) nascem **no primeiro uso de um overlay** em vez de no boot: ~18 MB de volta em qualquer sessão que não abre nenhum.
- O daemon emagrece: stack da thread principal 1 MB → 512 KB e heap do stratosphere 2 MB → 1 MB. O heap principal de 8 MB espera o log de marca-d'água (`heap=…KB peak=…KB`, gravado desde a 2.5.6) antes de encolher.
- Os efeitos sonoros decodificam no primeiro uso em vez de todos na carga do preset, e o `menu.json` passa a declarar o pool de memória de applet em que ele realmente vive.

### As três perguntas abertas escrevem a própria resposta

- **Wi-Fi**: o interruptor grava uma linha `[settings-wifi]` com o estado vivo do rádio (NIFM) antes e depois do flag salvo, mais o status de conexão — uma olhada diz se o rádio cai na hora ou só no próximo boot.
- **Suspensão automática**: cada mudança grava uma transação `[settings-sleep]`, e o daemon registra no boot os planos que aplicou — contra os pedidos de sleep com carimbo de hora, um teste diz se o atraso novo vale na hora.
- **Temas antigos**: a varredura de Instalados registra o resultado sempre que ele muda, com as pastas órfãs marcadas; um tema "apagado" antes da fork.11 que volta aparece pelo nome, e apagá-lo de novo já era registrado.
- Depois de testar no console, **Configurações > Sistema > Enviar logs** carrega tudo isso.


---

# SwitchU 2.11.0

Nine home views instead of two — Flow, Shelf and Deck in 3D, a fullscreen Cover pager, an XMB bar, a Niagara-style list and Metro live tiles join the grid and the dynamic line. The menu now fills the whole TV when docked, protects itself against a theme that crashes it at start-up, verifies and can roll back its own updates, and picks up a pile of fixes from the open PoloNX pull requests.

## English

### Nine launcher views

- **Minus** cycles the view on the HOME screen; the full selector lives in SwitchU Menu > Options > **Launcher View**. Grid stays first in the cycle, so it is always one press away if a view misbehaves.
- **Flow (3D)**: a coverflow of game cases, with box art on the front when a vertical cover exists and the game icon otherwise.
- **Shelf (3D)**: an Xbox 360-style library row with reflections.
- **Deck (3D)**: a card ribbon with the hero artwork behind it.
- **Cover**: one fullscreen cover at a time, paged with a slide.
- **XMB**: a PSP/PS3 cross-media bar — applets in the columns, games in their own column.
- **List (Niagara)**: a vertical list with a details card — publisher, version, storage, play stats and a synopsis (fetched from the public nlib API, no key needed).
- **Metro (Live Tiles)**: a tile wall in the sLaunch/Windows Phone manner. **Y** cycles a tile between 1x1, 2x1 and 2x2; the sizes are remembered per game.
- The 3D views and Cover use vertical covers (600x900) from SteamGridDB when your API key is set: the scraper now also fetches box covers, and the game's artwork menu gains a **Cover** slot.
- Folders render their icon grid in every view; opening one always lands on its first title.
- All of this comes from ncarvalho99's OmniLaunch (GPL-3), adapted back to SwitchU: same views, without his rename, update feed, client-key services or video wallpapers. Nothing here has been tested on a console yet.

### Fills the TV when docked

- Docked, the menu drew a 720p image in the middle of the 1080p output with black borders all around. The display layer is now sized to 1920x1080 and the image scaled to it, like the stock HOME menu (PoloNX #154). `menu.log` writes a `[menu] layer ... size 1920x1080 rc=0x0` line.

### Safe mode

- A menu that dies repeatedly while starting (a broken theme, a bad asset) used to leave the console looping. After three start-up crashes the menu now comes up in **safe mode**: built-in theme, built-in sounds, no music, nothing third-party parsed — in memory only, your config.json is not rewritten. A dialog explains it and offers to leave safe mode (restart).
- If safe mode itself keeps dying, the daemon renames the qlaunch override away (reversible) and reboots into the stock HOME menu rather than leaving a dead console.
- The guard state survives power loss; powering off normally within seconds of a menu start does not count as a crash.

### Updates verify themselves and can roll back

- The in-app updater refuses a release whose ZIP carries no SHA-256 digest on GitHub, and verifies the downloaded archive against the digest before anything is staged.
- Applying an update now keeps the files it replaces in `config/SwitchU/update/rollback` behind a journal. A power cut mid-apply is repaired or rolled back at the next boot, and if the updated menu crash-loops, the previous version is restored before any stock fallback. The backup is dropped the first time the new menu proves healthy.

### Settings

- **Timezone** in Settings > System is now a Change button: the console's own timezone list in a searchable picker, written back to the system.
- es-419, pt-PT, fr-CA and en-GB consoles no longer fall back to English: each reads the closest language that ships. Spanish is complete (every key en-US has), and the Manager gains a Spanish translation.
- SteamGridDB searches that die in TLS now say that a wrong console clock breaks HTTPS and point at Settings > System, instead of showing a blank error.

### Fixes from the open PoloNX pull requests

- Plus+Minus (voice guidance) no longer demands both buttons on the same frame (#139).
- Right on a selector or action row in Options no longer acts like A (#157).
- The battery widget no longer shows 0 % with no charge icon right after boot (#149).
- The tutorial body text survives the font cache filling up (#143).
- Bluetooth connect/disconnect/unpair run off the UI thread — an out-of-range headset no longer freezes the menu (#138).
- A second HOME press with nothing left to dismiss resumes the suspended game, like the stock menu (#150).
- The analog stick steps between icons more calmly than the D-pad; circling it no longer skips across the grid (#158).
- A-Z, Recent and the other sorted views place larger tiles first-fit instead of shrinking them to 1x1 (#151).
- Moving a title into a folder no longer insert-shifts everything after it; music no longer skips when something calls play twice (#133).
- HOME over a forwarder closes it instead of freezing the console on its last frame; retail games still suspend (#161).
- After a fast return the visible page's icons upload in a burst instead of one per frame (#152).

### Under the hood

- The daemon only rewrites its app catalog when the content actually changed (fingerprint), the widget-store save and the activity-log prefetch left the start-up path, and the SteamGridDB backdrop re-resolves only when the focused title changed.
- Every start that is not the cold boot now takes the fast-return path, suspended title or not.

---

## Português

Nove modos de exibição em vez de dois — Flow, Shelf e Deck em 3D, capas em tela cheia, uma barra XMB, uma lista estilo Niagara e os blocos dinâmicos do Metro se juntam à grade e à linha dinâmica. O menu agora preenche a TV inteira na dock, se protege de um tema que derruba a inicialização, verifica e consegue desfazer as próprias atualizações, e traz uma pilha de correções dos pull requests abertos do PoloNX.

### Nove modos de exibição

- **Minus** troca o modo na tela HOME; o seletor completo fica em Menu SwitchU > Opções > **Modo de exibição**. A Grade é sempre a primeira do ciclo, a um toque de distância se algum modo se comportar mal.
- **Flow (3D)**: um coverflow de caixinhas de jogo, com a capa na frente quando existe capa vertical e o ícone do jogo quando não.
- **Shelf (3D)**: a estante estilo Xbox 360, com reflexos.
- **Deck (3D)**: uma fita de cartões com a arte de fundo do jogo atrás.
- **Capa**: uma capa em tela cheia por vez, com paginação deslizante.
- **XMB**: a barra do PSP/PS3 — applets nas colunas, jogos numa coluna própria.
- **Lista (Niagara)**: lista vertical com um cartão de detalhes — publicadora, versão, armazenamento, estatísticas de jogo e uma sinopse (da API pública nlib, sem chave).
- **Metro (Blocos Dinâmicos)**: uma parede de blocos ao estilo sLaunch/Windows Phone. **Y** alterna o bloco entre 1x1, 2x1 e 2x2; os tamanhos ficam gravados por jogo.
- Os modos 3D e a Capa usam capas verticais (600x900) do SteamGridDB quando a sua chave de API está configurada: o scraper agora também baixa capas, e o menu de arte do jogo ganha um espaço **Capa**.
- As pastas desenham sua grade de ícones em todos os modos; abrir uma sempre foca o primeiro título.
- Tudo isso vem do OmniLaunch do ncarvalho99 (GPL-3), adaptado de volta ao SwitchU: os mesmos modos, sem a troca de nome, o feed de atualização, os serviços com chave dele ou os papéis de parede em vídeo. Nada disso foi testado num console ainda.

### Preenche a TV na dock

- Na dock, o menu desenhava uma imagem 720p no meio da saída 1080p, com bordas pretas em volta. A camada de vídeo agora é dimensionada para 1920x1080 e a imagem é escalada, como no menu HOME original (PoloNX #154). O `menu.log` registra uma linha `[menu] layer ... size 1920x1080 rc=0x0`.

### Modo seguro

- Um menu que morre repetidamente ao iniciar (um tema quebrado, um recurso ruim) deixava o console em loop. Depois de três quedas na inicialização, o menu agora sobe em **modo seguro**: tema padrão, sons padrão, sem música, nada de terceiros é lido — só em memória, o seu config.json não é reescrito. Um aviso explica e oferece sair do modo seguro (reinicia).
- Se o próprio modo seguro continuar morrendo, o daemon renomeia o override do qlaunch (reversível) e reinicia no menu HOME original, em vez de deixar um console morto.
- O estado da proteção sobrevive a quedas de energia; desligar normalmente logo depois de o menu abrir não conta como queda.

### Atualizações verificadas e com rollback

- O atualizador do menu recusa uma release cujo ZIP não tem o SHA-256 publicado no GitHub, e confere o arquivo baixado contra ele antes de preparar qualquer coisa.
- Aplicar uma atualização agora guarda os arquivos substituídos em `config/SwitchU/update/rollback`, com um diário. Uma queda de energia no meio é reparada ou desfeita no boot seguinte, e se o menu atualizado entrar em loop de queda, a versão anterior volta antes de qualquer retorno ao menu original. A cópia é descartada na primeira vez que o menu novo se prova saudável.

### Configurações

- O **Fuso horário** em Configurações > Sistema agora tem um botão Alterar: a lista de fusos do próprio console num seletor com busca, gravada de volta no sistema.
- Consoles em es-419, pt-PT, fr-CA e en-GB não caem mais para o inglês: cada um lê o idioma mais próximo que existe. O espanhol está completo (todas as chaves do en-US), e o Manager ganhou tradução para espanhol.
- Buscas do SteamGridDB que morrem no TLS agora dizem que um relógio errado quebra o HTTPS e apontam para Configurações > Sistema, em vez de um erro em branco.

### Correções dos pull requests abertos do PoloNX

- Plus+Minus (leitura de voz) não exige mais os dois botões no mesmo frame (#139).
- Direita numa lista ou ação das Opções não age mais como o A (#157).
- A bateria não aparece mais com 0 % e sem ícone de carga logo depois do boot (#149).
- O texto do tutorial sobrevive ao cache de fontes encher (#143).
- Conectar/desconectar/desparear Bluetooth roda fora da thread da interface — um fone fora de alcance não congela mais o menu (#138).
- Um segundo HOME sem nada para fechar volta ao jogo suspenso, como no menu original (#150).
- O analógico anda entre os ícones com mais calma que o D-pad; girar ele não pula mais pela grade (#158).
- A-Z, Recentes e os outros modos ordenados encaixam os blocos maiores inteiros em vez de encolher para 1x1 (#151).
- Mover um título para dentro de uma pasta não empurra mais tudo que vem depois; a música não dá mais um pulo quando algo chama play duas vezes (#133).
- HOME por cima de um forwarder fecha o forwarder em vez de congelar o console no último frame; jogos de verdade continuam suspendendo (#161).
- Depois de uma volta rápida, os ícones da página visível sobem em rajada em vez de um por frame (#152).

### Por baixo do capô

- O daemon só reescreve o catálogo de apps quando o conteúdo mudou de fato (impressão digital), a gravação dos widgets e a pré-carga do registro de atividades saíram do caminho de inicialização, e o fundo do SteamGridDB só se recalcula quando o título focado mudou.
- Toda inicialização que não é o boot frio agora usa o caminho de volta rápida, com ou sem título suspenso.


---

# SwitchU 2.10.0

The logs can be sent to the developer straight from the console, the top of the single-row view no longer puts profiles on top of the buttons, and the daemon asks for normal performance again when an application closes.

## English

### Logs

- New in Settings > System, below "Save logs for copying": **Send logs to the developer**. It closes the current logs, packs the archived `menu-*.log` and `daemon-*.log` into a zip and sends it over the internet, so a problem can be looked at without taking the card out.
- It asks first. The logs list your games, play times and user nicknames, and nothing leaves the console until you confirm.
- The newest logs go first; when they do not all fit in one message, the oldest are the ones left out.
- The option exists only in the releases of this fork. A build made from the source by somebody else has no key for the endpoint and does not show it.

### Single-row view

- With four accounts and the "add user" tile, the profile bar ran over Settings and the media button landed on Controllers. The profiles and the two buttons beside them are now centred in the space between the two groups of applets.
- From the sixth account on the avatars shrink to fit, down to the eight accounts a console can hold. The grid view is unchanged.

### Performance

- The menu once came back from a long install session drawing three times slower, and stayed that way: what a CPU boost left on by the application looks like. When an application closes, the daemon now asks for the normal mode again and writes a `[perf-config]` line to `daemon.log` with the configuration before and after; another one is written each time the menu comes up. Not yet confirmed on a console -- if the menu still turns slow after a game or a homebrew, that log says why.

---

## Português

Os logs podem ser enviados ao desenvolvedor direto do console, o topo do modo linha não põe mais os perfis em cima dos botões, e o daemon volta a pedir o desempenho normal quando um aplicativo fecha.

### Logs

- Novo em Configurações > Sistema, abaixo de "Salvar logs para cópia": **Enviar logs para o desenvolvedor**. Fecha os logs atuais, junta os `menu-*.log` e `daemon-*.log` arquivados num zip e envia pela internet, para um problema ser investigado sem tirar o cartão.
- Ele pergunta antes. Os logs listam seus jogos, tempos de jogo e apelidos dos usuários, e nada sai do console sem a sua confirmação.
- Os logs mais novos vão primeiro; quando não cabem todos numa mensagem, os mais antigos ficam de fora.
- A opção só existe nas releases deste fork. Uma build feita do código-fonte por outra pessoa não tem a chave do endpoint e não mostra a opção.

### Modo linha

- Com quatro contas e o botão de "adicionar usuário", a barra de perfis passava por cima de Configurações e o botão de mídia caía em cima de Controles. Os perfis e os dois botões ao lado agora ficam centralizados no espaço entre os dois grupos de applets.
- A partir da sexta conta os avatares diminuem para caber, até as oito contas que um console comporta. O modo grade não mudou.

### Desempenho

- O menu voltou uma vez de uma sessão longa de instalação desenhando três vezes mais devagar, e ficou assim: o jeito de um boost de CPU deixado ligado pelo aplicativo. Quando um aplicativo fecha, o daemon agora pede o modo normal de novo e grava uma linha `[perf-config]` no `daemon.log` com a configuração antes e depois; outra é gravada cada vez que o menu sobe. Ainda não confirmado no console -- se o menu continuar lento depois de um jogo ou homebrew, esse log diz o porquê.

---

# SwitchU 2.9.0

The menu half of ncarvalho99's 2.6.5: icons can go to any empty slot, the SteamGridDB options get a tab of their own with an opacity setting, and the sidebar answers to a tap. The daemon also starts logging power requests.

## English

### Grid

- While rearranging, an icon can be dropped on any empty slot of any page; it no longer has to follow the last one.
- Folder entries with no title behind them are removed, and the cursor no longer lands on the second half of a wide widget when moving up or down.

### SteamGridDB

- The SteamGridDB options moved out of System Settings into a **SteamGridDB** tab in the SwitchU menu, after Music: show artwork, the API key and the scan for missing artwork.
- New there: **artwork opacity**, from 0 to 100%, for the hero and logo behind the menu. It starts at 50%, which is a little stronger than before in the grid and a little lighter in the single-row view.
- The **RAWG** and **IGDB** keys for the dossier's metascore and time to beat moved to the same tab, under Game details.

### Touch

- A tap on a sidebar button or on the power icon now opens it.

### Power

- The daemon writes a `[power] request` line to `daemon.log` before it restarts or shuts the console down, and if the request is refused it goes back to work instead of staying frozen. The restart path itself is unchanged.

### Not taken from 2.6.5

- His change to how the console restarts, and the update bridge to his OmniLauncher repository. This fork keeps updating from its own releases.

---

## Português

A parte do menu da 2.6.5 do ncarvalho99: os ícones podem ir para qualquer espaço vazio, as opções do SteamGridDB ganham uma aba própria com ajuste de opacidade, e a barra lateral responde ao toque. O daemon também passa a registrar os pedidos de energia.

### Grade

- Ao reorganizar, um ícone pode ser solto em qualquer espaço vazio de qualquer página; não precisa mais vir logo depois do último.
- Entradas de pasta sem título por trás são removidas, e o cursor não para mais na segunda metade de um widget largo ao subir ou descer.

### SteamGridDB

- As opções do SteamGridDB saíram das Configurações do Sistema e foram para uma aba **SteamGridDB** no menu SwitchU, depois de Música: exibir as artes, a chave de API e a busca de artes que faltam.
- Novo ali: **opacidade das artes**, de 0 a 100%, para a arte de fundo e o logo atrás do menu. Começa em 50%, um pouco mais forte que antes na grade e um pouco mais leve na linha única.
- As chaves **RAWG** e **IGDB**, da nota e do tempo de jogo no dossiê, foram para a mesma aba, em Detalhes do jogo.

### Toque

- Tocar num botão da barra lateral ou no ícone de energia agora abre o que ele faz.

### Energia

- O daemon grava uma linha `[power] request` no `daemon.log` antes de reiniciar ou desligar o console, e se o pedido for recusado ele volta a funcionar em vez de ficar travado. O caminho de reinício em si não mudou.

### O que não veio da 2.6.5

- A mudança dele na forma de reiniciar o console e a ponte de atualização para o repositório OmniLauncher dele. Este fork continua atualizando pelas próprias releases.

---

# SwitchU 2.8.0

Animations throughout the menu and a theme that follows the time of day, from PoloNX's repository, plus names for Switch 2 Edition titles and a fresh icon after a reinstall.

## English

### Animations

- While a game is being moved, every other tile wiggles, and the moving icon glides to its new slot instead of jumping there.
- Folders zoom out of their tile when they open and fly back into it when they close; the folder name rises out of the panel.
- Page changes are animated in the Wii U style, and so is the switch into the single-row view. On a grid with a single page, trying to go further gives a small bump.
- From PoloNX/SwitchU#106 by PtitLegume. The folder name is still a button while a folder is open: A renames it and UP from the top row reaches it.

### Automatic theme

- A new **Automatic Theme** entry in the Theme Shop options switches between a day theme and a night theme, either at fixed hours or at sunrise and sunset where you are. For the latter the console asks ip-api.com once for an approximate location from its public IP; nothing is sent unless you choose that mode. The theme is checked again whenever the console wakes. Also from #106.

### Names and icons

- A Switch 2 Edition can keep its name outside the ordinary control data, so it showed its title id on the grid. The daemon now looks in the extra data slots when nothing else names a title (firmware 19.0.0 and later). From #111 by tomvita.
- Uninstalling a game from SwitchU drops its cached name and icon at once, so reinstalling a version with a different icon shows the new one. From #118 by bshurikan.

---

## Português

Animações pelo menu inteiro e um tema que acompanha a hora do dia, do repositório do PoloNX, além de nomes para títulos Switch 2 Edition e ícone novo depois de reinstalar.

### Animações

- Enquanto um jogo é movido, os outros ícones tremem, e o ícone movido desliza até o lugar novo em vez de pular.
- As pastas saem do próprio ícone ao abrir e voltam para ele ao fechar; o nome da pasta sobe de dentro do painel.
- A troca de página é animada no estilo do Wii U, e a passagem para a linha única também. Numa grade de uma página só, tentar ir além dá um pequeno tranco.
- Do PoloNX/SwitchU#106, de PtitLegume. O nome da pasta continua sendo um botão com a pasta aberta: o A renomeia e o ↑ a partir da primeira fileira chega nele.

### Tema automático

- Uma entrada nova, **Tema automático**, nas opções da loja de temas, alterna entre um tema de dia e um de noite, em horários fixos ou no nascer e pôr do sol onde você está. Para isso o console pergunta uma vez ao ip-api.com uma localização aproximada pelo IP público; nada é enviado se você não escolher esse modo. O tema é conferido de novo sempre que o console acorda. Também do #106.

### Nomes e ícones

- Um Switch 2 Edition pode guardar o nome fora dos dados comuns do jogo, e por isso aparecia com o title id na grade. O daemon agora procura nos espaços extras quando nada mais dá nome ao jogo (firmware 19.0.0 em diante). Do #111, de tomvita.
- Desinstalar um jogo pelo SwitchU apaga na hora o nome e o ícone guardados, então reinstalar uma versão com outro ícone mostra o novo. Do #118, de bshurikan.

---

# SwitchU 2.7.0

What PoloNX's own repository gained since his 1.2.0 comes to this fork: coming back from a game is immediate, a suspended game resumes with a short fade, and folders get styles and a cover.

## English

### Back to HOME at once

- When you leave for a game, the menu saves the frame on screen with its page, folder and focus. When HOME brings it back, that frame is shown straight away while the menu rebuilds behind it, and the live menu fades in on the same page, folder and focused game. From PoloNX/SwitchU#104 by bshurikan.
- Resuming a suspended game plays a short fade to black instead of the full launch animation, and the outline of a suspended game pulses harder so it is easier to spot. From #105, also by bshurikan.
- The saved frame is half resolution, 0.9 MB, and is left out of the configuration backup.

### Folders

- Six new folder styles next to Classic -- Simple, Minimal, Tab, Ring, Manila and Label -- and a **Show cover** option that puts the folder's first game on the tile. Both are in the folder options and apply to every folder. Classic is still this fork's glass folder, so nothing changes until you pick another style. From #100 by bshurikan.
- Moving a game into a folder from page 2 onwards no longer freezes the moving icon in the corner (#100).
- Inside a folder, dropping a game on another swaps the two instead of leaving a blank tile and shifting the rest (#102).
- A tap outside the icons closes an open folder, as B does (#108).

### Memory

- The hero and logo of wide game cards are kept only for the page on screen, and released when you leave it. They used to stay loaded for the whole grid, so their cost grew with every wide card in the library. From PoloNX's #88.

### What was not brought in

- The rest of PoloNX's #88 and #98 change how his daemon's main loop waits; this fork's daemon works differently and does not have the delay #98 fixes. His #110 was already here through ncarvalho99's version.
- PR #106 (animations, by PtitLegume) is still open and partly in progress. It will be looked at again at the next release.

---

## Português

O que o repositório do próprio PoloNX ganhou depois da 1.2.0 chega a este fork: voltar de um jogo é imediato, um jogo suspenso volta com um fade curto, e as pastas ganham estilos e capa.

### De volta ao HOME na hora

- Quando você sai para um jogo, o menu guarda a tela como estava, com a página, a pasta e o foco. Quando o HOME o traz de volta, essa tela aparece na hora enquanto o menu se reconstrói por trás, e o menu de verdade aparece com um fade na mesma página, pasta e jogo focado. Do PoloNX/SwitchU#104, de bshurikan.
- Retomar um jogo suspenso faz um fade curto para preto em vez da animação completa de abertura, e o contorno do jogo suspenso pulsa mais forte, para ficar fácil de ver. Do #105, também de bshurikan.
- A tela guardada tem metade da resolução, 0,9 MB, e fica fora do backup da configuração.

### Pastas

- Seis estilos novos de pasta ao lado do Clássico -- Simples, Mínimo, Aba, Anel, Manila e Etiqueta -- e a opção **Mostrar capa**, que coloca o primeiro jogo da pasta no ícone. Os dois ficam nas opções da pasta e valem para todas. O Clássico continua sendo a pasta de vidro deste fork, então nada muda até você escolher outro estilo. Do #100, de bshurikan.
- Mover um jogo para uma pasta a partir da página 2 não trava mais o ícone em movimento no canto (#100).
- Dentro de uma pasta, soltar um jogo sobre outro troca os dois de lugar em vez de deixar um espaço vazio e empurrar o resto (#102).
- Tocar fora dos ícones fecha a pasta aberta, como o B (#108).

### Memória

- A arte e o logo dos cartões largos de jogo ficam carregados só para a página na tela, e são liberados quando você sai dela. Antes ficavam carregados para a grade inteira, e o custo crescia com cada cartão largo da biblioteca. Do #88 do PoloNX.

### O que não entrou

- O resto do #88 e o #98 do PoloNX mudam o jeito como o laço principal do daemon dele espera; o daemon deste fork funciona de outro jeito e não tem o atraso que o #98 corrige. O #110 dele já estava aqui pela versão do ncarvalho99.
- O PR #106 (animações, de PtitLegume) continua aberto e com partes em andamento. Ele será olhado de novo na próxima release.

---

# SwitchU 2.6.0

ncarvalho99's features from 2.5.0 to 2.6.4 come to this fork, the dossier gathers its details on the console, and games the console cannot name get their names from the internet.

## English

### From ncarvalho99's 2.6.x

- Everything he added from 2.5.0 to 2.6.4: **favorites** and a Favorites sort, the **Quick Settings** panel, the daily **Activity Log**, an **Atmosphere cheat manager** in each game's dossier, **WaraWara Plaza**, a **custom soundtrack** from your own music folder with the **Multimedia Center** and a music shop, page auto-flip while holding the d-pad, page deletion on ZL, folders that move across empty slots, clock sync over the internet at boot, a prompt to fetch artwork when a new game is installed, and names for game updates that store them compressed. Thanks to him for all of it.
- The sort order on **R** now has five modes, with Favorites before Most played. If you had Most played selected, it stays selected.
- What depended on his servers was left out or given another route. His servers answer only his own builds since 2026-09-21, so this fork does not carry his client key. The music shop searches and downloads through public YouTube fallbacks, and a server of your own (`tools/switchu_ytdl_service.py`) can be set as `ytdlBackendUrl` in `config.json`. The new-game artwork prompt appears only with a personal SteamGridDB key, since without one the download would go through his server.

### The dossier's details, gathered on the console

- The dossier's online details came from ncarvalho99's server, which now refuses this fork, so every dossier said they were unavailable. They now come straight from public sources: description, publisher, release date, genres, player count and screenshots from the nlib title API, with no key needed.
- The **metascore** (RAWG) and **time to beat** (IGDB) need keys of your own, free to create, entered in **Settings > SteamGridDB > Game details**. Without them those fields show a dash. There is no source for a user score any more.
- Marking a game as a port no longer refuses every platform: that check also asked his server.
- The dash in empty dossier fields showed as "â€"", and long text could be cut in the middle of an accented letter. Both fixed.

### Names for games the console cannot name

- A game with no usable name of its own -- a downgraded release, for example -- showed its title id on the grid and could not be found on SteamGridDB. Such games are now named from a built-in table of well-known titles or, once per game, from the nlib title API. The answer is kept on the card, and a name you give the game yourself still wins.

---

## Português

As funcionalidades do ncarvalho99 da 2.5.0 à 2.6.4 chegam a este fork, o dossiê busca os detalhes direto do console, e jogos que o console não sabe nomear ganham nome pela internet.

### Da 2.6.x do ncarvalho99

- Tudo o que ele acrescentou da 2.5.0 à 2.6.4: **favoritos** e a ordenação por favoritos, o painel de **Quick Settings**, o **registro diário de atividade**, um **gerenciador de cheats** do Atmosphere no dossiê de cada jogo, a **WaraWara Plaza**, **trilha sonora própria** a partir da sua pasta de músicas com a **Central Multimídia** e uma loja de músicas, virar página segurando o direcional, apagar página com ZL, pastas que passam por espaços vazios, relógio acertado pela internet no boot, um aviso para baixar a arte quando um jogo novo é instalado, e nomes de updates de jogos que os guardam comprimidos. Obrigado a ele por tudo isso.
- A ordenação no **R** agora tem cinco modos, com Favoritos antes de Mais jogados. Se você estava em Mais jogados, continua em Mais jogados.
- O que dependia dos servidores dele ficou de fora ou ganhou outro caminho. Os servidores dele só atendem as builds dele desde 21/09/2026, então este fork não leva a chave de cliente dele. A loja de músicas busca e baixa pelos caminhos públicos do YouTube, e um servidor seu (`tools/switchu_ytdl_service.py`) pode ser configurado como `ytdlBackendUrl` no `config.json`. O aviso de arte para jogo novo só aparece com uma key pessoal do SteamGridDB, porque sem ela o download passaria pelo servidor dele.

### Os detalhes do dossiê, buscados no console

- Os detalhes online do dossiê vinham do servidor do ncarvalho99, que agora recusa este fork, então todo dossiê dizia que eles não estavam disponíveis. Agora vêm direto de fontes públicas: descrição, publisher, data de lançamento, gêneros, número de jogadores e screenshots pela API de títulos da nlib, sem precisar de chave.
- O **metascore** (RAWG) e o **tempo para zerar** (IGDB) precisam de chaves suas, gratuitas, cadastradas em **Configurações > SteamGridDB > Detalhes dos jogos**. Sem elas, esses campos mostram um travessão. Não existe mais fonte para a nota dos usuários.
- Marcar um jogo como port não recusa mais todas as plataformas: essa verificação também consultava o servidor dele.
- O travessão dos campos vazios do dossiê aparecia como "â€"", e textos longos podiam ser cortados no meio de uma letra acentuada. Os dois foram corrigidos.

### Nomes para jogos que o console não sabe nomear

- Um jogo sem nome próprio -- uma versão com downgrade, por exemplo -- mostrava o title id na grade e não era encontrado no SteamGridDB. Agora esses jogos recebem nome de uma tabela de títulos conhecidos ou, uma vez por jogo, da API de títulos da nlib. A resposta fica guardada no cartão, e um nome que você mesmo der ao jogo continua valendo por cima.

---

# SwitchU 2.5.9

SwitchU keeps a copy of its configuration where a pack's clean install cannot reach it, and puts it back by itself.

## English

### A backup that survives a clean install

- The CNX Updater's clean install deletes every folder at the root of the card except a short list, and `config/SwitchU` is not on it. That folder holds everything SwitchU knows about you -- settings, the SteamGridDB key, folders and game order, themes, artwork -- so a console that went through one came back at the first-run tutorial with all of it gone.
- `backup` is on the list the clean install spares. At every boot, before the menu starts, the daemon now copies what changed in `config/SwitchU` to `backup/SwitchU`: small files are compared byte for byte, artwork and theme media by size, and every file goes in by rename, so a power cut leaves the previous copy. Caches, logs and update staging are left out; they rebuild themselves.
- When a boot finds `config/SwitchU/config.json` missing and the backup has one, it restores the backup instead, before the menu reads anything. The menu comes up as it was, without the tutorial. `config.json` is copied last in both directions, so an interrupted copy is simply redone at the next boot.
- The backup never deletes anything: a theme removed from SwitchU stays in it. Uninstalling SwitchU removes the backup too.
- The first boot on this version copies the whole folder, artwork included, and takes a little longer once. The daemon's log says how long (`[backup] ... in N ms`).

### What the CNX Updater does to SwitchU

- Before a firmware update the CNX Updater looks for a HOME menu theme in `atmosphere/contents/0100000000001000`, which is also where SwitchU lives, and offers only to delete it or to cancel. Every firmware update through it therefore switches SwitchU off. SwitchU Manager's **Update** or **Repair installation** puts it back, and with this release the configuration returns with it if it was lost. The README describes both cases.

### Renaming a game and fetching its artwork

- Renaming a game that has no name of its own changed the name on screen but not the term SwitchU searches SteamGridDB with, which stayed the game's hex id until the menu restarted. Fetching artwork right after the rename therefore found nothing. The new name is now the search term straight away.

---

## Português

O SwitchU guarda uma cópia da configuração onde a instalação limpa de um pack não alcança, e a coloca de volta sozinho.

### Um backup que sobrevive à instalação limpa

- A instalação limpa do CNX Updater apaga todas as pastas da raiz do cartão exceto uma lista curta, e `config/SwitchU` não está nela. Essa pasta guarda tudo o que o SwitchU sabe sobre você -- configurações, a key do SteamGridDB, pastas e ordem dos jogos, temas, artes -- então um console que passou por ela voltava no tutorial inicial sem nada disso.
- `backup` está na lista que a instalação limpa poupa. A cada boot, antes de o menu abrir, o daemon agora copia o que mudou em `config/SwitchU` para `backup/SwitchU`: arquivos pequenos são comparados byte a byte, artes e mídia de temas pelo tamanho, e cada arquivo entra por renomeação, então uma queda de energia deixa a cópia anterior. Caches, logs e arquivos de update ficam de fora; eles se refazem sozinhos.
- Quando um boot encontra `config/SwitchU/config.json` faltando e o backup tem um, ele restaura o backup, antes de o menu ler qualquer coisa. O menu sobe como estava, sem tutorial. O `config.json` é copiado por último nos dois sentidos, então uma cópia interrompida é refeita no boot seguinte.
- O backup nunca apaga nada: um tema removido do SwitchU continua nele. Desinstalar o SwitchU remove o backup também.
- O primeiro boot nesta versão copia a pasta inteira, artes incluídas, e demora um pouco mais uma vez. O log do daemon diz quanto (`[backup] ... in N ms`).

### O que o CNX Updater faz com o SwitchU

- Antes de atualizar o firmware, o CNX Updater procura um tema do menu HOME em `atmosphere/contents/0100000000001000`, que é também onde o SwitchU fica, e só oferece apagar ou cancelar. Toda atualização de firmware por ele, portanto, desliga o SwitchU. O **Update** ou o **Repair installation** do SwitchU Manager o colocam de volta, e com esta versão a configuração volta junto se tiver sido perdida. O README descreve os dois casos.

### Renomear um jogo e buscar a arte

- Renomear um jogo sem nome próprio mudava o nome na tela, mas não o termo que o SwitchU usa para buscar no SteamGridDB, que continuava sendo o id hexadecimal do jogo até o menu reiniciar. Buscar a arte logo depois de renomear, portanto, não achava nada. Agora o nome novo passa a ser o termo de busca na hora.

---

# SwitchU 2.5.8

SwitchU Manager can install updates again, including the file it runs from.

## English

### Updating from SwitchU Manager

- Every update started from SwitchU Manager failed with "Unable to back up sdmc:/switch/SwitchU-Manager/SwitchU-Manager.nro" and was rolled back. The Manager read its font from inside its own .nro and held that file open for as long as it ran. Horizon will not rename an open file, and replacing a file means renaming it. Nothing was damaged -- the rollback put every file back -- but nothing was installed either, the repair added in 2.5.7 included.
- The Manager now reads the font into memory when it starts, and lets go of its own file before an install begins, so an update replaces the Manager like any other file.
- The fix lives in the Manager that runs the update, so a 2.5.6 or 2.5.7 Manager still cannot replace itself. This release therefore also carries **SwitchU.zip**, the same payload without the Manager's .nro. Those Managers choose it on their own, so "Update to v2.5.8" works from them: it installs the menu and the daemon, puts the HOME menu override back if it was missing, and leaves the old Manager in place. The Manager catches up with the next update from SwitchU's own Update tab, or by copying the complete archive to the card.
- **For a manual install, download SwitchU-2.5.8.zip**, the complete archive. SwitchU.zip is only there for the old Managers.
- With SwitchU running, the menu holds its own font open in `switch/SwitchU`, so an update from the Manager fails the same way and rolls back. Update from the Update tab in SwitchU instead; the Manager is for when SwitchU is off or missing.

---

## Português

O SwitchU Manager volta a conseguir instalar updates, inclusive o arquivo de onde ele mesmo roda.

### Atualizar pelo SwitchU Manager

- Todo update iniciado pelo SwitchU Manager falhava com "Unable to back up sdmc:/switch/SwitchU-Manager/SwitchU-Manager.nro" e era desfeito. O Manager lia a fonte de dentro do próprio .nro e mantinha esse arquivo aberto enquanto rodava. O Horizon não renomeia um arquivo aberto, e substituir um arquivo é renomeá-lo. Nada era danificado -- o rollback devolvia todos os arquivos -- mas nada era instalado também, incluindo o reparo que entrou na 2.5.7.
- Agora o Manager lê a fonte para a memória ao abrir e solta o próprio arquivo antes de começar uma instalação, então um update substitui o Manager como qualquer outro arquivo.
- A correção fica no Manager que roda o update, então um Manager 2.5.6 ou 2.5.7 continua sem conseguir se substituir. Por isso esta release também traz o **SwitchU.zip**, o mesmo pacote sem o .nro do Manager. Esses Managers escolhem ele sozinhos, então "Update to v2.5.8" funciona a partir deles: instala o menu e o daemon, recoloca o override do menu HOME se ele estava faltando e deixa o Manager antigo onde está. O Manager se atualiza no próximo update feito pela aba Update do próprio SwitchU, ou copiando o pacote completo para o cartão.
- **Para instalar manualmente, baixe o SwitchU-2.5.8.zip**, o pacote completo. O SwitchU.zip só existe para os Managers antigos.
- Com o SwitchU rodando, o menu mantém a própria fonte aberta em `switch/SwitchU`, então um update pelo Manager falha do mesmo jeito e é desfeito. Nesse caso, atualize pela aba Update do SwitchU; o Manager é para quando o SwitchU está desligado ou faltando.

---

# SwitchU 2.5.7

SwitchU Manager can put SwitchU back after an Atmosphere update removes it.

## English

### Repairing after an Atmosphere update

- SwitchU takes the place of the HOME menu through one file, `atmosphere/contents/0100000000001000/exefs.nsp`. Packs that update Atmosphere and the firmware, the CNX Pack among them, clear `atmosphere/contents`, and that file goes with it. The console then boots into Nintendo's HOME menu, and SwitchU Manager could only say that the override was not found and that the operation was blocked. The Manager's update button said "Up to date", which was true and did not help.
- When the file is missing and the latest release on GitHub is the version already installed, the button now reads **Repair installation**. It downloads that release again and installs it the same way an update does: the archive is checked first, every file goes in by rename, and any failure puts the old files back. The file is restored enabled, your configuration and themes are left alone, and a restart finishes it. When a newer release exists, the usual update restores the file too.

---

## Português

O SwitchU Manager consegue colocar o SwitchU de volta depois que uma atualização do Atmosphere o remove.

### Reparar depois de atualizar o Atmosphere

- O SwitchU ocupa o lugar do menu HOME por meio de um único arquivo, `atmosphere/contents/0100000000001000/exefs.nsp`. Packs que atualizam o Atmosphere e o firmware, como o CNX Pack, limpam `atmosphere/contents`, e esse arquivo vai junto. O console então inicia no menu HOME da Nintendo, e o SwitchU Manager só conseguia dizer que o override não foi encontrado e que a operação estava bloqueada. O botão de atualização do Manager dizia "Up to date", o que era verdade e não ajudava.
- Quando o arquivo está faltando e a release mais recente no GitHub é a versão já instalada, o botão passa a dizer **Repair installation**. Ele baixa essa release de novo e a instala do mesmo jeito que um update: o arquivo é verificado antes, cada arquivo entra por renomeação e qualquer falha devolve os arquivos antigos. O arquivo volta ativado, sua configuração e seus temas ficam intactos, e um reinício conclui. Quando existe uma release mais nova, o update normal também devolve o arquivo.

---

# SwitchU 2.5.6

An update installs in one restart instead of two, and the console can now say which build it is actually running.

## English

### One restart to install an update

- An update was only half installed by the restart that applied it. The daemon is what unpacks an update, and the daemon is inside the update: whichever copy of it the console loaded at boot is the copy that unpacks its replacement, so it could never be the new one. The menu it launched afterwards was, being read from the card once the files were already in place. Every update therefore ran a new menu against a daemon one release behind, for the whole session, and only the next boot put them back in step -- silently, with nothing anywhere saying so.
- The menu now puts the daemon in place itself, before the restart. It is the one file in the payload that nothing holds open, it is 640 KB, and the extractor swaps every file in by renaming it over its target, so an interrupted write leaves the running daemon untouched. The console comes up on the new daemon, which unpacks the menu half -- the half it cannot touch while the font is open -- and goes straight into it. One restart, both halves on the same version.
- If any part of that fails, the boot that applies the update ends in a second restart instead, which is the old behaviour made deliberate. There is no path where the two halves are left out of step.
- **Installing this release still takes two restarts**, because the code that installs it is 2.5.5's. From the next release on, one is enough.

### Saying which build is running

- The daemon logs its version at startup. The menu has always shown its own on the About tab, and while these two were out of step for a whole session there was nothing anywhere that said which was which.
- The menu's log no longer rotates every time the menu starts -- which is every time a game is closed. Five files used to cover five restarts: on one console, thirty-five minutes, with the session being asked about hours outside them. It now appends until a file reaches 512 KB, so the same five hold hours. The rotate-logs action still rotates whatever the size, since that is what it is for.
- The System memory probe now prints the heap's high-water mark alongside what is allocated at that instant. Every sample ever collected read zero allocated, which says only that those moments are quiet ones; the daemon reserves eight megabytes out of a pool with ten free, and the high-water mark is the figure a smaller reservation has to be sized against. A sample is taken right after an update is unpacked, too -- the largest allocation this process makes.

---

## Português

Um update se instala em um reinício em vez de dois, e o console agora sabe dizer qual build está realmente rodando.

### Um reinício para instalar um update

- Um update só era instalado pela metade pelo reinício que o aplicava. Quem desempacota um update é o daemon, e o daemon está dentro do update: a cópia dele que o console carregou no boot é a que desempacota a própria substituta, então nunca podia ser a nova. O menu que ela lançava em seguida, sim, porque é lido do cartão depois que os arquivos já estão no lugar. Todo update, portanto, rodava um menu novo contra um daemon uma versão atrás, pela sessão inteira, e só o boot seguinte colocava os dois em dia -- em silêncio, sem nada em lugar nenhum dizendo isso.
- Agora o menu coloca o daemon no lugar ele mesmo, antes do reinício. É o único arquivo do pacote que ninguém mantém aberto, tem 640 KB, e o extrator troca cada arquivo renomeando por cima do destino, de modo que uma gravação interrompida deixa o daemon em uso intacto. O console sobe já com o daemon novo, que desempacota a metade do menu -- a que ele não pode tocar enquanto a fonte está aberta -- e entra direto nela. Um reinício, as duas metades na mesma versão.
- Se qualquer parte disso falhar, o boot que aplica o update termina num segundo reinício, que é o comportamento antigo tornado deliberado. Não há caminho em que as duas metades fiquem fora de sincronia.
- **Instalar esta versão ainda leva dois reinícios**, porque quem a instala é o código da 2.5.5. Da próxima em diante, um basta.

### Dizer qual build está rodando

- O daemon registra a versão dele no log ao iniciar. O menu sempre mostrou a dele na aba Sobre, e enquanto os dois ficaram fora de sincronia por uma sessão inteira não havia nada que dissesse qual era qual.
- O log do menu deixa de rotacionar a cada início do menu -- que é toda vez que um jogo é fechado. Cinco arquivos cobriam cinco reinícios: num console, trinta e cinco minutos, com a sessão sobre a qual se perguntava horas fora deles. Agora ele anexa até o arquivo chegar a 512 KB, e os mesmos cinco cobrem horas. A ação de rotacionar logs continua rotacionando de qualquer tamanho, que é para isso que ela serve.
- A sonda de memória do pool System passa a imprimir a marca d'água do heap junto do que está alocado naquele instante. Toda amostra já coletada marcava zero alocado, o que diz apenas que aqueles momentos são tranquilos; o daemon reserva oito megabytes de um pool com dez livres, e a marca d'água é o número contra o qual uma reserva menor tem de ser dimensionada. Uma amostra é tirada logo depois de desempacotar um update, também -- a maior alocação que esse processo faz.

---

# SwitchU 2.5.5

A Joy-Con on its own can drive the menu, any player's controller can drive it, and Change Grip/Order can hand player 1 to somebody else.

## English

### A Joy-Con held sideways

- A single left Joy-Con could move around the menu and confirm nothing: SwitchU never told the system that a Joy-Con is held sideways here, so the system reported it upright, and upright a left Joy-Con has a d-pad, a stick, SL/SR, L/ZL and − -- no action buttons whatsoever. The console's own menu asks for the sideways orientation, which is what turns those four direction buttons into A/B/X/Y. SwitchU now asks for it too.
- One case is not covered by that, and never was on the console either: half of a pair that is still registered as a pair. The system hands it the upright layout no matter how it is held, and there are no action buttons. Register it as a player of its own in Change Grip/Order -- SL+SR -- and it works sideways.

### Any player's controller

- The menu listened to player 1 and to the console in handheld mode, and to nothing else. A second controller could not move the cursor. It now reads all eight player slots, the way a home menu should.

### Change Grip/Order

- It opened with whichever controller had opened it already seated in player 1, and that one could never be replaced: every other controller disconnected and could be reordered, player 1 could not. SwitchU was asking the applet to take the current connections over. It now opens from nothing, the way the console does, so the order can actually be redone.
- The applet is also handed the controller configuration of whatever launches it, and the daemon had never published one -- it asked the system for a setting it had never set, and passed on the empty answer. It now publishes the full set of controller styles and the sideways orientation before opening the applet, so a lone Joy-Con can be registered there. A failure to read that configuration used to stop the applet from opening at all; it no longer does.

### Logs

- The menu log records which controllers are connected, in which style, and whether a Joy-Con pair is missing a half -- once, and again whenever it changes. A controller that cannot press A can now be diagnosed from a log instead of from memory.

---

## Português

Um Joy-Con sozinho consegue usar o menu, o controle de qualquer jogador consegue usar o menu, e o Mudar a Ordem consegue passar o jogador 1 para outro controle.

### Um Joy-Con na horizontal

- Um Joy-Con esquerdo sozinho andava pelo menu e não confirmava nada: o SwitchU nunca avisou ao sistema que aqui o Joy-Con é segurado na horizontal, então o sistema o reportava na vertical -- e na vertical o Joy-Con esquerdo tem direcional, alavanca, SL/SR, L/ZL e − e nenhum botão de ação. O menu do próprio console pede a orientação horizontal, que é o que transforma aqueles quatro direcionais em A/B/X/Y. O SwitchU passa a pedir também.
- Um caso continua de fora, e sempre esteve também no console: a metade de um par que ainda está registrada como par. O sistema entrega o layout vertical a ela independentemente de como você segura, e não há botões de ação. Registre-a como jogador próprio no Mudar a Ordem -- SL+SR -- e ela funciona na horizontal.

### O controle de qualquer jogador

- O menu escutava o jogador 1 e o console no modo portátil, e mais nada. Um segundo controle não movia o cursor. Agora lê os oito lugares de jogador, como um menu principal deve fazer.

### Mudar a Ordem

- Ele abria com o controle que o tinha aberto já sentado no jogador 1, e esse nunca podia ser trocado: todos os outros desconectavam e podiam ser reordenados, o jogador 1 não. O SwitchU pedia ao applet que assumisse as conexões atuais. Agora ele abre do zero, como no console, e a ordem pode de fato ser refeita.
- O applet também recebe a configuração de controles de quem o abre, e o daemon nunca tinha publicado uma -- pedia ao sistema um ajuste que jamais fizera, e repassava a resposta vazia. Agora ele publica o conjunto completo de estilos de controle e a orientação horizontal antes de abrir o applet, para que um Joy-Con sozinho possa ser registrado ali. Uma falha na leitura dessa configuração impedia o applet de abrir; não impede mais.

### Logs

- O log do menu registra quais controles estão conectados, em qual estilo, e se falta uma metade de um par de Joy-Con -- uma vez, e de novo sempre que mudar. Um controle que não consegue apertar A passa a ser diagnosticável por log, e não por memória.

---

# SwitchU 2.5.4

Settings now show where a loaded console's memory goes, uninstalling from the Storage tab stops freezing the menu, and the clock says it changed only once it has.

## English

### Memory and sysmodules

- The System tab ends with a new section: how full the System memory pool is, how much is free, and the sysmodules Atmosphère starts at boot, named from their toolbox.json when they ship one. 2.5.2's logs showed that pool at 221 of 232 MB on the console where launches were unstable; every sysmodule on the card draws from it, alongside the services a game needs to start, and nothing on the console showed it.
- Below 16 MB free, the section says to turn off the sysmodules you do not use. On firmware 21 and later it also says why the same card can be stable before a system update and not after it: Atmosphère can add only 7 MB to this pool there, against 40 MB before.

### Uninstalling from the Storage tab

- It had its own copy of the delete, running on the menu's main thread: the menu froze with no progress until it finished, a title that only lived on the card was reported as a failure even after its files were gone, and the title stayed filed in its folder. It now goes through the same path as deleting from a game's own panel, with the progress bar.

### Date and time

- "Date and time updated." and "Clock synchronized via Internet." appeared as soon as the command was sent, before the daemon had applied it or knew whether it worked. The daemon now answers, and the message waits for that answer. A failure shows the error, and the Internet sync toggle goes back to the state the console actually holds.
- Success also means the clock reads the time that was asked for, within two minutes. Before, it was enough for one of the console's three clocks to accept it.

---

## Português

As configurações agora mostram para onde vai a memória de um console carregado, desinstalar pela aba Armazenamento deixa de travar o menu, e o relógio só diz que mudou depois de mudar.

### Memória e sysmodules

- A aba Sistema termina com uma seção nova: quanto do pool de memória System está ocupado, quanto está livre e quais sysmodules o Atmosphère inicia no boot, com o nome do toolbox.json quando existe. Os logs da 2.5.2 mostraram esse pool em 221 de 232 MB no console onde a abertura de jogos era instável; todo sysmodule do cartão usa esse pool, junto com os serviços de que um jogo precisa para iniciar, e nada no console mostrava isso.
- Com menos de 16 MB livres, a seção sugere desativar os sysmodules que você não usa. No firmware 21 em diante, ela também explica por que o mesmo cartão pode ser estável antes de uma atualização do sistema e não depois: ali o Atmosphère só consegue acrescentar 7 MB a esse pool, contra 40 MB antes.

### Desinstalar pela aba Armazenamento

- A aba tinha a própria cópia da exclusão, rodando na linha principal do menu: o menu travava sem progresso até terminar, um título que só existia no cartão era dado como falha mesmo depois de os arquivos sumirem, e o título continuava na pasta onde estava. Agora usa o mesmo caminho da exclusão pelo painel do jogo, com barra de progresso.

### Data e hora

- "Data e hora atualizadas." e "Relógio sincronizado pela Internet." apareciam assim que o comando era enviado, antes de o daemon aplicar ou saber se tinha funcionado. Agora o daemon responde, e a mensagem espera essa resposta. Uma falha mostra o erro, e o botão de sincronização pela Internet volta ao estado que o console realmente tem.
- Sucesso também passa a significar que o relógio marca a hora pedida, com tolerância de dois minutos. Antes bastava um dos três relógios do console aceitar.

---

# SwitchU 2.5.3

Returning to the menu with HOME is quicker, the grid stops rebuilding itself over and over while names and icons are being read, and the daemon's log finally carries real dates. All of it measured on a console, from the logs 2.5.2 made collectable.

## English

### Returning to the menu

- Coming back with HOME takes about two seconds, and the console's own traces say where they go: 75 ms for the daemon to react, 628 ms for the system to start the menu process, 829 ms creating the menu, 251 ms to the first frame. A quarter of that last part was ours and recent: 2.5.1 had started asking the system for the recently-played widget's total play time while the menu was being created -- a figure that is stored and never drawn. It reads the cache instead.
- The rest of the menu's creation is now timed in the log, so the next round can say which step holds the remaining half second instead of guessing at it.

### Reading names and icons

- The daemon announced itself after every single title it cached, and each announcement makes the menu reload its app list and rebuild the whole grid. Rebuilding names and icons on a full console therefore spent minutes tearing the grid down and building it again about once a second. Announcements are held back while there is still a queue.

### The daemon's log

- Every line was dated 1970, and so were the names of the archived copies, which made them impossible to tell apart or to line up against the menu's log. libnx reads the clock once at startup and counts from there; the daemon has its own startup path and never did that read. It does now, and retries until the console's clock is actually set -- a system process starts before that happens.
- The memory snapshot also records how much of the daemon's heap is really in use. What it holds is what it reserved, which never changes; on a console whose System memory pool has ten megabytes free, against the twelve this daemon reserves, the real figure is what makes it safe to reserve less.

---

## Português

Voltar ao menu pelo HOME ficou mais rápido, a grade para de se reconstruir repetidamente enquanto nomes e ícones são lidos, e o log do daemon finalmente tem datas reais. Tudo medido num console, a partir dos logs que a 2.5.2 tornou coletáveis.

### Voltar ao menu

- Voltar pelo HOME leva cerca de dois segundos, e os registros do próprio console dizem onde eles vão: 75 ms para o daemon reagir, 628 ms para o sistema iniciar o processo do menu, 829 ms criando o menu e 251 ms até o primeiro quadro. Um quarto dessa última parte era nosso e recente: a 2.5.1 passou a perguntar ao sistema o tempo total do widget de jogo recente enquanto o menu era criado — um número que é guardado e nunca exibido. Agora ele lê do cache.
- O restante da criação do menu passa a ser cronometrado no log, para a próxima rodada dizer qual etapa segura o meio segundo que falta, em vez de chutarmos.

### Leitura de nomes e ícones

- O daemon se anunciava a cada título que colocava em cache, e cada aviso faz o menu recarregar a lista de aplicativos e reconstruir a grade inteira. Reconstruir nomes e ícones num console cheio passava minutos derrubando e remontando a grade cerca de uma vez por segundo. Os avisos agora são segurados enquanto ainda há fila.

### O log do daemon

- Todas as linhas tinham data de 1970, e os nomes das cópias arquivadas também, o que tornava impossível distingui-las ou cruzá-las com o log do menu. A libnx lê o relógio uma vez, no início, e conta a partir dali; o daemon tem seu próprio início e nunca fazia essa leitura. Agora faz, e repete até o console realmente ter o relógio ajustado — um processo de sistema sobe antes disso.
- O registro de memória também passa a anotar quanto do heap do daemon está de fato em uso. O que ele ocupa é o que reservou, e isso nunca muda; num console cujo pool System tem dez megabytes livres, contra os doze que este daemon reserva, o número real é o que permite reservar menos com segurança.

---

# SwitchU 2.5.2

Everything here came from one console's logs, photos and a video. A launch that froze for half a minute, wrong icons after a catalogue reload, a game with no name, and logs that could not be copied off the card.

## English

### A launch that froze for thirty seconds

- Choosing a game left the launch animation stopped mid-expansion for about thirty seconds before the console handed over, and returning to a suspended game was slow the same way. The play time refresh -- added in 2.5.0 for the most-played view -- asked the system about every installed title, and each answer costs about a quarter of a second: 29 seconds on a console with 117 games, measured in its own log. The menu waits for its background work before giving the console to a game, so a launch during those seconds waited for the rest of the batch.
- It now asks only about titles that can have changed: the one just played, and any with no figure recorded yet. After the first run that is one query instead of a hundred and seventeen. The batch can also be stopped where it stands when a game is starting, so even a first run cannot hold a launch.

### Wrong icons after "reload games and shortcuts"

- The grid came back with the right play time badges and the wrong pictures, and stayed that way until the sort mode was changed and back. The reload replaced the grid's model with the sorted one without telling the icon loader, so every icon kept resolving to whatever title used to sit at its position. Only the hand-made order matched, which is why any sort showed it.

### Reloading is fast again

- "Reload games and shortcuts" cleared every cached name and icon and read them from the titles again -- about a second each, so roughly six minutes on a full console, with the grid on loading spinners the whole time. To pick up one new shortcut, which is what it is normally used for. It now asks only for what the catalogue is missing, and the expensive half moved to its own action, **Rebuild names and icons**, which says what it costs.

### Renaming a game

- **Rename**, in a game's dossier. Some titles have no name to give: a release downgraded to an older build can carry none at all, leaving the grid showing its title id. The chosen name holds in the grid, the title pill, the A-Z order, folders and the single-row view, and becomes the artwork search term when the title has no name of its own -- which is what lets SteamGridDB find it. An empty field restores the original.

### Play time in the dossier

- A game marked as a port carries two extra actions, which left room for two fact rows, and play time was the row dropped: its dossier showed none while the grid badge showed 37 hours. Mods gives up its row first now.

### Logs

- **Save logs for copying**, in System settings. Both logs are held open while the console runs, so copying them over MTP failed with "resource already in use" -- the two files worth asking for were the two that could not be read without rebooting first. This closes them and leaves copies nothing holds open.
- Every line in the daemon's log carried a 1970 date, and so did the names of its archived copies, which made them impossible to tell apart or to line up against the menu's log. The daemon was opening the application clock instead of the system one, so every read failed and the log fell back to counting from boot.

---

## Português

Tudo aqui saiu dos logs, fotos e um vídeo de um console. Um lançamento que congelava por meio minuto, ícones errados depois de recarregar o catálogo, um jogo sem nome e logs que não dava para copiar do cartão.

### Um lançamento que congelava por trinta segundos

- Escolher um jogo deixava a animação de lançamento parada no meio por cerca de trinta segundos antes de o console passar o controle, e voltar a um jogo suspenso demorava do mesmo jeito. A atualização de tempo jogado — adicionada na 2.5.0 para a ordenação por mais jogados — perguntava ao sistema sobre todos os títulos instalados, e cada resposta custa cerca de um quarto de segundo: 29 segundos num console com 117 jogos, medidos no próprio log dele. O menu espera o trabalho em segundo plano terminar antes de entregar o console ao jogo, então um lançamento durante esses segundos ficava esperando o resto do lote.
- Agora ele pergunta só sobre o que pode ter mudado: o título recém-jogado e os que ainda não têm valor registrado. Depois da primeira vez, é uma consulta em vez de cento e dezessete. O lote também pode ser interrompido quando um jogo está iniciando, então nem a primeira execução segura um lançamento.

### Ícones errados depois de "recarregar jogos e atalhos"

- A grade voltava com os tempos de jogo certos e as imagens erradas, e ficava assim até trocar a ordenação e voltar. O recarregamento substituía o modelo da grade pelo ordenado sem avisar o carregador de ícones, então cada ícone continuava resolvendo para o título que ocupava aquela posição antes. Só a ordem pessoal coincidia, por isso qualquer ordenação revelava o problema.

### Recarregar voltou a ser rápido

- "Recarregar jogos e atalhos" apagava todos os nomes e ícones em cache e lia tudo de novo dos títulos — cerca de um segundo cada, ou seja, uns seis minutos num console cheio, com a grade carregando o tempo todo. Para reconhecer um atalho novo, que é o uso normal. Agora ele busca só o que falta no catálogo, e a parte cara virou uma ação separada, **Reconstruir nomes e ícones**, que avisa quanto custa.

### Renomear um jogo

- **Renomear**, no painel do jogo. Alguns títulos não têm nome para informar: uma versão rebaixada pode não trazer nenhum, deixando a grade com o title id. O nome escolhido vale na grade, na legenda, na ordem A-Z, nas pastas e na linha única, e vira o termo de busca de capas quando o título não tem nome próprio — que é o que permite ao SteamGridDB encontrá-lo. Campo vazio restaura o original.

### Tempo jogado no painel

- Um jogo marcado como port ganha duas ações a mais, o que deixava espaço para duas linhas de fatos, e a descartada era o tempo jogado: o painel não mostrava nada enquanto a etiqueta na grade mostrava 37 horas. Agora "Mods" cede a vez primeiro.

### Logs

- **Salvar logs para cópia**, nas configurações de Sistema. Os dois logs ficam abertos enquanto o console roda, então copiá-los por MTP falhava com "resource already in use" — os dois arquivos que alguém pediria eram justamente os que não dava para ler sem reiniciar antes. A ação fecha os dois e deixa cópias que ninguém mantém abertas.
- Todas as linhas do log do daemon traziam data de 1970, e os nomes das cópias arquivadas também, o que tornava impossível distingui-las ou cruzá-las com o log do menu. O daemon abria o relógio de aplicativo em vez do de sistema, então toda leitura falhava e o log caía na contagem desde o boot.

---

# SwitchU 2.5.1

Fixes for a title stuck showing its id instead of its name, four settings that changed the wrong thing, and theme folders left behind by an interrupted install. The daemon also starts logging the console's memory pools around a game launch, which is groundwork rather than a change you will see.

## English

### A title showing its id instead of its name

- A game whose control data carried no usable name had the hex title id written into the metadata cache **as its name**. Nothing could tell that apart from a real name afterwards: the daemon stopped asking for the title, and the artwork lookup searched SteamGridDB for the id, which can never match. Reported on a Zelda downgraded to an older build, where reloading games and shortcuts only wrote the same string back.
- The placeholder is not written any more, and a cache already carrying one repairs itself on the next catalogue build -- nothing has to be deleted by hand.
- When the usual source answers without a name, the daemon now also tries the two other control-data sources before giving up. A downgraded title can get its name back this way.

### Settings

- **TV resolution** listed Auto, 720p, 1080p against the values the system stores as 0 Auto, 1 1080p, 2 720p, 3 480p, so choosing 720p set the console to 1080p and the other way round. The list follows the system's order now, and 480p can be chosen.
- **Screen burn-in reduction** wrote the stored auto-brightness flag -- the setting the toggle above it already owns -- instead of the burn-in one. It writes the right flag now.
- **Brightness** and **auto-brightness** were applied but never saved, so a restart brought the old value back.
- **Default profile** appeared twice in the list.
- **DNS** printed a fixed "Auto (DHCP)" and read nothing; it shows the servers the console is actually using, which matters if you set them by hand.
- **USB 3.0** says that the change only takes effect after a restart, instead of looking like it did nothing.
- **Region** is a read-only row now, rather than a selector that moved and changed nothing.
- **Console nickname** can be edited, with the menu's own keyboard.

### Themes

- A theme install cut short by a crash or a power cut left its staging folders behind, and one of them still holds a theme.json -- so it came back in the list as a duplicate of the theme it was installing, with the same id. Deleting either entry then removed both from the list and one folder from the card. Those folders are skipped in the list and swept once when the menu starts.

### Under the hood

- The daemon logs the Application, Applet, System and SystemUnsafe memory pools at four points around a launch, including the instant before a game gets a process. "Launching a game on a loaded console can be unstable" has never been measured, and this is what the measurement needs.

---

## Português

Correções para um jogo preso mostrando o id no lugar do nome, quatro configurações que alteravam a coisa errada e pastas de tema deixadas por uma instalação interrompida. O daemon também passa a registrar os pools de memória do console em torno do lançamento de um jogo, o que é preparação e não algo que você vê na tela.

### Um jogo mostrando o id no lugar do nome

- Um jogo cujos dados de controle não traziam nome utilizável tinha o id em hexadecimal gravado no cache de metadados **como se fosse o nome**. Depois disso nada conseguia distinguir um do outro: o daemon parava de consultar aquele título, e a busca de capas procurava no SteamGridDB pelo id, o que nunca encontra nada. Relatado num Zelda rebaixado para uma versão antiga, em que recarregar jogos e atalhos só regravava a mesma string.
- O valor falso não é mais gravado, e um cache que já tenha um se conserta sozinho na próxima reconstrução do catálogo — nada precisa ser apagado à mão.
- Quando a fonte habitual responde sem nome, o daemon agora tenta as outras duas fontes de dados de controle antes de desistir. Um título rebaixado pode recuperar o nome assim.

### Configurações

- **Resolução da TV** listava Auto, 720p, 1080p contra os valores que o sistema guarda como 0 Auto, 1 1080p, 2 720p, 3 480p, então escolher 720p colocava o console em 1080p e vice-versa. A lista agora segue a ordem do sistema, e dá para escolher 480p.
- **Redução de burn-in** gravava o flag de brilho automático — a configuração que o interruptor logo acima já controla — em vez do de burn-in. Agora grava o correto.
- **Brilho** e **brilho automático** eram aplicados mas nunca salvos, então o reinício trazia o valor antigo de volta.
- **Perfil padrão** aparecia duas vezes na lista.
- **DNS** mostrava um fixo "Auto (DHCP)" sem ler nada; agora mostra os servidores realmente em uso, o que importa para quem os define à mão.
- **USB 3.0** avisa que a mudança só vale após reiniciar, em vez de parecer que nada aconteceu.
- **Região** virou uma linha somente leitura, em vez de um seletor que se movia e não mudava nada.
- **Apelido do console** pode ser editado, pelo teclado do próprio menu.

### Temas

- Uma instalação de tema interrompida por travamento ou queda de energia deixava as pastas de trabalho para trás, e uma delas ainda tem um theme.json — então ela voltava na lista como uma cópia do tema que estava sendo instalado, com o mesmo id. Apagar qualquer uma das duas entradas tirava as duas da lista e só uma pasta do cartão. Essas pastas passam a ser ignoradas na lista e varridas quando o menu abre.

### Por baixo

- O daemon registra os pools de memória Application, Applet, System e SystemUnsafe em quatro pontos ao redor de um lançamento, incluindo o instante antes de o jogo ganhar um processo. "Abrir um jogo num console carregado pode ser instável" nunca foi medido, e é disso que a medição precisa.

---

# SwitchU 2.5.0

First release of the [robsonbaioco/SwitchU](https://github.com/robsonbaioco/SwitchU) fork, continuing from [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU) 2.4.3. Adds a most-played view to the home grid, with each game's hours on its icon.

## English

### Most played

- **R** now cycles a fourth view, **Most played**, after My order, A–Z and Recent. Games are ordered by the play time the console itself records, most played first; games never played go to the end, and ties keep your own arrangement.
- In this view every icon shows its hours in a small pill in the bottom-left corner. The other views stay clean.
- Play time is read from the system in a single batch, off the interface thread, whenever the menu opens in this view (including every return from a game), when you switch to it, and when a game is closed or suspended. The grid opens in the right order straight away from the last known values and re-sorts only if the fresh numbers change it.

### Play time everywhere else

- The game details panel and the Recent playtime widget now read play time the same way. The widget used a system call that libnx documents as available to games only, instead of the menu's own play data service.

### Updates and credits

- The Update tab and the manager now check this fork's releases. About names the fork's maintainer and credits ncarvalho99's fork alongside PoloNX's original.

### Build

- The homebrew (.nro) build links again: a stub for the self-uninstall request was missing outside the sysmodule build.
- CI installs `zstd`, and the SDL2 package falls back to an archived copy of the same file (same checksum) when its mirror is down.

---

## Português

Primeira versão do fork [robsonbaioco/SwitchU](https://github.com/robsonbaioco/SwitchU), a partir do [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU) 2.4.3. Adiciona a ordenação por mais jogados na grade inicial, com as horas de cada jogo no ícone.

### Mais jogados

- O **R** agora alterna uma quarta ordenação, **Mais jogados**, depois de Minha ordem, A–Z e Recentes. Os jogos são ordenados pelo tempo de jogo que o próprio console registra, do mais jogado para o menos; jogos nunca jogados vão para o fim e empates mantêm a sua arrumação.
- Nessa ordenação cada ícone mostra as horas jogadas numa pequena etiqueta no canto inferior esquerdo. As outras ordenações continuam limpas.
- O tempo de jogo é lido do sistema de uma só vez, fora da thread da interface, sempre que o menu abre nessa ordenação (inclusive a cada volta de um jogo), quando você muda para ela e quando um jogo é fechado ou suspenso. A grade já abre na ordem certa com os últimos valores conhecidos e só reordena se os números novos mudarem a ordem.

### Tempo de jogo nos outros lugares

- O painel de detalhes do jogo e o widget de tempo de jogo recente agora leem o tempo de jogo do mesmo jeito. O widget usava uma chamada do sistema que a libnx documenta como disponível só para jogos, em vez do serviço de dados de jogo usado pelo menu.

### Atualizações e créditos

- A aba Atualizar e o gerenciador agora consultam as releases deste fork. A tela Sobre mostra o mantenedor do fork e credita o fork do ncarvalho99 junto com o original do PoloNX.

### Build

- O build homebrew (.nro) volta a linkar: faltava um stub para o pedido de desinstalação fora do build de sysmodule.
- O CI instala o `zstd`, e o pacote do SDL2 usa uma cópia arquivada do mesmo arquivo (mesmo checksum) quando o mirror está fora do ar.

---

# SwitchU 2.4.3 (Hotfix)

Hotfix release addressing manual date and time modification failures and adding standalone public SNTP network time synchronization.

## English

Fix for manual date and time modification, non-blocking public SNTP pool time synchronization, and multi-thread toast safety.

### Date and time management

- Fixed manual date/time modification in SwitchU daemon: resolved Horizon OS permission denial (`0x274` / `Time::PermissionDenied`) by directly configuring `NetworkSystemClock` (`time:s` cmd 1) and `LocalSystemClock` (`time:a` cmd 4) instead of relying on stock automatic correction toggles.
- Added public SNTP time synchronization client supporting `pool.ntp.org` pools (`0.pool.ntp.org` through `3.pool.ntp.org`) and fallbacks (`time.google.com`, `time.cloudflare.com`). Enables reliable network time synchronization on consoles where stock Nintendo telemetry is blocked by 90DNS or Atmosphère hosts.
- Added a dedicated "Synchronize Clock Now" action button in the System settings tab.
- Toggling "Synchronize Clock via Internet" now triggers immediate background SNTP query with on-screen toast feedback.
- Implemented background worker thread via libnx native Horizon `Thread` API pinned to Core 2, avoiding runtime aborts and preserving 60 FPS UI performance.
- Hardened toast message presentation (`TabbedOverlayScreen`) with thread-safe mutual exclusion for background worker notifications.

---

## Português

Correção na alteração manual de data e hora, sincronização de horário via pools SNTP públicos e segurança de threads para notificações toast.

### Gerenciamento de data e hora

- Corrigida a alteração manual de data e hora no daemon do SwitchU: solucionado o erro de permissão do Horizon OS (`0x274` / `Time::PermissionDenied`) através do acesso direto via IPC ao `NetworkSystemClock` (`time:s` cmd 1) e `LocalSystemClock` (`time:a` cmd 4).
- Adicionado cliente SNTP para sincronização de horário através dos pools públicos do `pool.ntp.org` (`0.pool.ntp.org` a `3.pool.ntp.org`) e servidores de contingência (`time.google.com`, `time.cloudflare.com`). Permite sincronizar a hora pela rede mesmo em consoles com bloqueio de telemetria da Nintendo via 90DNS ou hosts do Atmosphère.
- Adicionado botão de ação "Sincronizar relógio agora" na aba de Sistema das configurações.
- Ativar a opção "Sincronizar relógio pela Internet" agora dispara sincronização imediata em segundo plano com feedback em toast.
- Implementada execução em segundo plano utilizando threads nativas do Horizon OS (`Thread` da libnx) fixadas no Core 2, eliminando falhas de runtime e mantendo a interface fluida a 60 FPS.
- Protegida a exibição de notificações toast (`TabbedOverlayScreen`) com exclusão mútua (`mutex`) para despacho seguro a partir de threads secundárias.

---

# SwitchU 2.4.2

## English

Dedicated self-uninstall tab, full filesystem purge, GPU liquid glass styling for progress dialogs and sliders, docked wake responsiveness fixes, and tutorial localization corrections.

### Self-uninstall and recovery

- Added a dedicated bottom-anchored Uninstall tab to the SwitchU overlay with localized guidance across all 8 supported languages.
- Implemented a complete and clean SD card purge on self-uninstall: removing the sysmodule (`0100000000001000`), executables, downloaded themes, and configurations before rebooting into stock Nintendo qlaunch.
- Updated confirmation and information dialogues in all languages with explicit notices that the console reboots twice to finalize the removal.

### Visual design and materials

- Upgraded the system `ProgressDialog` to use the GPU liquid glass rendering pipeline with real-time backdrop capture, blur, and refraction, matching the dossier interface styling.
- Restyled slider and progress bar tracks across settings and dialogs to have a glassy translucent background with fine outlines so only the active progress percentage displays colored accent.

### Tutorial and localization

- Corrected hardcoded tutorial title strings so the tutorial header properly localizes in all languages (e.g. "Tutorial do SwitchU" in Portuguese) instead of displaying the French fallback.

### Performance and stability

- Removed redundant sleep requests when unlocking the screen, fixing delayed wake responsiveness while docked.
- Ensured proper NS service initialization during home screen software deletion routines.

---

## Português

Aba dedicada de desinstalação, limpeza completa de arquivos, visual de vidro líquido (liquid glass) para caixas de progresso e controles deslizantes, correção na resposta ao despertar no dock e correções de localização do tutorial.

### Desinstalação e recuperação

- Adicionada uma aba dedicada de Desinstalação fixada na base do menu SwitchU, com instruções localizadas em todos os 8 idiomas suportados.
- Implementada a limpeza completa e segura do cartão SD ao desinstalar: removendo a sysmodule (`0100000000001000`), executáveis, temas baixados e configurações antes de reiniciar no qlaunch original da Nintendo.
- Atualizados os diálogos informativos e de confirmação com aviso explícito de que o console reiniciará duas vezes para concluir a remoção.

### Design visual e materiais

- Atualizada a janela de progresso (`ProgressDialog`) para utilizar a pipeline de vidro líquido na GPU com captura de fundo em tempo real, desfoque e refração, alinhando-se ao visual das fichas de detalhes (dossiê).
- Redesenhadas as trilhas de barras de progresso e controles deslizantes para apresentar fundo translúcido e bordas finas de vidro, destacando a cor de destaque apenas na porcentagem preenchida.

### Tutorial e localização

- Corrigido o título da página do tutorial para que seja traduzido corretamente em todos os idiomas (ex: "Tutorial do SwitchU" em português) em vez de exibir o texto em francês.

### Desempenho e estabilidade

- Removida a solicitação redundante de suspensão ao destravar a tela, corrigindo o atraso ao despertar com o console no dock.
- Garantida a inicialização correta do serviço NS durante a rotina de exclusão de softwares na tela inicial.

---

# SwitchU 2.4.1

## English

Custom search titles for game ports, modal focus and navigation fixes, bounded dossier layout, carousel rendering optimizations, and teardown stability.

### Game ports and search titles

- Edit and save custom search titles for game ports directly from the Software Information dossier, allowing accurate IGDB metadata matching for community ports with differing executable names.
- Custom game-port search titles are now saved in user configuration and preserved across restarts.
- Restructured the Software Information left rail so metadata facts dynamically fit within the glass panel when port action buttons are displayed.
- Normalized Android-port packaging suffixes in the metadata proxy before IGDB queries and cache key generation.

### Navigation and focus restoration

- Prioritize the active text-entry keyboard over parent modals, restoring d-pad navigation when entering search titles.
- Closing text entry or canceling the platform picker reliably restores controller focus to the parent dialog or details screen.

### Performance and stability

- Optimized carousel (`DynamicLine`) rendering in `IconGrid` by eliminating redundant linear scans and recycling scratch buffers.
- Hardened NS service teardown during NetConnect library applet handoffs.
- Synchronized platform picker availability tasks with generation tracking to prevent async race conditions.
- Added translations for newly introduced game port actions across all 8 supported languages.

<details>
<summary>Preview / Screenshots</summary>

![](./screenshots/31.jpg)
![](./screenshots/32.jpg)
![](./screenshots/33.jpg)
![](./screenshots/34.jpg)

</details>

## Português

Títulos de busca personalizados para ports de jogos, correções de foco e navegação em modais, layout contido na ficha de detalhes, otimizações no carrossel e maior estabilidade de encerramento.

### Ports de jogos e títulos de busca

- Edite e salve títulos de busca personalizados para ports diretamente da ficha de informações do software, permitindo correspondência precisa de metadados no IGDB para ports com nomes de executáveis diferentes.
- Os títulos de busca personalizados para ports são salvos nas configurações do usuário e mantidos entre reinicializações.
- Reestruturado o painel lateral da ficha de detalhes para que os fatos de metadados caibam dinamicamente dentro do painel de vidro quando os botões de ação de port estiverem visíveis.
- Normalizados os sufixos de ports Android no proxy de metadados antes de consultar o IGDB e salvar no cache.

### Navegação e restauração de foco

- O teclado virtual agora tem prioridade de foco sobre os diálogos pais, restaurando a navegação por direcional ao digitar títulos de busca.
- Fechar o teclado de texto ou cancelar o seletor de plataforma restaura o foco do controle para o diálogo pai ou tela de detalhes.

### Desempenho e estabilidade

- Otimizada a renderização do carrossel (`DynamicLine`) no `IconGrid`, eliminando buscas lineares redundantes e reutilizando buffers de desenho.
- Reforçado o encerramento do serviço NS durante a transição para o applet de conexão de rede (NetConnect).
- Tarefas de disponibilidade no seletor de plataforma sincronizadas com controle de geração para evitar condições de corrida.
- Adicionadas traduções para as novas ações de ports de jogos em todos os 8 idiomas suportados.

# SwitchU 2.4.0

## English

A new platform picker identifies game ports accurately, fetches only the metadata
that matters, and makes the information easier to read in every supported
language.

### Game ports and platform metadata

- Choose the original platform for a game port from a dedicated visual picker.
  SwitchU uses that choice to find the right metadata and cover artwork rather
  than treating every port as a Nintendo Switch release.
- Platform availability is checked with a fast cached request, so reopening the
  picker never lets an older network response replace current results.
- The platform-picker dossier now uses the same liquid-glass blur as the rest of
  the menu, improving contrast for dark platform artwork.
- Added a PC platform icon and corrected matching for platform metadata slugs.

### Language and service reliability

- Translated platform-picker and game-port controls across all bundled locales.
- Completed remaining Portuguese interface translations.
- Limited the metadata proxy's Gemini integration to the four confirmed
  free-tier models.

## Português

Um novo seletor de plataforma identifica corretamente os ports de jogos, busca
apenas os metadados relevantes e deixa as informações mais fáceis de ler em
todos os idiomas suportados.

### Ports de jogos e metadados de plataforma

- Escolha a plataforma original de um port de jogo em um seletor visual próprio.
  O SwitchU usa essa escolha para encontrar os metadados e a capa corretos, sem
  tratar todos os ports como lançamentos de Nintendo Switch.
- A disponibilidade da plataforma é verificada com uma consulta rápida em cache,
  então reabrir o seletor nunca deixa uma resposta de rede antiga substituir os
  resultados atuais.
- A ficha do seletor de plataforma agora usa o mesmo desfoque de vidro líquido
  do restante do menu, melhorando o contraste de artes de plataformas escuras.
- Adicionado um ícone de plataforma PC e corrigida a correspondência dos slugs
  de metadados de plataforma.

### Idioma e confiabilidade do serviço

- Traduzidos os controles do seletor de plataforma e dos ports de jogos em todos
  os idiomas incluídos.
- Concluídas as traduções restantes da interface em português.
- A integração Gemini do proxy de metadados foi limitada aos quatro modelos
  confirmados do plano gratuito.

# SwitchU 2.3.2

## English

Icons in the single-row view fill in on their own, and folders are one button in
both directions.

### The single-row view

- Icons no longer sit on their loading spinner until the selection reaches them.
  Switching into the view rebuilds the row while the artwork already in memory
  stays valid, so nothing needed fetching and nothing was fetched — but only the
  focused tile was reconnected to the picture it already had. Every tile is
  reconnected now.

### Folders

- **X** is the folder button both ways: on the home screen it files the focused
  title into a folder, and inside an open folder it takes the focused title out.
  Removing used to be **R**, which meant two buttons for one idea.
- The **Add to folder** row is gone from the options behind **+** and from the
  game dossier. Both halves of the job are the same press now, so the menu had
  nothing left to offer.
- **X** still closes a suspended title when one is selected, and the hint bar
  says which of the two it is.

## Português

Os ícones da visualização de linha única aparecem sozinhos, e pastas viraram um
botão só nos dois sentidos.

### Visualização de linha única

- Os ícones não ficam mais no símbolo de carregamento até a seleção chegar neles.
  Entrar na visualização reconstrói a linha enquanto as artes já em memória
  continuam válidas, então não havia nada a buscar e nada foi buscado — mas só o
  ícone em foco era reconectado à imagem que já tinha. Agora todos são.

### Pastas

- **X** é o botão de pasta nos dois sentidos: na tela inicial guarda o título em
  foco em uma pasta, e dentro de uma pasta aberta tira o título em foco dela.
  Remover era **R**, o que dava dois botões para a mesma ideia.
- A linha **Adicionar à pasta** saiu das opções do **+** e da ficha do jogo. As
  duas metades do trabalho são o mesmo toque agora, então o menu não tinha mais
  o que oferecer.
- **X** continua fechando um título suspenso quando há um selecionado, e a barra
  de dicas diz qual das duas coisas ele faz.

# SwitchU 2.3.1

## English

A hotfix over 2.3.0. Taking a game out of a folder is one button now, changing
SwitchU's language really does apply without a restart, and the README describes
what the launcher has become.

### Folders

- **R takes the focused title out of the open folder**, with no menu and no
  confirmation. It used to mean opening the options with **+**, choosing a row
  and confirming, after which the options stayed on screen over software that
  was no longer there.
- The row that did it is gone from the options and from the game dossier. Both
  now only offer **Add to folder**, which is the half that still needs a menu.
- R was free on that screen: sorting is not available inside a folder, so the
  button was advertised and did nothing. Its hint now says what it does.

### Language

- Changing **System > SwitchU Language** now updates the widget tiles and the
  SwitchU screen immediately. 2.3.0 claimed this and did not do it: the fix went
  into a copy of the handler that is compiled out, so the labels kept the old
  language until something else happened to rebuild the home screen.

### Repository

- The README lists everything the launcher actually has, including folders,
  widgets, the single-row view, the on-screen keyboard, artwork without an API
  key and the delete that also removes what a title left on the SD card. It had
  not been updated for several releases.
- A MAC address was visible in one of the 2.3.0 screenshots. It has been removed
  from the image and from this repository's history.

## Português

Uma correção sobre a 2.3.0. Tirar um jogo de uma pasta agora é um botão só,
trocar o idioma do SwitchU realmente vale sem reiniciar, e o README descreve o
que o launcher se tornou.

### Pastas

- **R tira o título em foco da pasta aberta**, sem menu e sem confirmação. Antes
  era abrir as opções no **+**, escolher uma linha e confirmar, e as opções
  continuavam na tela sobre um software que não estava mais ali.
- A linha que fazia isso saiu das opções e da ficha do jogo. As duas agora só
  oferecem **Adicionar à pasta**, que é a metade que ainda precisa de um menu.
- O R estava livre naquela tela: ordenar não funciona dentro de uma pasta, então
  o botão era anunciado e não fazia nada. A dica agora diz o que ele faz.

### Idioma

- Trocar **Sistema > Idioma do SwitchU** agora atualiza os widgets e a tela
  SwitchU na hora. A 2.3.0 prometia isso e não fazia: a correção foi parar numa
  cópia do handler que não é compilada, então os rótulos ficavam no idioma
  antigo até algo reconstruir a tela inicial por outro motivo.

### Repositório

- O README lista tudo o que o launcher tem de fato, incluindo pastas, widgets, a
  visualização de linha única, o teclado na tela, artes sem chave de API e a
  exclusão que também remove o que um título deixou no cartão SD. Ele estava
  desatualizado havia várias versões.
- Um endereço MAC aparecia em uma das capturas da 2.3.0. Ele foi removido da
  imagem e do histórico deste repositório.

# SwitchU 2.3.0

## English

This release rebases the fork onto [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.2.0. Folders, home widgets, the single-row view, the game dossier and the
SteamGridDB artwork scan all arrive from upstream, and the About screen now reads
**Based on SwitchU 1.2.0**. Most of the work here went into making those features
hold up on hardware, and a good part of it is repair rather than addition.

### From PoloNX 1.2.0

- **Folders** on the home screen, with their own page, name and colour.
- **Home widgets**: clock, battery, recently played and playtime, image pins and
  random screenshots, in 1x1 and 2x1 sizes.
- **A single-row view**, reached with Minus, showing one large icon with its
  neighbours either side.
- **The game dossier** on Plus, with artwork, mods, playtime and store details.
- **SteamGridDB artwork**, scanned for the whole library or chosen per title.
- **A controller test screen**, and the SwitchU Manager updater.

### What this fork does differently

- **The on-screen keyboard is our own.** The system keyboard cannot be called
  from a library applet: `swkbdShow()` never returns, and the console froze on
  the first rename. SwitchU draws its own keyboard instead, with accented
  characters, a symbols page and touch.
- **SteamGridDB works without your own API key.** Searches, heroes and grids go
  through the fork's own service. A personal key is still accepted and unlocks
  logos, which the service has no endpoint for.
- **The single-row view is a real carousel.** It wraps in both directions, skips
  empty slots, repeats while ZL, ZR or the d-pad is held, and shows the game's
  logo above the row. Sorting with R is switched off there: order in that view is
  the arrangement you built.
- **Folders hold homebrew as well as games**, can be renamed from their own
  header, and their tile draws up to nine member icons on clear glass, in a grid
  that follows how many are inside.
- **Deleting software removes it.** The upstream delete only asks the system to
  drop what it installed, which leaves a port copied onto the card untouched: one
  such title reported "deleted" and left 49 GB behind. SwitchU now also sweeps
  `atmosphere/contents`, the older `atmosphere/titles`, the SX OS layout and its
  own artwork caches, names the folders before you confirm, and shows a progress
  bar while it works.
- **Changing the language no longer needs a restart.** Widget labels and the
  update screen follow the setting immediately.

### Fixed since 1.2.0

- The home arrangement stopped rewriting itself. Placing a new entry looked for
  the first empty cell, which is the second half of a 2x1 tile, and the tile was
  then moved elsewhere and saved: creating one folder was enough to scatter every
  widget across the pages.
- Pressing R inside an open folder rebuilt the saved layout out of that folder's
  contents, clearing every home entry that was not in it. R is now ignored there.
- Restarting into the single-row view, or deleting a game while in it, left one
  icon alone with nothing either side and no way to move.
- The artwork backdrop was never constructed, so the hero, its gradient and the
  logo above the row had never once been drawn.
- The artwork prefetch queued eight neighbours against a two-entry cache and
  re-read them off the card indefinitely, starving the icons of both worker
  threads.
- The selection ring froze in place whenever an overlay left the menu's route
  behind, most visibly after opening the SwitchU screen.
- The battery, playtime and recently-played widgets showed nothing at all.
- The keyboard read as clear glass over the settings overlay, and the SteamGridDB
  key was masked while typing although it is stored in plain text.
- A folder kept titles that had been deleted, drawing a blank coloured square in
  their place.
- Long game names ran into the button hints along the bottom; the hints now wrap
  onto a second row instead.

### Carried over from before the rebase

- Everything in 2.2.0 is still here: the separate SwitchU language, Bluetooth
  pairing from the launcher, the recovery paths for launching and returning, and
  the Theme Shop that opens without a pause.

### Credit

PoloNX remains credited in the About screen. This fork keeps its own version
number, and the upstream release it descends from is shown beside it.

## Português

Esta versão rebaseia o fork sobre o [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.2.0. Pastas, widgets na tela inicial, a visualização de linha única, a ficha do
jogo e a busca de artes no SteamGridDB vêm todos do upstream, e a tela Sobre agora
mostra **Baseado no SwitchU 1.2.0**. A maior parte do trabalho aqui foi fazer
esses recursos se sustentarem no console, e boa parte dele é conserto, não adição.

### Vindo do PoloNX 1.2.0

- **Pastas** na tela inicial, com página, nome e cor próprios.
- **Widgets**: relógio, bateria, jogados recentemente e tempo de jogo, imagens
  fixadas e captura aleatória, nos tamanhos 1x1 e 2x1.
- **Uma visualização de linha única**, acessada com Menos, que mostra um ícone
  grande com os vizinhos dos dois lados.
- **A ficha do jogo** no Mais, com artes, mods, tempo de jogo e dados da loja.
- **Artes do SteamGridDB**, buscadas para a biblioteca inteira ou escolhidas
  título a título.
- **Uma tela de teste de controle** e o atualizador SwitchU Manager.

### O que este fork faz de diferente

- **O teclado na tela é nosso.** O teclado do sistema não pode ser chamado de um
  library applet: `swkbdShow()` nunca retorna, e o console travava ao renomear
  pela primeira vez. O SwitchU desenha o próprio teclado, com acentos, página de
  símbolos e toque.
- **O SteamGridDB funciona sem a sua própria chave de API.** Buscas, heroes e
  grids passam pelo serviço do próprio fork. Uma chave pessoal continua aceita e
  libera os logos, para os quais o serviço não tem endpoint.
- **A visualização de linha única é um carrossel de verdade.** Dá a volta nos dois
  sentidos, pula espaços vazios, repete enquanto ZL, ZR ou o direcional ficam
  pressionados, e mostra o logo do jogo acima da linha. Ordenar com R fica
  desligado ali: a ordem naquela visualização é o arranjo que você montou.
- **Pastas guardam homebrews além de jogos**, podem ser renomeadas pelo próprio
  cabeçalho, e o ladrilho desenha até nove ícones dos membros sobre vidro limpo,
  numa grade que acompanha quantos estão dentro.
- **Apagar um software apaga de verdade.** A exclusão do upstream só pede ao
  sistema que descarte o que ele instalou, o que deixa intacto um port copiado
  para o cartão: um título assim informou "apagado" e deixou 49 GB para trás. O
  SwitchU agora também varre `atmosphere/contents`, o antigo `atmosphere/titles`,
  o layout do SX OS e os próprios caches de arte, mostra as pastas antes de você
  confirmar e exibe uma barra de progresso enquanto trabalha.
- **Trocar o idioma não exige mais reiniciar.** Os rótulos dos widgets e a tela de
  atualização acompanham a mudança na hora.

### Corrigido desde a 1.2.0

- O arranjo da tela inicial parou de se reescrever sozinho. Colocar uma entrada
  nova procurava a primeira célula vazia, que é a segunda metade de um ladrilho
  2x1, e o ladrilho era então movido para outro lugar e salvo: criar uma pasta já
  bastava para espalhar todos os widgets pelas páginas.
- Pressionar R dentro de uma pasta aberta reconstruía o layout salvo a partir do
  conteúdo daquela pasta, apagando todas as entradas da tela inicial que não
  estavam nela. R agora é ignorado ali.
- Reiniciar na visualização de linha única, ou apagar um jogo estando nela,
  deixava um ícone sozinho, sem nada dos lados e sem como se mover.
- O fundo de arte nunca era construído, então o hero, seu degradê e o logo acima
  da linha nunca tinham sido desenhados uma única vez.
- A pré-carga de artes enfileirava oito vizinhos contra um cache de duas entradas
  e os relia do cartão indefinidamente, deixando os ícones sem as duas threads de
  trabalho.
- O anel de seleção congelava no lugar sempre que uma sobreposição deixava a rota
  do menu para trás, o que aparecia principalmente depois de abrir a tela SwitchU.
- Os widgets de bateria, tempo de jogo e jogados recentemente não mostravam nada.
- O teclado parecia vidro limpo sobre a tela de configurações, e a chave do
  SteamGridDB era ocultada durante a digitação embora fique salva em texto puro.
- Uma pasta mantinha títulos que já haviam sido apagados, desenhando um quadrado
  colorido em branco no lugar deles.
- Nomes de jogos longos invadiam as dicas de botões na parte de baixo; as dicas
  agora quebram para uma segunda linha.

### Mantido de antes do rebase

- Tudo da 2.2.0 continua aqui: o idioma próprio do SwitchU, o pareamento Bluetooth
  pelo launcher, os caminhos de recuperação ao iniciar e voltar de um jogo, e a
  Loja de Temas que abre sem pausa.

### Créditos

O PoloNX segue creditado na tela Sobre. Este fork mantém o próprio número de
versão, e a versão upstream da qual descende é mostrada ao lado dele.

# SwitchU 2.2.0

## English

SwitchU can now be set to its own language, separately from the console. Bluetooth
headphones pair and connect from the launcher for real, launching and returning are
steadier when something goes wrong, and the Theme Shop opens without the pause it
used to have.

### SwitchU Language

- **System > SwitchU Language** is now the first row of the System settings, and
  changing it switches the launcher's language while you watch. Press A to pick
  one; the choice is remembered. All eight languages the launcher ships with are
  in the list.
- **Console Language**, below it, now says it is read-only, which is what it always
  was. It reports what the Nintendo Switch itself is set to and is changed in the
  console's own System Settings, not here.

### Bluetooth audio

- Bluetooth headphones now pair and connect from the launcher. The Bluetooth screen
  used to change only the saved setting, so it could show Bluetooth as on while the
  console's radio was off and a scan would find nothing. It now turns the real radio
  on, keeps checking for devices while the scan runs, and leaves the results on
  screen.
- **Airplane Mode** now switches the Bluetooth radio off as well, instead of only
  recording that it should be off.

### Launching and returning

- A launch that fails now brings you back to the launcher instead of leaving a blank
  screen. Resuming a game you left suspended recovers the same way.
- Starting a game for the first time on a newly created account now creates that
  account's save data for it, instead of failing on an account that has never played
  the game.
- Closing a game from the launcher no longer holds up everything else while it waits.
  The console asks the game to exit, keeps running, and only forces it after the full
  grace period has passed.
- Pressing HOME while a game had its on-screen keyboard open no longer crashes the
  launcher on the way back.
- The launch animation now runs for 340 milliseconds instead of 1.45 seconds, and
  the launcher does its save-data checks and bookkeeping while it plays rather than
  after. How long the console itself then takes to bring a game up is unchanged.

### Themes

- Installing a still-image theme over an animated one now actually replaces the
  wallpaper. The new picture was being loaded without clearing the animation already
  in memory, so the old frames kept playing over it.

### Theme Shop

- Opening the Theme Shop again no longer pauses. It used to rebuild the whole screen
  every time, re-reading and decoding every installed theme's screenshot in the frame
  the shop appeared.
- Installed screenshots now load in the background. A card shows "Loading
  screenshot..." for a moment instead of the whole shop waiting on the picture.
- Browsing and downloading themes no longer risks the shop stalling while artwork
  reaches the graphics card. Uploads are batched and the queue is emptied before
  anything waits on it.
- Some of the opening is still the graphics work behind the frosted-glass panel, and
  that is not addressed here.

### Other changes

- Settings and the Theme Shop are built the first time you open them instead of at
  boot, so a session that never opens them never pays for them.
- Leaving the launcher for a game no longer waits on background work still
  finishing, which could catch the Gallery or the Theme Shop mid-task.

---

## Português

O SwitchU agora pode ficar em um idioma próprio, separado do console. Fones Bluetooth
pareiam e conectam de verdade pelo launcher, iniciar e voltar de um jogo se recuperam
melhor quando algo falha, e a Loja de Temas abre sem a pausa que tinha antes.

### Idioma do SwitchU

- **Sistema > Idioma do SwitchU** agora é a primeira linha das configurações de
  Sistema, e trocá-lo muda o idioma do launcher na hora. Pressione A para escolher;
  a escolha fica salva. Os oito idiomas que o launcher traz estão na lista.
- **Idioma do Console**, logo abaixo, agora diz que é somente leitura, que é o que
  sempre foi. Ele mostra como o Nintendo Switch está configurado e é alterado nas
  configurações do próprio console, não aqui.

### Áudio Bluetooth

- Fones Bluetooth agora pareiam e conectam pelo launcher. A tela de Bluetooth
  alterava apenas a configuração salva, então podia mostrar o Bluetooth ligado
  enquanto o rádio do console estava desligado e a busca não encontrava nada. Agora
  ela liga o rádio de verdade, consulta os dispositivos enquanto a busca acontece e
  mantém os resultados na tela.
- O **Modo Avião** agora desliga também o rádio Bluetooth, em vez de apenas registrar
  que ele deveria estar desligado.

### Iniciar e voltar

- Um jogo que falha ao iniciar agora devolve você ao launcher, em vez de deixar a
  tela em branco. Retomar um jogo deixado suspenso se recupera do mesmo jeito.
- Iniciar um jogo pela primeira vez em uma conta recém-criada agora cria o save
  daquela conta, em vez de falhar em uma conta que nunca jogou aquele título.
- Fechar um jogo pelo launcher não trava mais o resto enquanto espera. O console pede
  para o jogo sair, continua funcionando e só força a saída depois que todo o prazo
  de tolerância passa.
- Pressionar HOME com o teclado na tela de um jogo aberto não derruba mais o launcher
  na volta.
- A animação de abertura agora dura 340 milissegundos em vez de 1,45 segundo, e o
  launcher faz as verificações de save e o registro interno enquanto ela roda, em vez
  de depois. O tempo que o console leva para colocar o jogo no ar não muda.

### Temas

- Instalar um tema de imagem parada sobre um animado agora troca o papel de parede de
  verdade. A imagem nova era carregada sem limpar a animação que já estava na
  memória, então os quadros antigos continuavam rodando por cima.

### Loja de Temas

- Abrir a Loja de Temas de novo não trava mais. Ela reconstruía a tela inteira a cada
  abertura, relendo e decodificando a captura de cada tema instalado no quadro em que
  a loja aparecia.
- As capturas dos temas instalados agora carregam em segundo plano. O cartão mostra
  "Carregando captura..." por um instante, em vez de a loja inteira esperar pela
  imagem.
- Navegar e baixar temas não corre mais o risco de travar a loja enquanto as imagens
  chegam à placa de vídeo. Os envios são agrupados e a fila é esvaziada antes de
  qualquer espera.
- Parte da abertura ainda é o trabalho gráfico por trás do painel de vidro fosco, e
  isso não está resolvido aqui.

### Outras mudanças

- Configurações e Loja de Temas passam a ser montadas na primeira vez que você as
  abre, em vez de na inicialização, então uma sessão que nunca as abre não paga por
  elas.
- Sair do launcher para um jogo não espera mais por trabalho em segundo plano ainda
  em andamento, que podia pegar a Galeria ou a Loja de Temas no meio de uma tarefa.

# SwitchU 2.1.0

## English

The console now goes to sleep on its own again, and the lock screen from the
stock home menu is back with it. A daemon fault that left every power option
dead after a sleep was found and fixed along the way.

### Automatic sleep

- SwitchU now runs the idle countdown behind **Rest Mode > Automatic Sleep**.
  The setting was always there and always saved, but nothing acted on it, so a
  console left alone in the launcher simply never slept. It now follows the
  handheld or docked delay you chose and genuinely suspends: the screen goes
  off and the console draws almost nothing, exactly as it does from the stock
  home menu.
- Sleeping from **Rest Mode > Sleep** no longer disables the background
  service. Every power option, Sleep, Restart and Shutdown, kept working only
  until the first sleep of a session and then silently stopped responding.
  Waking the console also failed to reach the launcher for the same reason.
  Both are fixed.

### Lock screen

- Waking the console now shows a lock screen with the clock, in the shape the
  stock home menu uses. Press the same button three times to get back in, any
  face, shoulder, d-pad or stick button, or tap the screen three times when no
  controller is attached. A half-finished sequence forgets a press after a
  couple of seconds, so a console loose in a bag cannot let itself in.
- HOME unlocks immediately, since the console's own system layer has already
  answered for that press.
- There is nothing to configure. The lock screen is what greets you after the
  console sleeps, and it is not shown while you are using the launcher, where it
  would only keep the screen lit in front of a sleep that was already coming.

### Other changes

- The **UI Wireframe** developer toggle no longer appears in Settings. It drew
  debug outlines around every element and was never meant to be reachable.
- Game descriptions recover from a translation service outage instead of
  falling back to English on the first failure.

---

## Português

O console volta a entrar em descanso sozinho, e a tela de bloqueio do menu
original volta junto. No caminho, foi encontrada e corrigida uma falha do
serviço que deixava todas as opções de energia sem resposta depois de dormir.

### Descanso automático

- O SwitchU agora executa a contagem de inatividade de **Modo de Descanso >
  Suspensão automática**. A opção sempre existiu e sempre foi salva, mas nada
  agia sobre ela, então um console deixado parado no launcher simplesmente
  nunca dormia. Agora ele respeita o tempo escolhido para portátil ou base e
  suspende de verdade: a tela apaga e o console passa a consumir quase nada,
  exatamente como pelo menu original.
- Suspender por **Modo de Descanso > Suspender** não desliga mais o serviço em
  segundo plano. Todas as opções de energia, Suspender, Reiniciar e Desligar,
  funcionavam apenas até o primeiro descanso da sessão e depois paravam de
  responder em silêncio. Acordar o console também não chegava ao launcher pelo
  mesmo motivo. Os dois casos estão corrigidos.

### Tela de bloqueio

- Ao acordar, o console mostra uma tela de bloqueio com o relógio, no formato
  do menu original. Pressione o mesmo botão três vezes para voltar, qualquer
  botão frontal, gatilho, direcional ou clique de analógico, ou toque a tela
  três vezes quando não houver controle conectado. Uma sequência pela metade
  esquece um toque depois de alguns segundos, então um console solto na mochila
  não consegue se desbloquear sozinho.
- HOME desbloqueia na hora, porque o próprio sistema do console já respondeu
  por esse toque.
- Não há nada para configurar. A tela de bloqueio é o que recebe você depois
  que o console dorme, e não aparece enquanto você está usando o launcher, onde
  só manteria a tela acesa na frente de um descanso que já estava chegando.

### Outras mudanças

- O ajuste de desenvolvedor **UI Wireframe** não aparece mais nas Configurações.
  Ele desenhava contornos de depuração em volta de cada elemento e nunca deveria
  estar acessível.
- As descrições dos jogos se recuperam de uma indisponibilidade do serviço de
  tradução em vez de cair para o inglês na primeira falha.

# SwitchU 2.0.1

## English

Thirteenth release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

It asks the console for more memory to allow larger animated themes to fit, and
shrinks all themes in the catalogue to half their memory footprint.

### Memory allocation and performance

- The launcher now requests up to 416 MB of application heap before safely
  falling back. On tested consoles this raised the image budget to 296 MB,
  giving larger animated themes substantially more room when memory is
  available.
- Migrated the entire theme catalogue from the BC7 to the BC1 (DXT1) format.
  This cuts the GPU memory footprint by 50% (from 456 KB to 232 KB per frame)
  and significantly reduces package size. User testing found no visible quality
  loss in the tested themes. Playback can still be sampled for sequences above
  the 320-frame safety cap, or reduced gracefully when an applet has less free
  memory after returning from suspended software.
- Fixed a deko3d safety failure: if a GPU image-memory allocation is refused,
  SwitchU now leaves that image unloaded instead of using an invalid memory
  block and triggering a fatal `svcBreak` when returning from an applet.
- **Note**: For the memory and storage savings to take effect, animated themes
  already installed on your console must be deleted and downloaded again.

### Server deployment

- Replaced the deployment scripts to safely publish themes to standard Ubuntu
  hosts, preserving the immutable hash-based hardlink structure needed by the
  updater.
- Hardened catalogue deployment with the same lock used by ingestion, unique
  same-filesystem staging, archive/package validation, atomic alias replacement,
  and rollback if reindexing fails.

---

## Português

Décima terceira versão da linha [ncarvalho99](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

O launcher passa a pedir mais memória ao console para dar espaço a temas
animados maiores, e todos os temas do catálogo encolheram pela metade.

### Alocação de memória e performance

- O launcher agora pede até 416 MB de *heap* da aplicação antes de usar um
  recuo seguro. Nos consoles testados, isso elevou o orçamento para imagens a
  296 MB, dando bem mais espaço a temas animados maiores quando há memória.
- Todo o catálogo de temas foi migrado do formato BC7 para o BC1 (DXT1). Essa
  mudança corta o consumo de memória da GPU pela metade (de 456 KB para 232 KB
  por quadro) e reduz significativamente o tamanho dos pacotes. Nos temas
  testados, não houve perda visual perceptível. Sequências acima do limite de
  segurança de 320 quadros ainda podem ser amostradas, e pouca memória livre ao
  voltar de um software suspenso pode reduzir a reprodução de forma segura.
- Corrigida uma falha de segurança do deko3d: se uma alocação de memória de
  imagem da GPU for recusada, o SwitchU deixa essa imagem descarregada em vez
  de usar um bloco inválido e provocar `svcBreak` fatal ao voltar de um applet.
- **Nota**: Para que a economia de memória e espaço surta efeito, temas animados
  já instalados no seu console precisam ser apagados e baixados novamente.

### Deploy de servidor

- O script de deploy do servidor foi reescrito para publicar os temas com
  segurança em instâncias Ubuntu normais, respeitando a estrutura de *hardlinks*
  imutáveis exigida pelo atualizador no console.
- O deploy do catálogo foi reforçado com o mesmo bloqueio da ingestão, área
  temporária única no mesmo sistema de arquivos, validação do lote/pacotes,
  troca atômica dos aliases e restauração caso a reindexação falhe.

---

# SwitchU 2.0.0

## English

First release numbered by this fork, based on
[PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0. It follows
1.1.0+fork.11 and is the twelfth release of the
[ncarvalho99](https://github.com/ncarvalho99/SwitchU) line.

### The version number changed, and why

- The previous eleven releases were numbered `1.1.0+fork.N`. That kept the
  upstream version visible, but it put the number that actually changes into
  semver's build metadata -- the one field the specification says to **ignore**
  when comparing versions. Formally, `1.1.0+fork.11` and `1.1.0+fork.2` were the
  same version, and the console only told them apart because the updater's
  comparator was written to read that field. A version has to be unambiguous in
  exactly one place above all others: the code deciding whether to install an
  update.
- Releases are numbered `2.0.0` onwards, as plain semver. Nothing about the
  install changes, and a console on `1.1.0+fork.11` sees this as newer and
  updates normally.
- What this is built from did not go anywhere: Settings, About still shows
  **Based on: SwitchU 1.1.0**, on its own line, which is where it belongs. The
  fork adds to PoloNX's work rather than replacing it.
- The eleven old tags stay. Deleting them would erase the history that got here.

### Themes you already have

- The Animated Themes tab marks the themes already on the console with an
  **Installed** chip, so it takes no opening to tell.
- Opening one offers **Apply** and **Remove** instead of offering to download it
  again -- the same pair the Installed tab shows, acting on the theme the
  download became. Asked for by a player who had no way to remove a theme
  without walking back to the other tab to find it.

### Documentation

- The README describes the launcher as it is. Its TODO list held three items
  that had all shipped -- the panel on **+**, the animated background and the
  SteamGridDB integration -- and its table of contents linked to a Features
  section that did not exist.

---

## Português

Primeira versão numerada por esta fork, baseada no
[PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0. Sucede a
1.1.0+fork.11 e é a décima segunda versão da linha
[ncarvalho99](https://github.com/ncarvalho99/SwitchU).

### O número de versão mudou, e por quê

- As onze versões anteriores eram numeradas `1.1.0+fork.N`. Isso mantinha a
  versão de origem visível, mas colocava o número que de fato muda dentro do
  *build metadata* do semver — justamente o campo que a especificação manda
  **ignorar** ao comparar versões. Formalmente, `1.1.0+fork.11` e
  `1.1.0+fork.2` eram a mesma versão, e o console só as distinguia porque o
  comparador do atualizador foi escrito para ler esse campo. Uma versão precisa
  ser inequívoca num lugar acima de todos: o código que decide se instala uma
  atualização.
- As versões passam a ser numeradas de `2.0.0` em diante, em semver simples.
  Nada muda na instalação, e um console na `1.1.0+fork.11` enxerga esta como
  mais nova e atualiza normalmente.
- De onde isto foi feito não sumiu: Configurações, Sobre continua mostrando
  **Baseado em: SwitchU 1.1.0**, em linha própria, que é onde isso pertence. A
  fork soma ao trabalho do PoloNX em vez de substituí-lo.
- As onze tags antigas ficam. Apagá-las apagaria a história que chegou até aqui.

### Temas que você já tem

- A aba de Temas Animados marca com **Instalado** os temas que já estão no
  console, para não ser preciso abrir cada um só para descobrir.
- Abrir um deles oferece **Aplicar** e **Remover** em vez de oferecer baixar de
  novo — o mesmo par da aba de instalados, agindo sobre o tema em que o download
  se transformou. Pedido por um usuário que não tinha como remover um tema sem
  voltar até a outra aba para procurá-lo.

### Documentação

- O README passou a descrever o launcher como ele é. A lista de TODO tinha três
  itens todos já entregues — o painel no **+**, o fundo animado e a integração
  com o SteamGridDB — e o índice apontava para uma seção de recursos que não
  existia.

---

# SwitchU 1.1.0+fork.11

## English

Eleventh release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Deleting a theme now frees the space, a shortcut stops wearing the icon of the
app it replaced, and nothing writes to the card behind a running game.

### Deleting a theme actually deletes it

- Removing a live wallpaper took it out of the Installed list and left every
  file on the card. The space never came back, and themes accumulated silently.
- The delete used std::filesystem::remove_all and threw the error away.
  remove_all does not work against the console's device paths, so the call
  failed and the theme left the list anyway -- from the outside a failure and a
  success looked the same.
- The result is checked now, a delete that fails says which path stopped it, and
  one that works commits the card so the space is really gone.
- Removing a mod used the same call and had the same fault waiting. It is fixed
  with it.
- Themes already left behind stay on the card. They have to be deleted once by
  hand; the fix applies from here on.

### Shortcuts

- A shortcut deleted and created again for another app kept the old name and
  icon. Names and icons are cached per title, and a forwarder shortcut reuses
  its title when it is recreated, so the cache looked current when it was not.
- Titles that appear or disappear now lose what was cached for them, so a
  shortcut made while the console is on shows its own icon without a reboot.
- Nothing automatic can notice a title reused while the console was off, so
  Options gains **Reload games and shortcuts**: it clears the cache and reads
  the installed titles again. The player is the one who can see the wrong icon.

### Nothing writes to the card behind a game

- The background worker that caches names and icons kept running while a game
  was in the foreground: an IPC call per title and two files written to the card,
  underneath a game whose own content the card is also serving. The catalogue
  rebuild already stood aside for this and the worker did not.
- It waits now, and resumes when the menu is back. Whether this was behind the
  crashes reported while playing is not established -- it is worth not doing
  either way.

### Release notes on the console

- The Update tab showed each note cut off mid-sentence. A changelog bullet wraps
  over several lines and only the first begins with the dash; everything after
  the opening clause was dropped. The whole item is kept now.

---

## Português

Décima primeira versão da fork [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Apagar um tema passa a liberar o espaço, um atalho deixa de vestir o ícone do
aplicativo que substituiu, e nada mais grava no cartão por trás de um jogo.

### Apagar um tema apaga de verdade

- Remover um live wallpaper tirava da lista de instalados e deixava todos os
  arquivos no cartão. O espaço nunca voltava, e os temas se acumulavam em
  silêncio.
- A exclusão usava `std::filesystem::remove_all` e jogava o erro fora. O
  `remove_all` não funciona contra os caminhos de dispositivo do console, então
  a chamada falhava e o tema saía da lista do mesmo jeito — de fora, falha e
  sucesso pareciam iguais.
- O resultado passou a ser conferido, uma exclusão que falha diz em que caminho
  parou, e uma que dá certo confirma no cartão, para o espaço ir embora mesmo.
- Remover um mod usava a mesma chamada e tinha o mesmo defeito esperando. Foi
  corrigido junto.
- Os temas que já ficaram para trás continuam no cartão. Precisam ser apagados
  à mão uma vez; a correção vale daqui em diante.

### Atalhos

- Um atalho apagado e criado de novo para outro aplicativo mantinha o nome e o
  ícone antigos. Nomes e ícones ficam em cache por título, e um atalho forwarder
  reaproveita o seu título ao ser recriado, então o cache parecia atual sem
  estar.
- Títulos que aparecem ou somem passam a perder o que estava em cache, então um
  atalho criado com o console ligado mostra o próprio ícone sem reiniciar.
- Nada automático consegue perceber um título reaproveitado enquanto o console
  estava desligado, então Opções ganhou **Recarregar jogos e atalhos**: limpa o
  cache e relê os títulos instalados. Quem enxerga o ícone errado é a pessoa.

### Nada grava no cartão por trás de um jogo

- O trabalhador em segundo plano que guarda nomes e ícones continuava rodando
  com um jogo em primeiro plano: uma chamada de IPC por título e dois arquivos
  gravados no cartão, por baixo de um jogo cujo próprio conteúdo o cartão também
  serve. A reconstrução do catálogo já se abstinha disso e ele não.
- Agora ele espera, e volta quando o menu está de volta. Se isso estava por trás
  das quedas relatadas durante o jogo não está estabelecido — não fazer isso
  vale de qualquer forma.

### Notas de versão no console

- A aba Atualização mostrava cada nota cortada no meio da frase. Um item do
  changelog quebra em várias linhas e só a primeira começa com o traço; tudo
  depois da cláusula inicial era descartado. Agora o item inteiro é mantido.

---

# SwitchU 1.1.0+fork.10

## English

Tenth release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Moving across the grid no longer stalls, the theme shop says what everything
costs, and an update that has been downloaded stops asking to be downloaded.

### Moving the cursor no longer stalls

- Landing on a game with custom artwork froze the menu for about half a second,
  every time. The cover was read off the card, decoded and uploaded inside the
  frame being drawn -- a megabyte or more of card, and tens of milliseconds of
  JPEG, with the launcher waiting for all of it.
- Reading and decoding now happen on a worker thread and only the upload is left
  in the frame, which is microseconds. The image arrives a few frames later
  rather than instantly, and the grid stays at full speed while it does.
- Moving quickly across the grid abandons requests instead of queueing them:
  only the cover you stop on is ever shown.

### What the themes cost

- The Installed tab counts what the themes on the console occupy, both as a
  total at the top and on each theme's own card. Built-in themes are not
  counted -- they ship inside the launcher and take nothing from the card.
- Those measurements are taken on a worker as well. A theme is hundreds of
  frames on the card, and adding that up during a frame is the same stall the
  artwork had.
- On a theme's detail screen the installed size gets its own line. Sharing one
  line with the download size ran past the column and the ellipsis ate the half
  that matters when deciding whether a theme fits.

### Updates

- An update that has been downloaded no longer offers to download itself again.
  Once the package is staged, checking, the automatic offer and the install row
  are all held back until the restart that applies it. The pending state is read
  from the card rather than remembered, because the menu restarts every time a
  game closes and a forgotten flag was how the loop started.
- The Update tab offers **Restart now** while that restart is pending, so
  nobody has to leave the screen that asked for it.

### Smaller things

- Pressing HOME with the cursor on a sidebar button left it there, while the
  name at the bottom of the screen showed the game -- two things pointing at
  each other's answer. The selector now returns to the grid.
- L and R turn the page in all three theme tabs. Reaching the previous and next
  buttons meant walking down the whole grid, and in a catalogue of dozens of
  themes turning the page is the most repeated thing on that screen.

### Notes

- An earlier package of this release was withdrawn. Applying an update writes
  527 files and about 43 MB, and none of it was committed to the card -- so a
  console carried that much outstanding metadata through the session that
  followed, and the next reboot could bring hekate up unable to find nyx. The
  reboot itself was never at fault; the write before it was. Both the extraction
  and the removal of the archive now commit.
- Because the update is applied by the version already installed, that fix takes
  effect from the update **after** this one. Installing this package from a PC
  avoids the risk entirely.

---

## Português

Décima versão da fork [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Andar pela grade não trava mais, a loja de temas diz quanto tudo custa, e uma
atualização já baixada para de pedir para ser baixada.

### Passar o cursor não trava mais

- Parar num jogo com capa personalizada congelava o menu por cerca de meio
  segundo, toda vez. A capa era lida do cartão, decodificada e enviada à GPU
  dentro do quadro que estava sendo desenhado — um megabyte ou mais de cartão e
  dezenas de milissegundos de JPEG, com o launcher esperando por tudo isso.
- Ler e decodificar passaram para uma thread de trabalho e no quadro sobrou só a
  subida para a GPU, que é questão de microssegundos. A imagem aparece alguns
  quadros depois em vez de na hora, e a grade continua fluida enquanto isso.
- Andar rápido pela grade abandona os pedidos em vez de enfileirá-los: só a capa
  onde você para chega a ser mostrada.

### Quanto os temas custam

- A aba Instalados conta o que os temas ocupam no console, tanto no total, no
  topo, quanto no cartão de cada tema. Os embutidos não entram: vêm dentro do
  launcher e não tomam nada do cartão.
- Essas medições também acontecem numa thread de trabalho. Um tema é centenas de
  quadros no cartão, e somar isso durante o quadro é a mesma travada da capa.
- Na tela de detalhe do tema, o tamanho instalado ganhou linha própria. Dividir
  uma linha com o tamanho do download passava da coluna, e as reticências comiam
  justamente a metade que importa para decidir se o tema cabe.

### Atualizações

- Uma atualização já baixada não se oferece mais para ser baixada de novo. Com o
  pacote pronto no cartão, a verificação, o oferecimento automático e a linha de
  instalar ficam retidos até o reinício que a aplica. Esse estado é lido do
  cartão, e não guardado em memória, porque o menu reinicia toda vez que um jogo
  é fechado — e uma marca esquecida foi como o laço começou.
- A aba Atualização oferece **Reiniciar agora** enquanto esse reinício está
  pendente, para ninguém precisar sair da tela que o pediu.

### Coisas menores

- Apertar HOME com o cursor num botão da barra lateral o deixava lá, enquanto o
  nome no rodapé da tela mostrava o jogo — dois lugares apontando para a
  resposta um do outro. O seletor volta para a grade.
- L e R viram a página nas três abas de temas. Chegar aos botões de anterior e
  próxima significava descer a grade inteira, e num catálogo de dezenas de temas
  virar página é o gesto mais repetido daquela tela.

### Notas

- Um pacote anterior desta versão foi retirado. Aplicar uma atualização grava
  527 arquivos e cerca de 43 MB, e nada disso era confirmado no cartão — então o
  console carregava toda essa metadata pendente pela sessão seguinte, e o
  próximo reinício podia trazer o hekate sem encontrar o nyx. O reinício nunca
  foi o culpado; a gravação anterior a ele é que era. A extração e a remoção do
  pacote passaram a confirmar.
- Como a atualização é aplicada pela versão já instalada, essa correção só passa
  a valer da atualização **seguinte** a esta. Instalar este pacote pelo PC evita
  o risco por completo.

---

# SwitchU 1.1.0+fork.9

## English

Ninth release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Changing theme could end the launcher. It no longer can, and the theme shop now
says what a theme costs before you take it.

### Changing theme could kill the launcher

- Switching between the default dark and light themes could fill the screen with
  colour noise and drop the console back to a relaunch. Reported by a player who
  hit it every time.
- A texture handed its descriptor slot and its memory back the instant it was
  replaced, without waiting for the GPU. The slot returned to the free list, the
  next texture claimed it, and the frame already in flight sampled an image whose
  memory was gone. Changing theme re-primes every installed preview while the
  frame is being drawn, which is why that screen was the one that died.
- Both figures were checked against the reporter's card first: his theme files
  were intact and the right size. Nothing about the crash was local to him except
  the timing.
- Image dimensions are now also refused before they reach the graphics driver,
  which answers a layout it cannot compute by killing the process rather than
  returning an error.

### What a theme costs

- Each animated theme shows its download size at the end of the author's line.
- The top of the catalogue tab summarises the whole repository: how many themes
  it holds, how much they are to download, and how much they occupy once
  unpacked. The two are far apart -- the frames compress hard -- and the number
  that matters when a card is filling up is the second one.
- Both figures also appear on a theme's detail screen, where the decision to
  install is actually made.
- The totals are counted from the catalogue as it is read, so a theme published
  later is included without anything being edited by hand.

### Smaller things

- The tutorial's background gets the same gentle blur the menu uses by default.
  It was the one screen in the launcher rendering its background at full
  sharpness behind the text panel, and it is the first screen anyone sees.
  Suggested by a player who noticed exactly that.
- Settings are written beside the configuration file and swapped in, rather than
  over it. A launcher that dies mid-write used to leave a truncated file that
  failed to parse at the next boot, resetting every preference to its default;
  the previous copy is now kept and read if the current one cannot be.

---

## Português

Nona versão da fork [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Trocar de tema podia encerrar o launcher. Não pode mais, e a loja de temas passa
a dizer quanto um tema custa antes de você levá-lo.

### Trocar de tema podia matar o launcher

- Alternar entre os temas padrão escuro e claro podia encher a tela de ruído
  colorido e devolver o console a um relançamento. Relatado por um usuário que
  reproduzia sempre.
- Uma textura devolvia o slot de descritor e a memória no instante em que era
  substituída, sem esperar a GPU. O slot voltava para a lista livre, a textura
  seguinte o tomava, e o quadro já entregue à GPU lia uma imagem cuja memória
  havia sumido. Trocar de tema reprepara todas as prévias instaladas durante o
  desenho do quadro, e é por isso que era justamente aquela tela que morria.
- Os dois números foram conferidos antes no cartão de quem relatou: os arquivos
  de tema dele estavam íntegros e no tamanho certo. Nada no crash era particular
  a ele além do tempo.
- As dimensões de imagem passam também a ser recusadas antes de chegar ao driver
  gráfico, que responde a um layout impossível encerrando o processo em vez de
  devolver erro.

### Quanto custa um tema

- Cada tema animado mostra o tamanho do download no fim da linha do autor.
- O topo da aba do catálogo resume o repositório inteiro: quantos temas tem,
  quanto é para baixar e quanto ocupa depois de descompactado. Os dois números
  ficam longe um do outro — os quadros comprimem muito — e o que importa quando
  o cartão está enchendo é o segundo.
- Os dois aparecem também na tela de detalhe do tema, que é onde a decisão de
  instalar é de fato tomada.
- Os totais são somados do catálogo conforme ele é lido, então um tema publicado
  depois entra sozinho, sem nada para editar à mão.

### Coisas menores

- O fundo do tutorial recebe o mesmo desfoque suave que o menu usa por padrão.
  Era a única tela do launcher desenhando o fundo em nitidez total atrás do
  painel de texto, e é a primeira tela que qualquer pessoa vê. Sugerido por um
  usuário que notou exatamente isso.
- As configurações são gravadas ao lado do arquivo e trocadas no final, em vez de
  por cima dele. Um launcher que morresse no meio da gravação deixava um arquivo
  truncado que falhava na leitura do boot seguinte, zerando todas as preferências;
  agora a cópia anterior é guardada e lida quando a atual não puder ser.

---

# SwitchU 1.1.0+fork.8

## English

Eighth release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

The launcher can now update itself, and two ways of losing the menu are gone.

### Updating from the launcher

- SwitchU has an **Update** tab, below Options. It shows the installed version,
  what the last check found, and what changed -- the notes for the installed
  build ship with it, so the tab answers before it has spoken to anyone.
- The launcher checks GitHub for a newer release once a day, and there is a
  button to check immediately, both in the Update tab and under Settings, About.
  A check you asked for always answers, including when nothing changed; the
  daily one stays quiet unless there is news.
- Accepting an update downloads it, checks it against the size the release
  published, inspects every path it carries and asks you to restart. The files
  are put in place by the daemon at the next boot, before the menu exists,
  because a running menu cannot replace the font and binaries it is holding
  open. **That first boot takes around half a minute longer than usual** while
  466 files are unpacked; it is a one-time cost per update.
- Nothing is overwritten in place. Each file is written beside its destination
  and swapped in at the end, so a file that cannot be replaced is left exactly
  as it was rather than destroyed. An update that fails is retried at the next
  two boots and then abandoned, so it can never keep the console from starting.
- Release notes scroll with up and down, so long changelogs are read rather than
  truncated.

### Two ways the menu could be lost

- Moving the cursor across a game with custom artwork could end the menu and
  send you back to a relaunch. Its background texture was freed while the frame
  still being drawn was reading it, and the focus path does that on every step
  across the grid.
- Applying a background left the launcher stuck on the game icon, escapable only
  with HOME. The user picker had taken the buttons while being drawn behind the
  dossier, so the grid sat under a menu that was never visible.

### Notes

- An earlier build of this release was withdrawn: its installer reused the theme
  package extractor, which accepts media and text and would have refused 392 of
  the 466 files a launcher build contains, starting with the menu binary itself.
  The extractor now takes an explicit policy, and an update must additionally
  prove that every path it carries stays inside `atmosphere/` and `switch/` --
  it is unpacked at the root of a card that also holds the bootloader.

---

## Português

Oitava versão da fork [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

O launcher passa a se atualizar sozinho, e dois jeitos de perder o menu deixaram
de existir.

### Atualizar pelo launcher

- O SwitchU ganhou a aba **Atualização**, abaixo de Opções. Ela mostra a versão
  instalada, o que a última verificação encontrou e o que mudou — as notas da
  versão instalada vêm junto com o build, então a aba responde antes mesmo de
  falar com alguém.
- O launcher consulta o GitHub uma vez por dia, e há um botão para verificar na
  hora, tanto na aba quanto em Configurações, Sobre. Uma verificação que você
  pede sempre responde, inclusive quando nada mudou; a diária fica calada a menos
  que haja novidade.
- Aceitar a atualização baixa o pacote, confere com o tamanho que a release
  publicou, inspeciona todos os caminhos que ele carrega e pede o reinício. Os
  arquivos são postos no lugar pelo daemon no boot seguinte, antes de o menu
  existir, porque um menu em execução não consegue substituir a fonte e os
  binários que mantém abertos. **Esse primeiro boot demora cerca de meio minuto
  a mais** enquanto 466 arquivos são descompactados; é um custo único por
  atualização.
- Nada é sobrescrito no lugar. Cada arquivo é gravado ao lado do destino e
  trocado no final, então um arquivo que não puder ser substituído fica
  exatamente como estava, em vez de ser destruído. Uma atualização que falhe é
  tentada nos dois boots seguintes e então abandonada, de modo que nunca pode
  impedir o console de iniciar.
- As notas de versão rolam com cima e baixo, então um changelog longo é lido, e
  não cortado.

### Dois jeitos de perder o menu

- Passar o cursor sobre um jogo com arte personalizada podia encerrar o menu e
  devolver você a um relançamento. A textura do fundo era liberada enquanto o
  quadro ainda em desenho a estava lendo, e o caminho do foco faz isso a cada
  passo pela grade.
- Aplicar um fundo deixava o launcher preso no ícone do jogo, com saída apenas
  pelo botão HOME. O seletor de usuário havia tomado os botões enquanto era
  desenhado atrás do dossiê, então a grade ficava sob um menu que nunca aparecia.

### Notas

- Uma versão anterior desta release foi retirada: o instalador reaproveitava o
  extrator de pacotes de tema, que aceita mídia e texto e teria recusado 392 dos
  466 arquivos de um build do launcher, a começar pelo binário do próprio menu.
  O extrator passou a receber uma política explícita, e uma atualização precisa
  ainda provar que todo caminho que carrega fica dentro de `atmosphere/` e
  `switch/` — ela é aberta na raiz de um cartão que também guarda o bootloader.

---

# SwitchU 1.1.0+fork.7

## English

Seventh release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

A maintenance release. Everything here came from playing fork.6 on real hardware
and fixing what got in the way.

### Game dossier

- Games whose entry has no story text no longer fail to open. The dossier read a
  null field as if it were text, which threw and blanked the whole screen, so a
  title without a recorded story showed only *Online details are unavailable*.
  Diablo III: Eternal Collection and Mario Kart 8 Deluxe were the reported cases.
- Deleting software asks for confirmation again. The dialog was being created
  behind the dossier: it took the buttons, so the on-screen hints changed, but no
  card was ever drawn and the delete looked like it was waiting on nothing.
- When online details really are unavailable, pressing **A** retries instead of
  leaving the screen stuck until it is closed and reopened.
- Ports and homebrew no longer load for ever. A search that finished without
  finding the title fell through to the loading message, so a port sat on
  *Loading game details* although the service had already answered.
- **+** on homebrew, forwarders and emulator ports now offers only the action
  that applies to them, removal, instead of a dossier of empty fields. They have
  no catalogue entry, no store version, no mods and no cover art, so nothing is
  requested from the service for them either.
- Synopses stay in the console language. A translation that failed because the
  daily quota was spent used to be stored for 30 days, so the game stayed in
  English long after the quota recovered; it is now retried within the hour.
  Regional variants such as es-MX and pt-PT resolve to their base language
  instead of being treated as having no translator at all.

### Grid and controls

- **R** now advances the sort order when it is released, and only on a short tap.
  Holding **R** over a game is how the homebrew override reaches Sphaira, and the
  grid used to reorder itself under the player's hand during that hold.
- New installations start with menu music at 15%, sound effects at 25% and a
  light 5% background blur, the levels people settled on after using the menu on
  hardware. Grid columns and rows are unchanged.

### Theme catalogue

- The five wallpapers added in fork.6 animate on the site again. Their preview
  choice lived in a file the catalogue generator rewrites, so it was silently
  reverted; the generator itself now prefers a browser-playable clip.
- The catalogue site was rebuilt: larger artwork, search by name or author,
  filters for animated, soundtrack and unlicensed themes, and a loop meter that
  tracks each preview's real position. Turning previews off no longer blanks the
  page, which a missing variable had been doing since the control was added.

### Infrastructure

- The metadata, gallery and catalogue services moved to a single cloud host and
  no longer depend on a machine at home staying powered.
- Translation spreads across several models, so one exhausted daily quota no
  longer means English text for the rest of the day.
- A rate-limit refusal returns a clean 429. It was crashing into a 500 instead,
  and a burst of requests could take every game's details down at once.

### Validation

- Tested on console: dossier for the reported titles, delete confirmation, sort
  on release, holding **R** through to Sphaira, and the new audio defaults.

---

## Português

Sétima versão da fork [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

Versão de manutenção. Tudo aqui saiu de usar a fork.6 no console e corrigir o
que atrapalhava.

### Dossiê do jogo

- Jogos sem texto de história voltam a abrir. O dossiê lia um campo nulo como se
  fosse texto, o que lançava erro e apagava a tela inteira: um título sem enredo
  cadastrado mostrava apenas *Os detalhes online não estão disponíveis*. Diablo
  III: Eternal Collection e Mario Kart 8 Deluxe foram os casos relatados.
- Apagar software pede confirmação de novo. O diálogo era criado atrás do
  dossiê: ele recebia os botões, por isso as dicas na tela mudavam, mas nenhum
  cartão era desenhado e a exclusão parecia travada esperando nada.
- Quando os detalhes online realmente não estão disponíveis, **A** tenta de
  novo, em vez de deixar a tela presa até ser fechada e reaberta.
- Ports e homebrews não ficam mais carregando para sempre. Uma busca que
  terminava sem encontrar o título caía na mesma mensagem de carregamento, então
  um port ficava em *Carregando detalhes do jogo* embora o serviço já tivesse
  respondido.
- O **+** sobre homebrews, atalhos e ports de emulador passa a oferecer apenas a
  ação que faz sentido para eles, a remoção, em vez de um dossiê de campos
  vazios. Não têm ficha no catálogo, versão de loja, mods nem capa, então também
  nada é pedido ao serviço por causa deles.
- As sinopses ficam no idioma do console. Uma tradução que falhava por a cota
  diária ter acabado era guardada por 30 dias, então o jogo continuava em inglês
  muito depois de a cota se recuperar; agora é refeita dentro de uma hora.
  Variantes regionais como es-MX e pt-PT passam a usar o tradutor do idioma
  base, em vez de serem tratadas como sem tradutor algum.

### Grade e controles

- O **R** passa a avançar a ordenação na soltura, e somente em toque curto.
  Segurar **R** sobre um jogo é como o atalho de homebrew alcança o Sphaira, e a
  grade se reordenava sob a mão do jogador durante esse tempo.
- Instalações novas começam com música do menu em 15%, efeitos em 25% e um
  desfoque leve de 5% no fundo, os níveis a que as pessoas chegaram usando o
  menu no console. Colunas e linhas da grade não mudaram.

### Catálogo de temas

- Os cinco papéis de parede acrescentados na fork.6 voltam a animar no site. A
  escolha da prévia deles vivia num arquivo que o gerador do catálogo reescreve,
  então era desfeita em silêncio; agora o próprio gerador prefere um vídeo que o
  navegador consegue reproduzir.
- O site do catálogo foi refeito: arte maior, busca por nome ou autor, filtros
  por animado, com trilha e sem licença, e um medidor que acompanha a posição
  real de cada prévia. Desligar as prévias não apaga mais a página, coisa que
  uma variável inexistente vinha causando desde que o controle foi criado.

### Infraestrutura

- Os serviços de metadados, galeria e catálogo passaram para um único servidor
  em nuvem e não dependem mais de uma máquina em casa continuar ligada.
- A tradução se distribui entre vários modelos, então uma cota diária esgotada
  deixa de significar texto em inglês pelo resto do dia.
- Uma recusa por limite de requisições devolve 429 corretamente. Antes ela
  quebrava em 500, e uma rajada podia derrubar os detalhes de todos os jogos.

### Validação

- Testado no console: dossiê dos títulos relatados, confirmação de exclusão,
  ordenação na soltura, segurar **R** até o Sphaira e os novos padrões de áudio.

---

# SwitchU 1.1.0+fork.6

## English

Sixth release of the [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU)
fork, based on [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

### Game options redesigned as a dossier

- Pressing **+** on a game or homebrew now opens its software dossier directly.
  It combines the former options with game-specific information, artwork and mod
  management in one controller-friendly screen.
- The dossier shows the active icon, version, installed-mod count, local playtime,
  publisher, release date, genres, themes, game modes and Time to Beat estimates
  for quick, main-story and completionist playthroughs.
- IGDB metadata adds translated synopsis and story, publishers, gameplay captures,
  cover art and duration estimates. Metascore and user score are served through
  the SwitchU metadata service; catalogue responses are cached and never include
  console profile data.
- SteamGridDB gallery integration lets players browse covers and backgrounds,
  filter artwork by dimensions, expand previews, apply artwork, inspect the active
  artwork and restore the default icon. Non-matching cover ratios use a blurred
  supporting fill rather than stretching or cropping the game art.
- Full-screen gallery, artwork, restore and mods views now return with **B** to
  the dossier instead of closing to the home screen. Screenshot navigation and
  selection bounds were also corrected.

### Connectivity, themes and polish

- Added a real **Airplane Mode** toggle under Internet. It synchronizes Wi-Fi and
  other wireless state, correctly refreshes after returning to the tab, and is
  translated in every bundled language.
- Opening the system network applet no longer waits for an in-flight catalogue or
  gallery HTTP request to time out; pending small requests are cancelled safely
  during the handoff.
- Default Dark and Default Light return to the author's lightweight default
  themes, with accurate preview thumbnails. Theme browsing remains available from
  the catalogue, and the background-blur control now responds from its first step.
- The mod manager has a clean, independent card layout and system-style toggles
  in place of Enabled/Disabled chips. It keeps direct enable, disable and remove
  actions with restart guidance.
- The entire new interface, labels and notifications are localized for pt-BR,
  en-US, es-ES, fr-FR, de-DE, it-IT, nl-NL and ru-RU.

### Validation

- The sysmodule release payload was tested successfully on console, including the
  redesigned game options and artwork flow.

---

## Português

Sexta versão da fork [ncarvalho99/SwitchU](https://github.com/ncarvalho99/SwitchU),
baseada no [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU) 1.1.0.

### Opções do jogo redesenhadas como dossiê

- Pressionar **+** sobre um jogo ou homebrew agora abre diretamente o dossiê do
  software. Ele reúne as antigas opções, informações específicas, artes e
  gerenciamento de mods em uma única tela navegável pelo controle.
- O dossiê mostra ícone ativo, versão, quantidade de mods, tempo local jogado,
  publicadoras, lançamento, gêneros, temas, modos de jogo e estimativas do
  Time to Beat para jogo rápido, história principal e completo.
- Os metadados do IGDB acrescentam sinopse e história traduzidas, publicadoras,
  capturas de gameplay, capa e durações. Metascore e nota de usuários são
  fornecidos pelo serviço de metadados do SwitchU; as respostas ficam em cache e
  não incluem dados de perfil do console.
- A galeria SteamGridDB permite navegar por capas e fundos, filtrar as artes por
  dimensões, ampliar a prévia, aplicar a arte, consultar a arte ativa e restaurar
  o ícone padrão. Capas em proporção diferente recebem preenchimento desfocado,
  sem esticar ou recortar a arte do jogo.
- As telas em tela cheia de galeria, arte ativa, restauração e mods agora voltam
  com **B** para o dossiê, em vez de fechar para a tela inicial. A navegação de
  capturas e os limites da seleção também foram corrigidos.

### Conexão, temas e acabamento

- Adicionado um toggle real de **Modo avião** em Internet. Ele sincroniza o estado
  do Wi-Fi e das demais conexões sem fio, atualiza corretamente ao retornar à aba
  e foi traduzido para todos os idiomas incluídos.
- Abrir o applet de rede do sistema não espera mais uma consulta de catálogo ou
  galeria atingir timeout: as requisições pequenas pendentes são canceladas com
  segurança durante a transição.
- Default Dark e Default Light voltam a ser os temas padrão leves do autor, com
  miniaturas fiéis. A navegação de temas continua disponível no catálogo, e o
  controle de desfoque do fundo passou a responder desde o primeiro nível.
- O gerenciador de mods recebeu cards independentes sem linhas sobrepostas e
  toggles no estilo do sistema no lugar de botões Habilitado/Desabilitado. As
  ações de ativar, desativar e remover continuam diretas, com aviso de reinício.
- Toda a interface, rótulos e notificações novos foi localizada para pt-BR,
  en-US, es-ES, fr-FR, de-DE, it-IT, nl-NL e ru-RU.

### Validação

- O payload sysmodule de release foi testado com sucesso no console, incluindo
  as opções redesenhadas de jogo e o fluxo de artes.

<details>
  <summary><b>Capturas da fork.6 / Fork.6 screenshots</b></summary>

![](./screenshots/2.jpg)
![](./screenshots/3.jpg)
![](./screenshots/4.jpg)
![](./screenshots/5.jpg)
![](./screenshots/6.jpg)
![](./screenshots/7.jpg)
![](./screenshots/8.jpg)
![](./screenshots/9.jpg)
![](./screenshots/10.jpg)
![](./screenshots/11.jpg)

</details>

---

# SwitchU 1.1.0+fork.5

## English

Fifth release of this fork of [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. It builds on fork.4 with animated backgrounds, a package-based theme
catalogue, persistent game sorting, and fixes validated on a real console.

**Animated themes**

- Theme Shop adds an **Animated Themes** tab. The catalogue and packages are
  downloaded directly from [themes.nclabs.dev](https://themes.nclabs.dev), the
  default HTTPS catalogue configured in SwitchU.
- Animated wallpapers are pre-encoded as DDS **BC7** frames at 912×512 and streamed
  to the GPU; no video is decoded while the menu is rendering. This is the single,
  definitive package quality, selected to stay inside the Switch applet memory budget.
- The menu requests a larger applet heap when available, derives a safe image budget
  from it, and uploads background frames incrementally. Returning from a game no
  longer waits for every animation frame to upload at once.
- Theme packages are checked for safe catalogue paths, archive limits and free SD
  space. Installation is transactional and reliably replaces an existing package:
  a failed install preserves the working theme.
- Download and extraction progress now remain monotonic, and the new Theme Shop
  messages are translated in all bundled languages.

**Home screen and stability**

- Press **R** to cycle between **My order**, **A–Z**, and **Recent**. Manual icon
  moves are saved as My order; Recent uses actual launches and uses the personal
  order only to break ties.
- Fixed the sort view so icon artwork moves with its title. Repeated sorting no
  longer exposes freed GPU textures or stale focus pointers, which caused artifacts
  and menu crashes during console testing.
- Community previews are pruned continuously and only visible candidates upload to
  the GPU. The catalogue also avoids unnecessary manifest requests when optional
  screenshots are absent.
- The daemon throttles application-view refreshes after title events. The former
  200 ms scan loop could cause severe launcher lag after a game exit; Zelda: Tears
  of the Kingdom was launched and returned to the menu successfully after this fix.
- The theme website was split into maintainable HTML, CSS and JavaScript assets and
  hardened with restrictive server security headers and safer client-side rendering.

**Validation**

- The definitive 912×512 BC7 animated-background format was validated on both the
  handheld display and TV.

---

## Português

Quinta versão desta fork de [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. Ela evolui a fork.4 com fundos animados, catálogo de temas por pacote,
ordenação persistente dos jogos e correções validadas em um console real.

**Temas animados**

- A Loja de Temas traz a aba **Temas Animados**. O catálogo e os pacotes são
  baixados diretamente de [themes.nclabs.dev](https://themes.nclabs.dev), o
  catálogo HTTPS padrão configurado no SwitchU.
- Os fundos animados usam quadros DDS em **BC7** a 912×512 enviados em fluxo à GPU;
  não há decodificação de vídeo durante a renderização do menu. Esta é a qualidade
  única e definitiva dos pacotes, escolhida para respeitar a memória de applet.
- O menu pede um heap de applet maior quando o sistema o concede, calcula dele um
  orçamento seguro para imagens e envia os quadros de forma incremental. Voltar de
  um jogo não espera mais o upload de todos os quadros de uma vez.
- Os pacotes verificam caminhos seguros no catálogo, limites do arquivo e espaço
  livre no cartão. A instalação é transacional e substitui corretamente um tema já
  instalado: se falhar, o tema que funcionava é preservado.
- O progresso de download e extração agora é contínuo, e as novas mensagens da Loja
  de Temas foram traduzidas para todos os idiomas incluídos.

**Tela inicial e estabilidade**

- Pressione **R** para alternar entre **Minha ordem**, **A–Z** e **Recentes**.
  Movimentos manuais dos ícones são salvos em Minha ordem; Recentes usa aberturas
  reais dos jogos e usa a ordem pessoal somente para desempates.
- Corrigida a ordenação para que a arte do ícone acompanhe seu jogo. Alternar a
  ordem repetidamente não deixa mais texturas de GPU ou ponteiros de foco obsoletos,
  que causavam artefatos e crashes nos testes no console.
- As texturas de prévia da comunidade são podadas continuamente e somente candidatas
  visíveis chegam à GPU. O catálogo também evita buscar manifestos sem necessidade
  quando capturas opcionais estão ausentes.
- O daemon agora limita a atualização das views de aplicativos após eventos de
  títulos. A varredura anterior a cada 200 ms podia causar lag extremo no launcher
  após sair de um jogo; Zelda: Tears of the Kingdom abriu e retornou ao menu
  normalmente após esta correção.
- O site de temas foi separado em HTML, CSS e JavaScript mais fáceis de manter e
  reforçado com cabeçalhos de segurança restritivos e renderização mais segura no
  cliente.

**Validação**

- O formato definitivo de fundo animado em BC7 a 912×512 foi validado tanto na
  tela portátil quanto na TV.

---

# SwitchU 1.1.0+fork.4

## English

Fourth release of this fork of [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. All the original work is his, and it stays credited in the About page.

A short one: two things that were wrong on screen, and one more attempt at the
crash people keep reporting.

**The reported crash — still open**

Someone with a 1TB card described it more precisely: it happens with many games
installed, a clean card is fine, it goes wrong while the shortcuts are being
built, and some shortcuts came out blank.

That last detail matters, because nothing found so far explains a blank icon.
Following it led to a real defect: when uploading an icon's texture failed, the
failure was ignored entirely. The icon stayed blank, and the texture slot it had
taken was never given back — so every failure made the next one likelier, which
is exactly the shape of "the more games, the worse it gets". The slot is
returned now, and the failure is written to the log with the pool's state.

**This is not a fix for the crash.** It is a real bug that produces one of the
reported symptoms, and it turns the next report into evidence instead of another
guess.

**Fixed**

- The theme screen ran at 30fps. It covers the home scene completely, and the
  optimisation that stops drawing an occluded scene had only ever been offered
  to the settings overlay — about 16ms a frame spent on pixels nothing could see
- Long setting descriptions ran over the control beside them instead of wrapping

---

## Português

Quarta versão deste fork do [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. Todo o trabalho original é dele, e o crédito continua na página Sobre.

Uma versão curta: duas coisas que estavam erradas na tela, e mais uma tentativa
no crash que continua sendo relatado.

**O crash relatado — ainda em aberto**

Alguém com um cartão de 1TB descreveu melhor: acontece com muitos jogos
instalados, cartão limpo funciona, dá errado enquanto os atalhos estão sendo
criados, e alguns atalhos saíam em branco.

Esse último detalhe importa, porque nada do que foi encontrado até agora explica
um ícone em branco. Seguir por ele levou a um defeito real: quando o envio da
textura de um ícone falhava, a falha era simplesmente ignorada. O ícone ficava
em branco, e o espaço de textura que ele tinha ocupado nunca era devolvido — de
modo que cada falha tornava a seguinte mais provável, que é exatamente o formato
de "quanto mais jogos, pior fica". O espaço agora é devolvido, e a falha é
registrada no log junto com o estado do conjunto.

**Isto não é a correção do crash.** É um defeito real que produz um dos sintomas
relatados, e transforma o próximo relato em evidência em vez de mais um
chute.

**Corrigido**

- A tela de temas rodava a 30fps. Ela cobre a cena da home por completo, e a
  otimização que para de desenhar uma cena ocluída só havia sido oferecida ao
  painel de configurações — cerca de 16ms por frame gastos em pixels que
  ninguém podia ver
- Descrições longas de ajustes passavam por cima do controle ao lado em vez de
  quebrar linha

---

# SwitchU 1.1.0+fork.3

## English

Third release of this fork of [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. All the original work is his, and it stays credited in the About page.

This one is about the crash people have been reporting, and about putting the
settings where they are actually looked for.

**The reported crash — attempt one, not confirmed**

A crash report finally arrived with symbols that match the build it came from.
It resolves to `WiiUMenuApp::onUpdate` branching to an address in no module at
all: a call through a pointer to an object that had already been destroyed.

Rebuilding the grid frees every icon, and two places kept using them afterwards.
The focus managers hold raw pointers and call `onFocusLost()` on whatever they
believe is focused; edit mode holds two more and dereferences both without
checking. Both are told now.

That explains the shape of the reports: a title installed while the menu is open
makes the grid genuinely different, so it is rebuilt — and the crash lands during
the rebuild, which is why the new shortcut is missing and only appears after a
restart. On a fresh install the same thing happens repeatedly while the icon
cache is still cold.

**It is not confirmed fixed.** It has never reproduced here, and both changes
come from reading code against crash reports rather than from watching it stop.

### If it still crashes

Two things, and neither needs any technical knowledge:

1. Turn the console off. Put the microSD card in a computer, open the folder
   `atmosphere/crash_reports`, and send whatever is inside — the `.log` files
   there are plain text and contain no personal information.
2. Say which version you were running. It is on the About page in Settings,
   and it should read **1.1.0+fork.3**.

That is everything. The other file needed to read those reports is
`SwitchU-1.1.0-fork.3-symbols.zip`, attached to this release — you do not need
to download it, and it is here rather than left in the build system because
build artifacts are deleted after 90 days and a report that arrives later than
that cannot be read without it.

Without the crash reports there is nothing to go on: the console shows an
error code that says a crash happened and nothing about where.

**Glass**

- Lowering glass sharpness turned the panels into visible squares. The blur
  takes nine samples spaced by its radius, so at the low end they landed 9 to
  36 texels apart with nothing read between them — sampling a grid rather than
  blurring it. Width now comes from repeating the pass instead of spreading it
- The account and power dialogs read sharper than the settings screen with the
  same setting. Refraction was displacing in panel-relative units, so it bent
  proportionally more behind a large panel than a small one. It is measured in
  pixels now, and a small window looks like a large one

**Appearance settings**

- New defaults, chosen after looking at them on a console rather than here:
  glass sharpness 40%, background animation speed 35%, background blur 5%.
  Defaults only apply to a fresh install — an existing one keeps what it has
- Glass sharpness, background animation speed and background blur moved out of
  Settings, Display and into the theme screen, next to the rest of what changes
  how the menu looks. They were in two places at once; now they are in one
- "Theme Shop" is now just **Themes**, in all eight languages

**Accounts**

- The top avatar opens the account list, with a tile for creating a new user
- The accounts dialog can be reached with the controller, not only by touch

**Tutorial**

- Skipping was one line in a corner panel at half size, indistinguishable from
  "skip step". It has its own centred prompt now, at nearly twice the scale,
  translated everywhere

**Under the hood**

- Cached names are terminated on read as well as on write, so a truncated cache
  file cannot walk off the end of one
- The devkitA64 toolchain exposes portlibs, which is what a local build needs to
  find the libraries it links against. No effect on the console

---

## Português

Terceira versão deste fork do [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. Todo o trabalho original é dele, e o crédito continua na página Sobre.

Esta é sobre o crash que vem sendo relatado, e sobre colocar as configurações
onde as pessoas realmente procuram por elas.

**O crash relatado — tentativa um, não confirmada**

Chegou finalmente um crash report com símbolos que batem com a build que o
gerou. Ele resolve para `WiiUMenuApp::onUpdate` saltando para um endereço que
não existe em módulo nenhum: chamada através de um ponteiro para um objeto já
destruído.

Reconstruir a grade libera todos os ícones, e dois lugares continuavam usando-os
depois disso. Os gerenciadores de foco guardam ponteiros crus e chamam
`onFocusLost()` no que julgam estar focado; o modo de edição guarda mais dois e
desreferencia ambos sem verificar. Os dois passam a ser avisados.

Isso explica o formato dos relatos: um título instalado com o menu aberto torna
a grade de fato diferente, então ela é reconstruída — e o crash acontece durante
a reconstrução, que é por isso que o atalho novo não aparece e só surge depois de
reiniciar. Em instalação limpa a mesma coisa se repete enquanto o cache de
ícones ainda está frio.

**Não está confirmado como corrigido.** Nunca reproduziu aqui, e as duas
mudanças vêm de ler código contra crash reports, não de ver o problema parar.

### Se continuar crashando

Duas coisas, e nenhuma delas exige conhecimento técnico:

1. Desligue o console. Coloque o cartão microSD num computador, abra a pasta
   `atmosphere/crash_reports` e mande o que estiver lá dentro — os arquivos
   `.log` são texto puro e não contêm nenhuma informação pessoal.
2. Diga qual versão você estava usando. Ela aparece na página Sobre, dentro de
   Configurações, e deve estar como **1.1.0+fork.3**.

É só isso. O outro arquivo necessário para ler esses relatórios é o
`SwitchU-1.1.0-fork.3-symbols.zip`, anexado a esta release — você não precisa
baixá-lo, e ele está aqui em vez de ficar no sistema de build porque artefatos
de build são apagados depois de 90 dias, e um relato que chegue depois disso
não teria como ser lido.

Sem os crash reports não há por onde começar: o console mostra um código de
erro que diz que houve um crash e nada sobre onde.

**Vidro**

- Baixar a nitidez do vidro deixava os painéis quadriculados. O desfoque tira
  nove amostras espaçadas pelo seu raio, então no mínimo elas caíam a 9 e 36
  texels de distância sem ler nada entre elas — amostrando uma grade em vez de
  borrá-la. A largura agora vem de repetir o passe, não de espalhá-lo
- As janelas de contas e de energia apareciam mais nítidas que a de
  configurações com o mesmo ajuste. A refração deslocava em unidades relativas
  ao painel, e por isso desviava proporcionalmente mais atrás de um painel
  grande. Agora é medida em pixels, e uma janela pequena fica igual a uma grande

**Configurações de aparência**

- Novos padrões, escolhidos olhando no console e não aqui: nitidez do vidro 40%,
  velocidade da animação de fundo 35%, desfoque de fundo 5%. Padrões só valem
  para instalação nova — quem já tem configuração salva mantém a dele
- Nitidez do vidro, velocidade da animação de fundo e desfoque de fundo saíram de
  Configurações, Tela e foram para a tela de temas, junto do resto do que muda a
  aparência do menu. Estavam em dois lugares ao mesmo tempo; agora estão em um
- "Loja de temas" agora é só **Temas**, nos oito idiomas

**Contas**

- O avatar do topo abre a lista de contas, com um bloco para criar um usuário novo
- O diálogo de contas passa a ser alcançável pelo controle, não só por toque

**Tutorial**

- Pular era uma linha num painel de canto, em metade do tamanho, idêntica a
  "pular passo". Agora tem aviso próprio e centralizado, quase o dobro da escala,
  traduzido em todos os idiomas

**Por baixo**

- Nomes em cache são terminados na leitura além da escrita, para que um arquivo
  de cache truncado não possa passar do fim de um deles
- O toolchain devkitA64 expõe portlibs, que é o que um build local precisa para
  achar as bibliotecas que linka. Sem efeito no console

---

# SwitchU 1.1.0+fork.2

## English

Second release of this fork of [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. All the original work is his, and it stays credited in the About page.

This one is mostly about themes, and about giving back control over how the
interface looks: a theme catalogue of our own alongside his, and sliders for the
things people said were too sharp, too busy or too fast. Here is the changelog:

**Themes**

- New theme shop catalogue with eight backgrounds, downloaded on demand — none of it is in the package
- PoloNX's catalogue is read alongside ours rather than replaced, so both sets appear in one list
- A catalogue that cannot be reached no longer empties the shop; whatever the other returns is still listed
- The dark theme is now the default on a fresh install, and the first-run tutorial follows it

**New settings**

- **Background blur** — softens the wallpaper and the shapes drifting over it, together
- **Glass sharpness** — how clearly the screen behind menus shows through them. The default matches how it looked before
- **Background animation speed** — from stopped to twice the theme's own pace

**Bug fixes**

- Fixed the settings overlay frosting the entire screen until the first button press
- Fixed the wallpaper and icons disappearing while the glass sharpness slider was moved
- Fixed the button hints in the corner appearing in English in every language — 15 of the 17 had never been translated
- Restored the more detailed sidebar icons

**Known issue**

A crash has been reported when installing a new game or homebrew. It does not
reproduce here and no crash report has reached us yet, so it is not fixed in this
release. If it happens to you, `sdmc:/atmosphere/crash_reports/` and
`sdmc:/config/SwitchU/` are what make it fixable.

---

## Português

Segunda versão deste fork do [PoloNX/SwitchU](https://github.com/PoloNX/SwitchU)
1.1.0. Todo o trabalho original é dele, e o crédito continua na página Sobre.

Esta é sobre temas e sobre devolver o controle da aparência: um catálogo de temas
nosso ao lado do dele, e sliders para o que as pessoas acharam nítido demais,
carregado demais ou rápido demais. Segue o changelog:

**Temas**

- Novo catálogo da loja de temas com oito fundos, baixados sob demanda — nada disso vai no pacote
- O catálogo do PoloNX é lido junto com o nosso, não no lugar dele, então os dois conjuntos aparecem numa lista só
- Um catálogo fora do ar não esvazia mais a loja; o que o outro devolver continua listado
- O tema escuro passa a ser o padrão em instalação nova, e o tutorial inicial acompanha

**Novas configurações**

- **Desfoque do fundo** — suaviza o papel de parede e as formas que flutuam sobre ele, juntos
- **Nitidez do vidro** — o quanto a tela atrás dos menus aparece através deles. O padrão reproduz como era antes
- **Velocidade da animação de fundo** — de parado até o dobro do ritmo do próprio tema

**Correções de bugs**

- Corrigido o painel de configurações deixando a tela inteira embaçada até o primeiro toque de botão
- Corrigidos o papel de parede e os ícones sumindo enquanto o slider de nitidez era arrastado
- Corrigidas as dicas de botão do canto aparecendo em inglês em todos os idiomas — 15 das 17 nunca haviam sido traduzidas
- Restaurados os ícones mais detalhados da barra lateral

**Problema conhecido**

Foi relatado um crash ao instalar um jogo ou homebrew novo. Não reproduz aqui e
nenhum relatório de crash chegou até agora, então não está corrigido nesta
versão. Se acontecer contigo, `sdmc:/atmosphere/crash_reports/` e
`sdmc:/config/SwitchU/` são o que torna isso corrigível.

---

## Installation / Instalação

Extract to the root of the microSD card, replacing the existing files. Requires Atmosphère.

Extraia na raiz do cartão microSD, substituindo os arquivos existentes. Requer Atmosphère.

---

## Previous releases / Versões anteriores

**1.1.0+fork.1** — microSD corruption from the power menu, return-to-menu stutter
from 1–2s to ~400ms, Settings from 30 to 60 fps, antialiased corners throughout,
sharper glass, and the About page identifying the fork.
