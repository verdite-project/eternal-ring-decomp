# Eternal Ring (`eternal-ring-decomp`) Roadmap

## Current Status

- [x] Retail disc extraction & SHA-1 verification (`SLUS_200.15`, `er.rom`, `SYSTEM.CNF`)
- [x] `splat 0.50.1` split across all defined ELF sections (`0 B` unknown bytes)
- [x] Period `ee-gcc` + `binutils-2.10-ee` + patched `ee-as 2.9` byte-matching build pipeline (`./build.sh` -> SHA-1 verified `build/er.ok`)
- [x] Sony SDK 1.6.x, `libc`, `libm`, `libgcc`, and `crt0` decompilation (`src/sce/`: `312` matched units, `740` functions / `85.44%` code)
- [x] Game subsystem C decompilation (`src/game/`: `778` matched units, `1,915` functions / `32.72%` code)
- [ ] Decompile remaining un-matched `src/game/` assembly functions (`915` functions / `~564 KB`) to byte-matching GNU C99
- [ ] Disassemble & document the 4 `.DVP.overlay` VU1 microprograms (`0x0`, `0x1000`, `0x2000`, `0x3000`)

## Memory Map (`SLUS_200.15`)

| Section | VMA | Size | File Offset | Notes |
| --- | --- | --- | --- | --- |
| `.text` | `0x00100000` | `0x0F0354` | `0x001000` | `crt0` (`0x00100008`), `main` (`0x001000C0`), game code, SDK 1.6.x (`0x001CE130+`) |
| `.vutext` | `0x001F0354` | `0x0` | `0x0F1354` | Empty |
| `.reginfo` | `0x001F0354` | `0x18` | `0x25D494` | `ri_gp_value = 0x00360B70` |
| `.data` | `0x001F0380` | `0x1623F0` | `0x0F1380` | Game tables, level/item/ring/enemy data, SDK version strings |
| `.vudata` | `0x00352770` | `0x1630` | `0x253770` | VU DMA / microcode packets |
| `.rodata` | `0x00353E00` | `0x4D18` | `0x254E00` | Strings, jump tables, read-only tables |
| `.lit4` | `0x00358B80` | `0x2C04` | `0x259B80` | Single-precision float constant pool |
| `.sdata` | `0x0035B800` | `0x0C10` | `0x25C800` | Small initialized data (`$gp`-relative) |
| `.sbss` | `0x0035C480` | `0x00EC` | `NOLOAD` | Small zero-initialized statics |
| `.bss` | `0x0035C580` | `0x181F520` | `NOLOAD` | Zero-initialized buffers (~24.1 MB), ending at `_end = 0x01B7BAA0` |
| `.vubss` | `0x01B7BAA0` | `0x0` | `NOLOAD` | Empty |
| `.DVP.overlay.*` (4x) | `0x00000000` | `0x1548` total | `0x25D55E..` | VU1 microcode overlays at VU offsets `0x0`, `0x1000`, `0x2000`, `0x3000` |

## SDK Versions Detected in `.data`

Unlike *King's Field IV* (SDK 2.2.0 / 2.2.4), *Eternal Ring* (`SLUS_200.15`, early 2000 launch window) embeds:
`libgraph 1620`, `libkernl 1620`, `libdma 1620`, `libpad 1630`, `libcdvd 1650`, `libmpeg 1620`, `libipu 1620`, `libsdr 1620`, `libmc 1650`, and `IOPRP165.IMG`.
