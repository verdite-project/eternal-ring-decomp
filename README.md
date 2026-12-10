# eternal-ring-decomp

A byte-for-byte matching decompilation of **Eternal Ring** (FromSoftware, 2000) for the PlayStation 2 (`SLUS_200.15`, USA NTSC-U v1.00). The goal is clean, human-readable GNU C99 source in `src/` that compiles and links with the period Emotion Engine toolchain back to the exact SHA-1-verified bytes of the retail executable (`build/er.ok`).

Compilers: the game is built with `ee-gcc 2.9-ee-991111-01` (`-O2 -G 8`); most Sony SDK units with `ee-gcc 2.9-ee-990721`; libc/libm/libgcc, libvu0 and `sifrpc_ops` with `ee-gcc 2.9-ee-991111-01` (`-G 0`). `ee-gcc 2.96` is used only for its SCE `ee-as 2.10` (libvu0, `sifrpc_ops`); see `tools/compile_c.sh`; the link is GNU `ld 2.10` built from source (`tools/setup.sh`).

**Status (measured 2026-12-10, `ninja progress` on a clean build):** `1,090` matched & linked units (`392,812 / 977,084` code bytes, `40.20%`): `778` `src/game/` C units (`1,915 / 2,830` functions, `274,296 / 838,368` bytes, `32.72%`) plus `312` `src/sce/` SDK/CRT units (`740 / 779` functions, `118,516 / 138,716` bytes, `85.44%`).

> No game data is in this repository. You supply your own disc image (`Eternal Ring.iso`); `tools/extract_elf.py` extracts `SLUS_200.15` and `er.rom` and verifies their SHA-1 digests.

## Quickstart

**Linux / WSL2 prerequisites (Ubuntu/Debian — path must not contain spaces):**
```sh
sudo dpkg --add-architecture i386 && sudo apt update
sudo apt install -y libc6:i386 libstdc++6:i386 build-essential flex bison curl git python3-venv binutils-mips-linux-gnu
```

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
| `tools/lint_symbols.py` & `tools/lint_readability.py` | Enforces naming and code-clarity checks |

## Layout

```text
config/    er.us.yaml, er.us.ld.in, sha1sums.txt, symbol_addrs.txt
include/   macro.inc
src/       Matched GNU C99 / EE assembly sources:
             src/sce/   Sony SDK 1.6.x, libc, libm, libgcc, crt0
             src/game/  Game subsystems (collision, core, debug, effect, enemy, entity, gfx, input,
                        item, libdev, map, map_object, math, model, player, ring, save, script, sound, ui)
tools/     Period compiler setup, carver, splitter, Ninja generator, SHA-1 verifier, linters & extraction scripts
docs/      Roadmap, ELF anatomy, game data notes, function index
asm/  baserom/  build/  tools/cc/  .venv/    generated or local, gitignored
```

## Progress

See [`docs/ROADMAP.md`](docs/ROADMAP.md). `ninja progress` (after `./build.sh`) prints the current numbers from the objdiff report (`build/report.json`); `tools/progress.py --write` writes the pages to `docs/progress/`, which is not committed.

## Credits & Licence

MIT-licensed ([`LICENSE`](LICENSE)). Toolchain scripts and build architecture follow the `kfiv-decomp` and `ico` decompilation conventions. No game assets or disc data are included.
