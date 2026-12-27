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

## Alt Repeat

Depois da tecla da esquerda, o Alt Repeat (polegar direito externo, ou `,` + `.`) envia a da direita.
`↔` vale nos dois sentidos.

| Pares |
|---|
| Alt+Tab ↔ Shift+Alt+Tab, Ctrl+Tab ↔ Ctrl+Shift+Tab, Super+Tab ↔ Super+Shift+Tab, Tab ↔ Shift+Tab |
| Ctrl+T → Ctrl+W, Ctrl+W → Ctrl+Shift+T |
| Ctrl+Z ↔ Ctrl+Shift+Z, Ctrl+= ↔ Ctrl+-, Ctrl+G ↔ Ctrl+Shift+G |
| Ctrl+C e Ctrl+X → Ctrl+V, Ctrl+Shift+C → Ctrl+Shift+V |
| n ↔ N, u → Ctrl+R, ; ↔ , , > ↔ <, * ↔ #, ( ↔ ), [ ↔ ], { ↔ } |
| Zellij: foco, tamanho e mover pane |
| WM: workspace, foco, mover e redimensionar |
| Ctrl+H ↔ Ctrl+L, Ctrl+J ↔ Ctrl+K, Alt+J ↔ Alt+K (Neovim) |
| `]x` ↔ `[x`, com x = d e w q h b y f c a p x. O Repeat envia o mesmo salto. Vale também ao digitar `[a` em código. |
| zo ↔ zc, zO ↔ zC, zR ↔ zM (só o Alt Repeat; o Repeat envia a letra) |

Já vêm do QMK: setas, hjkl, W/B, Ctrl+D/U, Ctrl+F/B, Ctrl+N/P, Ctrl+O/I, PgUp/PgDn, Home/End, mídia e mouse.
