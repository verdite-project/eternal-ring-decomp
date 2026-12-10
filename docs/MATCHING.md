# Compiler notes

What the period toolchain does with this code, as far as it explains how the tree is written.
The build checks every change: the ROM must stay byte-identical, so a spelling that looks odd
may be there because the plain one compiles differently. Each fact in the first two sections
was found by building, and names a function where it shows. Add a fact here only when a build
has shown it (AGENTS.md, rule 31).

## The toolchain

| code | compiler | flags | assembler |
| --- | --- | --- | --- |
| the game (`src/game/`) | ee-gcc 2.9-ee-991111-01 | `-O2 -G 8` | ee-as 2.9 patched to fill delay slots |
| `src/sce/libc`, `libm`, `libgcc` | ee-gcc 2.9-ee-991111-01 | `-O2 -G 0 -fno-builtin` | stock ee-as 2.9 |
| `src/sce/libvu0`, `src/sce/libkernl/sifrpc_ops.c` | ee-gcc 2.9-ee-991111-01 | `-O2 -G 0` | SCE ee-as 2.10 (from ee-gcc 2.96) |
| the rest of `src/sce/` (Sony SDK 1.6.x) | ee-gcc 2.9-ee-990721 | `-O2 -G 0` | ee-as 2.9 patched to fill delay slots |

`tools/compile_c.sh` picks the compiler by path, and links with GNU ld 2.10. The matching build
is the evidence for this table; `tools/compile_c.sh` records why each choice was made.

- **The game's assembler fills branch delay slots.** The bundled ee-as 2.9 never does
  (`tools/compile_c.sh` explains why). Retail game code has 265 `mtc1; b|jal; cvt.s.w`
  sequences (266 with one `jr`), a conversion moved into a delay slot, and no
  `mtc1; cvt.s.w; <branch or jump>; nop`, so the game is assembled with a copy of
  ee-as 2.9 whose last fill test always passes (a one-byte patch, made per checkout in
  `build/ee-as-2.9-fill`), and the ROM matches with it.
- **Include resolution.** `compile_c.sh` passes `-I include`, then every `src/sce/<lib>` in
  alphabetical order, then `src/game`. A quoted include not found next to the including file
  is searched in that order. Before `include/sdk/` existed, a game file's `#include "eeregs.h"`
  found `src/sce/libkernl/eeregs.h`, not the game's own copy in `src/game/` (only
  `vu0_matrix.c` and `model_matrix.c` reached that one, through `"../eeregs.h"`). Include
  everything by its path under `include/` (`"sdk/eeregs.h"`, `"common.h"`).
- **No game unit puts a line number in its object.** No game code uses `__LINE__` or
  `assert`, and reformatting the whole tree (`tools/format.py`) left the ROM unchanged.

## Code generation facts

- **The callee's declared return type moves registers in the caller,** even where the caller
  ignores the result. `model_w46_i_sentinel_beam` (`model_w46_i.c`) matches only while
  `func_0012F9C0` is declared to return `s32`; declared `void`, 3 of its 116 instructions
  differ (2 of 123 in `entity_caster_attack_a`, `entity_ai4.c`). `sentry_scout_idle`
  (`collision_ops.c`) calls the same function declared `void` and matches.
- **Some retail callers pass an argument the callee does not take.** `entity_ops.h` declares
  `entity_motion_op_b6b0` with three parameters, as it is defined, but retail
  `sentry_scout_idle` loads a float into `$f12` before calling it. The file-local
  declaration in `collision_ops.c` therefore takes a fourth `f32 speed`, and the call passes
  `0.05f`; without them 38 of its 40 instructions differ. Most of the 276 `match:` comments
  in game code record a disagreement of this kind (an extra trailing `f32`, `s32` against
  `s16`, a return value); only this one has been rechecked. Rule 15 applies: find the real cause before keeping a file-local
  declaration.
- **Pointer parameter types do not change the call.** Declaring
  `entity_w31_d_pick_step_handler`'s handler parameters as a function-pointer typedef instead
  of `void *` leaves `collision_ops.c` identical. The 52 `match:` comments that give a missing
  typedef as the reason for a `void *` or `s32` declaration do not describe a matching
  constraint (this one checked); such declarations can take the real types.
- **An unused local array still takes its stack space.** `System_GuardCheckStubA` and
  `System_GuardCheckStubB` (`guard_stubs.c`) only return 1, but retail reserves a 0x80-byte
  frame; the unused `u8 reserved[0x80]` local reproduces it (without it, 1 of 2 instructions
  differs). Its `volatile` is not needed: the plain array matches too.

