# The disc (`SLUS-20015`)

## Files

ISO 9660, 2,264,496 sectors of 2,048 bytes (4,637,687,808 bytes). Measured with pycdlib on the
retail image (`SYSTEM.CNF` and `SLUS_200.15` have the SHA-1s in `config/sha1sums.txt`).

| file | LSN | bytes | what it is |
| --- | ---: | ---: | --- |
| `SYSTEM.CNF` | 1,100,000 | 58 | boot config: `BOOT2 = cdrom0:\SLUS_200.15;1`, `VER = 1.00`, `VMODE = NTSC` |
| `SLUS_200.15` | 1,100,001 | 2,485,924 | the EE program ([ELF_ANATOMY_REPORT.md](ELF_ANATOMY_REPORT.md)) |
| `IOPRP165.IMG` | 1,101,215 | 98,901 | IOP replacement image the game reboots the IOP with |
| `IOP/FSIOPSND.IRX` | 1,101,264 | 47,553 | IOP module |
| `IOP/LIBSD.IRX` | 1,101,288 | 24,909 | IOP module |
| `IOP/MCMAN.IRX` | 1,101,301 | 82,021 | IOP module |
| `IOP/MCSERV.IRX` | 1,101,342 | 5,865 | IOP module |
| `IOP/MODHSYN.IRX` | 1,101,345 | 36,997 | IOP module |
| `IOP/MODMIDI.IRX` | 1,101,364 | 19,557 | IOP module |
| `IOP/PADMAN.IRX` | 1,101,374 | 42,613 | IOP module |
| `IOP/SDRDRV.IRX` | 1,101,395 | 6,865 | IOP module |
| `IOP/SIO2MAN.IRX` | 1,101,399 | 8,317 | IOP module |
| `ERDATA.BIN` | 1,101,404 | 432,832,512 | the game's data archive (below); `hw_init.c` searches for it at boot |
| `VOICE/VOICEALL.ADX` | 1,312,748 | 467,734,528 | voice audio; starts with the bytes `SShd` |
| `AGETEC.PSS` | 1,541,134 | 6,766,596 | movie |
| `EROPEN.PSS` | 1,544,439 | 60,620,804 | movie |
| `ERDEMO.PSS` | 1,574,040 | 55,721,988 | movie |
| `TEXT0.PSS` | 1,601,249 | 110,051,332 | movie (played by `movie_slots.c`) |
| `TEXT1.PSS` | 1,654,986 | 88,752,132 | movie (played by `movie_slots.c`) |
| `STAFF.PSS` | 1,698,323 | 85,770,244 | movie (played by `movie_slots.c`) |
| `DUMMY.OUT` | 1,740,204 | 1,073,741,824 | 1 GiB; the ELF does not name it; not zero-filled |

## `ERDATA.BIN`

The archive starts with an unnamed table of little-endian `(u32 sector_offset, u32
sector_count)` pairs, groups of them separated by zero pairs; each entry starts where the one
before it ends (the first entries are `(0, 1312)`, `(1312, 816)`, `(2128, 368)`, `(0, 0)`,
`(2496, 880)`). `tools/extract_gamedata.py` writes the table from your own disc to
`build/gamedata/files.txt` (not committed).
