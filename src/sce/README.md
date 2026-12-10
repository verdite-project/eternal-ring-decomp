# Sony PlayStation 2 SDK & Runtime Libraries (`SLUS_200.15`)

*Eternal Ring* (USA NTSC-U, `SLUS-20015`, 2000) links Sony PlayStation 2 SDK 1.6.x archives rather than the SDK 2.2.x release used by *King's Field IV* and *ICO*.

## Embedded SDK Version Strings (`.data`)

| Address | Library String | Version |
| --- | --- | --- |
| `0x00351210` | `PsIIlibgraph1620` | `libgraph` 1.6.2 |
| `0x00351260` | `PsIIlibkernl1620` | `libkernl` 1.6.2 |
| `0x003512C0` | `PsIIlibdma  1620` | `libdma` 1.6.2 |
| `0x00351340` | `PsIIlibpad  1630` | `libpad` 1.6.3 |
| `0x003513C0` | `PsIIlibcdvd 1650` | `libcdvd` 1.6.5 |
| `0x003514E0` | `PsIIlibmpeg 1620` | `libmpeg` 1.6.2 |
| `0x00351F10` | `PsIIlibipu  1620` | `libipu` 1.6.2 |
| `0x00351F90` | `PsIIlibsdr  1620` | `libsdr` 1.6.2 |
| `0x00351FF8` | `PsIIlibmc   1650` | `libmc` 1.6.5 |

## Disc IOP Image & Modules

- `IOPRP165.IMG` (`98,901` bytes)
- `IOP/SIO2MAN.IRX`, `IOP/PADMAN.IRX`, `IOP/MCMAN.IRX`, `IOP/MCSERV.IRX`, `IOP/LIBSD.IRX`, `IOP/MODMIDI.IRX`, `IOP/MODHSYN.IRX`, `IOP/SDRDRV.IRX`, `IOP/FSIOPSND.IRX`
