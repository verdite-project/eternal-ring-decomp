#!/usr/bin/env bash
# Compile one C source to an object with the period toolchain.
#
#   tools/compile_c.sh src/<path>.c build/src/<path>.c.o
#   tools/compile_c.sh src/<path>.s build/src/<path>.s.o   (hand-written asm:
#                                                          assembler step only)
#
# The compiler, flags and assembler follow where the code came from:
#   src/sce/libc|libm|libgcc   ee-gcc 2.9-991111-01: -O2 -G 0 -fno-builtin, ee-as 2.9
#   src/sce/libvu0, sifrpc_ops ee-gcc 2.9-991111-01: -O2 -G 0, SCE ee-as 2.10
#   src/sce/*                  ee-gcc 2.9-990721:    -O2 -G 0, ee-as 2.9 (filling)
#   everything else (the game) ee-gcc 2.9-991111-01: -O2 -G 8 -fno-edge-lcm,
#                              ee-as 2.9 (filling)
# A game unit listed in config/game_cflags.txt gets the flags given there
# instead of the game default; GAME_CFLAGS (environment) overrides both. Every
# assembler step also searches asm/, where INCLUDE_ASM finds asm/funcs/<name>.s.
# -fno-edge-lcm: the game's gcse is the classic partial-redundancy pass, not
# 991111's default edge-based LCM. Retail keeps loads and address arithmetic
# that edge-based LCM removes (Actor_FindRoot reloads ctrl->parent after the
# loop test, Shockwave_Spawn keeps its free-slot loop exit), and every matched
# game function outside the last three units (text_log, pad, sound: the
# compiler default, see config/game_cflags.txt) is unchanged by the option.
# The game is -O2 like the SDK: loops with calls (func_00102558, func_00123158,
# func_0019CCB0) match only at -O2. -g changes no game bytes, under either
# assembler below (its line labels only keep ee-as from filling a delay slot
# with an inline-asm instruction), so it is left off.
#
# The bundled ee-as 2.9 never fills a branch or jump delay slot: append_insn
# only fills when the previous instruction has no pinfo flags, which never
# happens. The game was assembled by something that does fill: retail game
# code has 265 `mtc1; b|jal; cvt.s.w` sequences (266 with one `jr`), a
# conversion moved into the delay slot, and no `mtc1; cvt.s.w; <branch or
# jump>; nop`. The game therefore uses a copy of
# ee-as 2.9 whose last fill test always passes (one byte: the je at file
# offset 0x20e0f becomes jmp), built into build/ below. It keeps 2.9's hazard
# rules and fills slots normally, and emulates that unknown assembler.
# libc/libm/libgcc stay on the stock 2.9 (five of them change under the patch).
set -eu
[ $# -eq 2 ] || { echo "usage: $0 <src.c> <out.o>" >&2; exit 2; }
SRC="$1"; OUT="$2"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
# build.sh exports ER_CC_DIR relative to the checkout; the compile below runs
# from the source's directory
CC_ROOT="${ER_CC_DIR:-tools/cc}"
case "${CC_ROOT}" in /*) ;; *) CC_ROOT="${ROOT}/${CC_ROOT}" ;; esac
CC_DIR="${CC_ROOT}/ee-gcc2.9-991111"
SDK_CC_DIR="${CC_ROOT}/ee-gcc2.9-990721"
[ -x "${SDK_CC_DIR}/ee-gcc" ] || SDK_CC_DIR=""
AS_OLD="${CC_DIR}/bin/as"
AS_SDK="${CC_ROOT}/ee-gcc2.96/bin/as"
AS_GAME="${ROOT}/build/ee-as-2.9-fill"
AS_OLD_SHA=296af123052ee39d175e5b3254102aafca105d4f6e975b351a13867f59b04019
AS_GAME_SHA=0e570f69f07956aa49f4ce4aa42bc296a07890fba0f4669e577834ab77350cd2

# Build ${AS_GAME} from ${AS_OLD}; parallel callers each write their own temp
# file and rename it into place.
game_as() {
    [ -f "${AS_GAME}" ] && [ ! "${AS_OLD}" -nt "${AS_GAME}" ] && return 0
    mkdir -p "${ROOT}/build"
    local tmp="${AS_GAME}.$$" sum
    cp "${AS_OLD}" "${tmp}"
    sum="$(sha256sum "${tmp}" | cut -d' ' -f1)"
    [ "${sum}" = "${AS_OLD_SHA}" ] ||
        { rm -f "${tmp}"; echo "compile_c.sh: ${AS_OLD} is not the expected ee-as 2.9 (sha256 ${sum})" >&2; exit 1; }
    printf '\353' | dd of="${tmp}" bs=1 seek=$((0x20e0f)) conv=notrunc status=none
    sum="$(sha256sum "${tmp}" | cut -d' ' -f1)"
    [ "${sum}" = "${AS_GAME_SHA}" ] ||
        { rm -f "${tmp}"; echo "compile_c.sh: patched ee-as has sha256 ${sum}, expected ${AS_GAME_SHA}" >&2; exit 1; }
    chmod +x "${tmp}"
    mv -f "${tmp}" "${AS_GAME}"
}

OPT="-O2"
# INCLUDE_ASM (include/include_asm.h) includes asm/funcs/<name>.s, in game and
# SDK units alike
AS_INCS="-I${ROOT}/asm"
CC_BIN="${CC_DIR}/ee-gcc"
CC_LIB="${CC_DIR}/gcc-lib/ee/2.9-ee-991111-01/"
case "${SRC}" in
    src/sce/libc/*|src/sce/libm/*|src/sce/libgcc/*)
        FLAGS="-G 0 -fno-builtin"; GNUM=0; AS="${AS_OLD}" ;;
    src/sce/libvu0/*|src/sce/libkernl/sifrpc_ops.c)
        FLAGS="-G 0"; GNUM=0; AS="${AS_SDK}" ;;
    src/sce/*)
        [ -n "${SDK_CC_DIR}" ] || { echo "compile_c.sh: ee-gcc2.9-990721 not found (run tools/setup.sh)" >&2; exit 1; }
        CC_BIN="${SDK_CC_DIR}/ee-gcc"
        CC_LIB="${SDK_CC_DIR}/gcc-lib/ee/2.9-ee-990721/"
        FLAGS="-G 0"; GNUM=0; game_as; AS="${AS_GAME}" ;;
    *)
        # config/game_cflags.txt: `<path> <flags...>` replaces the game flags for one unit
        UNIT_FLAGS="$(awk -v p="${SRC}" '{sub(/#.*/, "")} $1 == p {$1 = ""; print; exit}' \
                      "${ROOT}/config/game_cflags.txt" 2>/dev/null || true)"
        FLAGS="${GAME_CFLAGS:-${UNIT_FLAGS:--G 8 -fno-edge-lcm}}"; GNUM=8; game_as; AS="${AS_GAME}" ;;
