#!/bin/sh
# Regenerates keymap.svg from keymap.c. Run after changing keys.
# Combos are not read from keymap.c: keep the two below in sync by hand.
set -eu
cd "$(dirname "$0")"
kd="uvx --from keymap-drawer keymap -c keymap-drawer.yaml"
yaml=$(mktemp)
trap 'rm -f "$yaml"' EXIT
qmk c2json -kb crkbd/rev1 -km vial --no-cpp keymap.c |
    $kd parse -c 12 -l BASE SYM NAV NUM ZELL WM MOVE -q - > "$yaml"
cat >> "$yaml" <<'C'
combos:
  - {p: [32, 33], k: Alt Rep, l: [BASE]}
  - {p: [27, 32], k: Caps Word, l: [BASE]}
C
$kd draw -j ../../info.json -l LAYOUT_split_3x6_3 "$yaml" > keymap.svg
