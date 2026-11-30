# Contributing to er-b4b-decomp

The goal is clean, human-readable GNU C99 source in `src/` that compiles and links with the period Emotion Engine toolchain (`ee-gcc` + `binutils-2.10-ee`) to match every byte of `SLUS_200.15`.

## Rules

- **Never commit anything from the disc:** no ISO, ELF, `asm/`, `build/`, `baserom/`, or extracted files. `.gitignore` covers them.
- **Check both `src/game/` and `src/sce/` cleanly:** new matched game units belong under the matching subsystem folder in `src/game/`, while SDK/CRT matches belong in `src/sce/`.
- **Earn the Name (`tools/lint_symbols.py`):** Keep `func_XXXXXXXX` / `D_XXXXXXXX` until a function or global's role is genuinely proven. Promote only to `Module_Verb` (`PascalCase_PascalCase`) in strict ascending address order inside `config/symbol_addrs.txt` under `// game:`.
- **15-Rule Readability Filter (`tools/lint_readability.py`):** Use `common.h` fixed-width types (`u8`..`u64`, `s8`..`s64`, `f32`, `f64`), shared hardware definitions in `eeregs.h`, descriptive `snake_case` names, compound assignments (`+=`, `|=`), and avoid raw `*(type *)(ptr + off)` pointer casts or `m2c` leftovers (`arg0`, `temp_a0`, `sp10`).
- **Period Match Comments:** When a small idiom is required solely to satisfy `ee-gcc 2.9` register allocation or scheduling, document it with a short `// match:` comment.

## Verification

- **Full Byte-for-Byte Build (Linux / WSL2):** Run `./build.sh` and confirm it finishes cleanly with SHA-1 verification passing (`build/er.ok`).
- **Windows Quick Checks:** `python tools\build_win.py` runs baserom SHA-1, symbol/readability linters, and Clang syntax checks.