esac

INCS="-I${ROOT}/include"
for d in "${ROOT}"/src/sce/*/; do [ -d "$d" ] && INCS="${INCS} -I${d%/}"; done
# game headers are included by their path under src/game ("entity/entity.h")
case "${SRC}" in src/sce/*) ;; *) INCS="${INCS} -I${ROOT}/src/game" ;; esac

mkdir -p "$(dirname "${OUT}")"
case "${SRC}" in
    *.s) exec "${ROOT}/tools/period_env.sh" "${AS}" -EL -mcpu=5900 -mabi=eabi -G "${GNUM}" -o "${OUT}" "${SRC}" ;;
esac
S="${OUT%.o}.s"
# ee-gcc records the path it is given in __FILE__ strings, so compile from the
# source's directory with its bare name.
SRC_DIR="$(cd "$(dirname "${SRC}")" && pwd)"
( cd "${SRC_DIR}" && "${ROOT}/tools/period_env.sh" "${CC_BIN}" \
    -B "${CC_LIB}" -S ${OPT} -mips3 -EL -nostdinc \
    ${FLAGS} ${INCS} -o "${ROOT}/${S}" "$(basename "${SRC}")" )
"${ROOT}/tools/period_env.sh" "${AS}" -EL -mcpu=5900 -mabi=eabi -G "${GNUM}" ${AS_INCS} -o "${OUT}" "${S}"
