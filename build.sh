#!/usr/bin/env bash
# One command from a fresh checkout to a verified build:
#   tools/setup.sh        when the venv or toolchain is missing
#   tools/extract_elf.py  when baserom/us/ is missing (disc at baserom/er_us.iso)
#   tools/carve.py        when src/ or config/ changed since it last ran (it
#                         removes asm/ when the units it places changed)
#   tools/split.py        when asm/ is missing
#   tools/gen_ninja.py + ninja (the last step checks the ROM SHA-1)
set -euo pipefail
cd "$(dirname "$0")"
VENV="${ER_VENV:-}"
if [[ -z "$VENV" ]]; then
    if [[ ! -x .venv/bin/python && -x /opt/ps2-decomp/venv/bin/python ]]; then
        VENV="/opt/ps2-decomp/venv"
    else
        VENV=".venv"
    fi
fi
CC_DIR="${ER_CC_DIR:-}"
if [[ -z "$CC_DIR" ]]; then
    if [[ ! -x tools/cc/binutils-2.10-ee/bin/ld && -x /opt/ps2-decomp/cc/binutils-2.10-ee/bin/ld ]]; then
        CC_DIR="/opt/ps2-decomp/cc"
    else
        CC_DIR="tools/cc"
    fi
fi
export ER_VENV="$VENV"
export ER_CC_DIR="$CC_DIR"
export ER_PYTHON="$VENV/bin/python"
[[ -x "$VENV/bin/python" && -x "$CC_DIR/binutils-2.10-ee/bin/ld" ]] || VENV="$VENV" ER_CC_DIR="$CC_DIR" tools/setup.sh
[[ -f baserom/us/er.rom ]] || "$VENV/bin/python" tools/extract_elf.py "$@"
stamp=build/carve.stamp
if [[ ! -f $stamp || ! -f build/er.us.yaml ]] ||
   [[ -n $(find src config tools/carve.py tools/lib_layout.py tools/compile_c.sh \
           -newer "$stamp" -print -quit) ]]; then
    "$VENV/bin/python" tools/carve.py
    touch "$stamp"
fi
[[ -d asm ]] || "$VENV/bin/python" tools/split.py
"$VENV/bin/python" tools/gen_ninja.py
exec "$VENV/bin/ninja"
