# eternal-ring-decomp

A byte-for-byte matching decompilation of **Eternal Ring** (FromSoftware, 2000) for the PlayStation 2 (`SLUS_200.15`, USA NTSC-U v1.00). The goal is clean, human-readable GNU C99 source in `src/` that compiles and links with the period Emotion Engine toolchain back to the exact SHA-1-verified bytes of the retail executable (`build/er.ok`).

Compilers: the game is built with `ee-gcc 2.9-ee-991111-01` (`-O2 -G 8 -fno-edge-lcm`; three units without `-fno-edge-lcm`); most Sony SDK units with `ee-gcc 2.9-ee-990721`; libc/libm/libgcc, libvu0 and `sifrpc_ops` with `ee-gcc 2.9-ee-991111-01` (`-G 0`). `ee-gcc 2.96` is used only for its SCE `ee-as 2.10` (libvu0, `sifrpc_ops`); see `tools/compile_c.sh`; the link is GNU `ld 2.10` built from source (`tools/setup.sh`).

**Status (measured 2026-12-15, `make progress` on a clean build):** `955,140 / 977,084` code bytes (`97.75%`), `3,597 / 3,609` functions: the game (`src/game/`) `2,822 / 2,830` functions, `818,568 / 838,368` bytes, `97.64%`; the SDK, CRT and C libraries (`src/sce/`) `775 / 779` functions, `136,572 / 138,716` bytes, `98.45%`. What is left and the open decisions: [`docs/PLAN.md`](docs/PLAN.md); the remaining functions and their drafts are listed in the [game report](docs/NEAR_MISSES.md) and [SDK report](docs/SDK_NEAR_MISSES.md).

> No game data is in this repository. You supply your own disc image (`Eternal Ring.iso`); `tools/extract_elf.py` extracts `SLUS_200.15` and `er.rom` and verifies their SHA-1 digests.

[PC porting notes](docs/PORTING.md) cover stage and model layouts, interaction order, and unresolved retail edge cases.

## Quickstart

**Linux / WSL2 prerequisites (Ubuntu/Debian — path must not contain spaces):**
```sh
sudo dpkg --add-architecture i386 && sudo apt update
sudo apt install -y libc6:i386 libstdc++6:i386 build-essential flex bison curl git python3-venv binutils-mips-linux-gnu clang uncrustify
```
(`clang` and `uncrustify` are for `tools/lint.py` and `tools/format.py`; the build does not need them.)

**Linux / WSL2 (full byte-for-byte matching `ee-gcc` + `ld 2.10` build & SHA-1 verification):**
```sh
mkdir -p baserom
cp "/path/to/Eternal Ring.iso" baserom/er_us.iso
./build.sh
```
`./build.sh` sets up `.venv` and the period `ee-gcc` / `binutils-2.10-ee` toolchain (`tools/setup.sh`), extracts `SLUS_200.15` (`tools/extract_elf.py`), carves matched TUs (`tools/carve.py`), splits remaining assembly (`tools/split.py`), builds with Ninja (`tools/gen_ninja.py`), links `build/er.elf`, and checks `build/er.rom` against the retail SHA-1 (`build/er.ok`).

| File | SHA-1 |
| --- | --- |
| `SLUS_200.15` | `6087a8cadb7538a849a4f5760502a39daa6a12af` |
| `er.rom` (`PT_LOAD` bytes) | `3bd68188e47f64472ce1253ea02ff188d62e37ef` |
| `SYSTEM.CNF` | `f27b56ebffa8dfc18c669493661b172fb488b940` |

## SDK & Toolchain Notes

*Eternal Ring* links Sony PlayStation 2 SDK **1.6.2–1.6.5** (`libgraph 1620`, `libkernl 1620`, `libdma 1620`, `libpad 1630`, `libcdvd 1650`, `libmpeg 1620`, `libipu 1620`, `libsdr 1620`, `libmc 1650`), `libc`, `libm`, and `libgcc` (`src/sce/`). Compiled objects are verified per-unit against the carved retail target objects (`tools/check.py` + `tools/objcmp.py`) and linked verbatim via `config/er.us.ld.in`.

| Tool | Role |
| --- | --- |
| `build.sh` & `tools/compile_c.sh` | Runs the period `ee-gcc` / `gas` + `binutils-2.10-ee` pipeline cleanly to SHA-1-verified `build/er.ok` |
| `tools/carve.py` & `tools/split.py` | Carves matched `src/` TUs from `SLUS_200.15` and disassembles remaining code/data into `asm/` |
| `tools/gen_ninja.py` & `tools/check.py` | Generates `build.ninja`, runs per-object & full-ROM SHA-1 verification (`build/er.ok`), and produces `build/report.json` |
| `tools/format.py` | Formats every `.c`/`.h` under `src/` and `include/` (clang-format 21.1.8 + uncrustify) |
| `tools/lint.py` | Counts rule violations and holds each count to its floor in `config/lint_floors.txt` |
| `tools/rename.py` | Renames a function everywhere and records it in `docs/FUNCTION_NAMES.md` |

