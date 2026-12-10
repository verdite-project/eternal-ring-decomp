# The retail ELF: `SLUS_200.15`

Measured on the retail file with `readelf` (SHA-1 `6087a8cadb7538a849a4f5760502a39daa6a12af`,
the `SLUS_200.15` line of `config/sha1sums.txt`).

- **SHA-256:** `fd87861406402f113329a2b05d267528b8d51f48c20024239cf6d5b91c8e4a6d`
- **Size:** 2,485,924 bytes
- **Entry point:** `0x00100008` (`_start`, `src/sce/crt0.s`); `main` is at `0x001000C0`
- **Flags:** `0x20924001` (noreorder, 5900, eabi64, mips3)
- **Global pointer:** `0x00360B70` (`.reginfo` `ri_gp_value`)
- **Symbols:** none (stripped)

## The loadable segment

One `PT_LOAD`: file offset `0x1000`, address `0x00100000`, 2,475,024 bytes in the file
(`0x25C410`), 27,769,504 bytes in memory (`0x1A7BAA0`), read/write/execute. `build/er.rom` is
these file bytes; its SHA-1 is the `er.rom` line of `config/sha1sums.txt`.

## Sections

| # | name | address | file offset | size (bytes) | notes |
| ---: | --- | --- | --- | ---: | --- |
| 1 | `.text` | `0x00100000` | `0x001000` | 983,892 | game code from `0x001000C0`, the SDK and runtime from `0x001CE130` |
| 2 | `.vutext` | `0x001F0354` | `0x0F1354` | 0 | |
| 3 | `.reginfo` | `0x001F0354` | `0x25D494` | 24 | not loaded |
| 4 | `.data` | `0x001F0380` | `0x0F1380` | 1,450,992 | |
| 5 | `.vudata` | `0x00352770` | `0x253770` | 5,680 | |
| 6 | `.rodata` | `0x00353E00` | `0x254E00` | 19,736 | |
| 7 | `.lit4` | `0x00358B80` | `0x259B80` | 11,268 | float constants |
| 8 | `.sdata` | `0x0035B800` | `0x25C800` | 3,088 | gp-relative |
| 9 | `.sbss` | `0x0035C480` | | 236 | gp-relative, zero-filled |
| 10 | `.bss` | `0x0035C580` | | 25,294,112 | zero-filled; ends at `0x01B7BAA0` |
| 11 | `.vubss` | `0x01B7BAA0` | | 0 | |
| 12 | `.DVP.ovlytab` | | `0x25D4AC` | 48 | VU overlay table |
| 13 | `.DVP.ovlystrtab` | | `0x25D4DC` | 130 | |
| 14 | `.DVP.overlay..0x2000.625463.19.0` | | `0x25D55E` | 1,760 | VU1 microprogram for VU address `0x2000` |
| 15 | `.DVP.overlay..0x1000.625463.38.1` | | `0x25DC3E` | 1,336 | VU1 microprogram for `0x1000` |
| 16 | `.DVP.overlay..0x0.625463.59.2` | | `0x25E176` | 1,184 | VU1 microprogram for `0x0` |
| 17 | `.DVP.overlay..0x3000.625463.83.3` | | `0x25E616` | 1,168 | VU1 microprogram for `0x3000` |
| 18 | `.shstrtab` | | `0x25EAA6` | 261 | |

The four `.DVP.overlay` sections (5,448 bytes) lie outside the loadable segment; the build does
not reproduce them.

## SDK versions

`.data` holds the SDK libraries' version strings: `libgraph 1620`, `libkernl 1620`,
`libdma 1620`, `libpad 1630`, `libcdvd 1650`, `libmpeg 1620`, `libipu 1620`, `libsdr 1620`,
`libmc 1650` (SDK 1.6.2 to 1.6.5; `src/sce/README.md` lists their addresses).

## Disc files the ELF names

`cdrom0:\IOPRP165.IMG;1` and the nine IOP modules `cdrom0:\IOP\<name>.IRX;1` (`SIO2MAN`,
`PADMAN`, `MCMAN`, `MCSERV`, `LIBSD`, `MODMIDI`, `MODHSYN`, `SDRDRV`, `FSIOPSND`); `ERDATA.BIN`;
`VOICEALL`; the movies `AGETEC.PSS`, `EROPEN.PSS`, `ERDEMO.PSS`, `TEXT0.PSS`, `TEXT1.PSS`,
`STAFF.PSS`; and the format `cdrom0:\%s;1`. It does not name `DUMMY.OUT`.
