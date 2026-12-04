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
