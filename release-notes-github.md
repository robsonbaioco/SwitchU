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
