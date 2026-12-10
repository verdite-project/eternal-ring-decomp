#!/usr/bin/env bash
# One command from a fresh checkout to a verified build (`make` runs it):
#   tools/setup.sh        when the venv or toolchain is missing
#   tools/extract_elf.py  when baserom/us/ is missing (disc at baserom/er_us.iso)
#   tools/disasm.py       when asm/funcs/ is missing or the config it reads
#                         changed: one asm file per retail function, for
#                         INCLUDE_ASM (depends on the baserom and config only)
#   tools/carve.py        when src/, include/, config/ or asm/funcs/ changed
#                         since it last ran (it removes tools/split.py's
#                         asm/ when the units it places changed)
#   tools/split.py        when its asm/ is missing
#   tools/gen_ninja.py + ninja (the last step checks the ROM SHA-1)
# See docs/BUILD.md.
set -euo pipefail
cd "$(dirname "$0")"
VENV="${ER_VENV:-.venv}"
CC_DIR="${ER_CC_DIR:-tools/cc}"
export ER_VENV="$VENV"
export ER_CC_DIR="$CC_DIR"
export ER_PYTHON="$VENV/bin/python"
[[ -x "$VENV/bin/python" && -x "$CC_DIR/binutils-2.10-ee/bin/ld" ]] || VENV="$VENV" ER_CC_DIR="$CC_DIR" tools/setup.sh
[[ -f baserom/us/er.rom ]] || "$VENV/bin/python" tools/extract_elf.py "$@"
funcs=asm/funcs/.stamp
if [[ ! -f $funcs || ! -f build/funcs_syms.ld ]] ||
   [[ -n $(find config/symbol_addrs.txt config/er.us.yaml tools/disasm.py \
           -newer "$funcs" -print -quit) ]]; then
    "$VENV/bin/python" tools/disasm.py
fi
stamp=build/carve.stamp
if [[ ! -f $stamp || ! -f build/er.us.yaml ]] ||
   [[ -n $(find src include config "$funcs" tools/carve.py tools/lib_layout.py \
           tools/compile_c.sh -newer "$stamp" -print -quit) ]]; then
    "$VENV/bin/python" tools/carve.py
    touch "$stamp"
fi
[[ -f asm/.split.stamp ]] || "$VENV/bin/python" tools/split.py
"$VENV/bin/python" tools/gen_ninja.py
exec "$VENV/bin/ninja"