## Layout

```text
src/game/<subsystem>/   the game: collision, core, debug, effect, enemy, entity, gfx, input, item,
                        libdev, map, map_object, math, model, player, ring, save, script, sound, ui
src/sce/<library>/      Sony's SDK 1.6.x libraries, libc, libm, libgcc, crt0
include/                types.h (base types), common.h (shared constants), macro.inc (asm macros)
include/game/           one header per game subsystem (being filled: the per-file headers under
                        src/game still hold the game's types and prototypes)
include/sdk/            the SDK's and libc's public headers that game code includes
config/                 splat config, linker script template, symbols, SHA-1s, lint floors
tools/                  setup, extraction, build generation, checks, formatter, lint
docs/                   plan, unmatched functions, function names, compiler notes, ELF and
                        disc notes; docs/near_misses/ holds best attempts (not built)
asm/  baserom/  build/  tools/cc/  .venv/    generated or local, gitignored
```

## Conventions

The full rules are in [`AGENTS.md`](AGENTS.md); `tools/lint.py` checks the mechanical ones.

- **Names.** Functions are `Module_VerbNoun`; a static inline copy of code retail inlined is
  `<Function>Inline`. Types are PascalCase; globals, struct members, parameters and locals are
  snake_case, with no `g` prefix and no address, certainty or work-batch label. Unknowns stay
  honest placeholders: `func_<ADDR>`, `D_<ADDR>`, `unk_<offset>`, `pad_<offset>`.
- **Names are claims backed by evidence.** How sure each function's name is (0, a best guess, to
  3, clear evidence in the function itself) and why is recorded in one place,
  [`docs/FUNCTION_NAMES.md`](docs/FUNCTION_NAMES.md), which also logs every rename. Only this
  repository's code and the retail disc count; matching another game's decompilation does not.
  The names that came with the handover are all at certainty 0 until reviewed.
- **One declaration each.** A function has one prototype, in the header of the subsystem that
  defines it (`include/game/<subsystem>.h`); a global is defined in the unit that owns it and
  declared in that header; SDK functions are declared once in `include/sdk/`. The tree is not
  there yet: `tools/lint.py` counts the `extern`s and per-file headers that remain, and the
  counts may only fall.
- **Formatting.** Every `.c` and `.h` under `src/` and `include/` is laid out by
  `tools/format.py` (clang-format 21.1.8 behind a pre-pass that decides line breaks and blank
  lines from the tokens alone, then uncrustify for blank lines between statements); nothing is
  formatted by hand. Run `FORMAT_UNCRUSTIFY=1 .venv/bin/python tools/format.py` before
  committing; `--check` must pass.
- **Renaming.** `tools/rename.py OLD NEW --certainty N --evidence "..."` renames a function as a
  whole identifier in `src/`, `include/` and `config/symbol_addrs.txt`, and updates its row and
  the change log in `docs/FUNCTION_NAMES.md`. Rebuild afterwards.

### Spelled that way for the match

A few things look odd on purpose: the plain spelling compiles to different code. The categories
found so far, with one example each (the reasons are in [`docs/MATCHING.md`](docs/MATCHING.md)):

- File-local declarations that disagree with the callee's definition: retail callers passed an
  argument the callee does not take (`collision_ops.c` declares `entity_motion_op_b6b0` with a
  fourth `f32`), or saw another return type (`model_w46_i.c` declares `Actor_PlaySfx` as
  returning `s32`, which moves registers in the caller).
- Locals that are never read but hold stack space (`u8 reserved[0x80]` in `guard_stubs.c`).
- `volatile` and `__attribute__((aligned))` in a number of places. Most still lack a recorded
  reason; `tools/lint.py` counts the uncommented ones.
- Each of these carries a one-line comment saying why. Comments in the older `// match:` form
  are being reworded; several of them name a reason that a build shows is not one (see
  `docs/MATCHING.md`).

## Progress

After `./build.sh`, run `ninja progress` for the current counts from
`build/report.json`. The [game inventory](docs/NEAR_MISSES.md) and
[SDK inventory](docs/SDK_NEAR_MISSES.md) list every unmatched function.
The [plan](docs/PLAN.md) also covers the four VU1 microprograms in the
ELF's `.DVP.overlay` sections. Run `tools/progress.py --write` to generate
local pages under `docs/progress/`. Those pages are excluded from Git.

## Credits & Licence

MIT-licensed ([`LICENSE`](LICENSE)). Toolchain scripts and build architecture follow the `kfiv-decomp` and `ico` decompilation conventions; `tools/format.py`, `.clang-format`, `.uncrustify.cfg` and the inline-asm policy in `tools/lint.py` come from the Shadow Tower Abyss decompilation. No game assets or disc data are included.
