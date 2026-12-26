# Corne (QMK puro, sem Vial)

Compilar: `qmk compile -kb crkbd/rev1 -km vial` (a pasta manteve o nome antigo).
As macros ficam em `macros_private.h`, ignorado pelo git. Elas vão dentro do `.uf2`: não compartilhe o arquivo.

![Mapa das camadas](keymap.svg)

Para atualizar a imagem: `./draw.sh` (usa `uvx` e o keymap-drawer). Legendas em ABNT2.

## Teclas

| Onde | Toque | Segurar |
|---|---|---|
| Mindinho esquerdo, cima | liga/desliga Sentence Case | |
| Mindinho esquerdo, baixo | Lead | |
| Esc | Esc | camada WM |
| Polegares esquerdos | camada Zellij (one-shot), Espaço, Tab | Espaço: SYM; Tab: NAV |
| Polegar direito interno | Repeat | NUM |
| Polegar direito externo | Alt Repeat | |
| `,` + `.` juntos | Alt Repeat | |
| `C` + `,` juntos | Caps Word | |

## Leader

Toque Lead e digite a tecla (nas letras, solte o polegar antes).

| Sequência | Função |
|---|---|
| M / K | mudo do áudio / do microfone |
| C / E | macros 0 e 1 |
| 1 a 9 | workspace N |
| N, B, I, T | workspaces 1 a 4 |
| S / A / D | workspace próximo / anterior / último |

## NAV (segurar Tab)

- Mão esquerda, linha de baixo: `Z` Shift+Alt+Tab, `X` Alt+Tab, `C` Ctrl+Shift+Tab, `V` Ctrl+Tab, `B` seleciona palavra.
- `T` seleciona linha.
- `P` trava a camada (destrava com `P` ou após 60 s parado). Travada, o primeiro Esc só destrava.

## WM (segurar Esc, mão direita)

GlazeWM (config padrão) no Windows, Omarchy no Linux.

| Tecla | Focar | + polegar do Backspace (mover) |
|---|---|---|
| Y U I O P | workspace 1 a 5 | janela para workspace 1 a 5 |
| H J K L | foco | mover janela |
| N M , . | ws anterior, próximo, último, direção do split | mais estreita, mais baixa, mais alta, mais larga |
| ; ' | tela cheia, flutuante | |
| / Enter | fechar janela, terminal | |

## Zellij (tocar o polegar externo esquerdo)

| Tecla | Função |
|---|---|
| H J K L | foco no pane |
| N M , . | mover pane |
| U I | diminuir / aumentar |
| V D | novo pane à direita / abaixo |
| F Z X C | flutuante, tela cheia, fechar pane, nova aba |
| 1 a 5 | ir para a aba |
| Y / P / G | renomear aba / detach / buscar no scrollback |
| O / S | editar scrollback / sessões |