- **A float literal needs only its shortest exact decimal.** gcc writes the constant into a
  `li.s` and the assembler parses that decimal back without loss: for each of the 50 distinct
  `.lit4` values game C uses, the shortest decimal that rounds to the retail word gives that
  word (`model_w46_i_sentinel_beam`, `model_w46_i.c`, adds `0.016666668f`). A constant
  expression is folded in single precision first: `1.0f / 3.0f` and `0.33333334f` both give
  0x3EAAAAAB, but `180.0f / PI` gives 0x42652EE0, one bit below the 0x42652EE1 of the typed-out
  `57.29578f` that retail uses (`RAD_TO_DEG` in `common.h`). When a quotient does not
  reproduce the word, write the decimal.
- **A literal used several times in one function is loaded once.** gcc keeps the constant in
  a register, so there is one load site and one `.lit4` word, as for a read of an extern
  `f32`. `model_behav_sentinel_idle` (`model_behav4.c`) uses `TWO_PI` three times and
  `HALF_PI` and `-HALF_PI` twice each; its `.lit4` piece is five words, as in retail.

### SDK units (ee-gcc 2.9-ee-990721, `-O2 -G 0`)

- **INCLUDE_ASM works in `src/sce` units** as in game units (the assembler searches `asm/`
  for every unit). `libmpeg/mpc_mc0.c` keeps `_motionComp0` and `_getAllRefs` as asm around
  the C `_getRef0`, and the ROM matches.
- **Global allocation order follows reference counts.** Among pseudos that live across calls,
  the one with the higher `floor_log2(refs) * refs / live_length` (the `.lreg` dump prints
  "used N times across M insns") gets the lower callee-saved register. Two ways it showed:
  `sceCdReadChain` (`libcdvd/cdvd_readchain.c`) matches only with a `default:` arm that sets
  `size = 2048` itself instead of sharing case 0, which swaps `$18`/`$19`; in `_printf`
  (`libkernl/kprintf_printf.c`) the `%s` arm walks the string with the same pointer the
  number arms print from, and that pointer then outranks the 64-bit value.
- **Reorg fills a conditional branch delay slot from the fall-through path only with an
  instruction that cannot trap.** A load in the delay slot of a branch was before the branch
  in the source: `_printf` reads the second width character before testing the first.
- **`x = a; if (c) x = b;` becomes `movz`/`movn`; an `if`/`else` of two stores stays a
  branch,** with the first value moved into the delay slot (`_printf`, hex digit).
- **A `for` loop sets its pointer before the entry test.** To get the pointer set after the
  test (retail: test, then the copy), write `if (n > 0) { q = pad; do ... while (--n > 0); }`
  (`_printf`, zero padding).
- **`&buf[31] - n` folds to `sp - (n - 31)`.** Going through a pointer variable
  (`fill = &buf[31]; pad = fill - n;`) keeps `addiu $2, $29, 31; subu` (`_printf`).
- **A value read into a local in an earlier statement is loaded first.** `_decMB0`
  (`libmpeg/mpc_decmb0.c`) reads the picture type into `ptype` before reading `IPU_CTRL`.
- **A loop label ends the stretch cse works on; an `asm` block does not.** `sceSifInitRpc`
  (`libkernl/sifrpc_init.c`) disables interrupts with the C-loop form
  `do { di; sync.p; mfc0 } while (status & 0x10000)`. Written as one `asm` block (loop inside
  the asm), cse shares the constant 1 of three stores across the call that follows, and 28 of
  100 instructions differ.
- **`-fstrict-aliasing` is on at `-O2`,** so stores through one type and loads through another
  can be reordered (`sceSifCallRpc`, `libkernl/sifrpc_callrpc.c`).
- **A bitfield in an `aligned(64)` extern is written as its whole doubleword** (`ld`, `and`,
  `sd`), not as a word (`sceSifResetIop`, `libkernl/iopreset_reset.c`).
- **This cc1 rejects `-fsched-verbose=N`;** `-da` works and writes the `.lreg`, `.greg`,
  `.sched`, `.sched2` and `.dbr` dumps.

## Carried over from another project: verify before relying on

These held for the ee-gcc units of the Shadow Tower Abyss decomp (ee-gcc 2.96 and 2.9-991111).
None has been checked under this toolchain yet. When one is confirmed by a build here, move it
up with its example function.

- Uninitialised globals are commons; the linker script lists `<obj>(.bss COMMON)` per object to
  keep link order. Explicit zero initialisers go to `.sdata`. Arrays and records align to 8.
- `-G 8`: a known-size extern of 8 bytes or less is gp-relative; an incomplete-array extern
  forces `lui`/`addiu`.
- Independent constant stores come out in reverse source order. Switch layout follows source
  order. `movz`/`movn` sense follows the ternary orientation. Reading fields into locals before
  a `switch` stops hoisted loads.
- `LC_ALL=C`, the `period_obstack` preload, 32-bit glibc 2.42 or newer, and no spaces in the
  checkout path are needed for the period tools to produce the same output.
- When a function resists, compare RTL dumps (`-da`, `-fsched-verbose=6`) instead of permuting
  blindly.
