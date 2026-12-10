#!/usr/bin/env python3
"""Extract the boot ELF from the user's Eternal Ring disc.

    tools/extract_elf.py [path/to/disc.iso]
    tools/extract_elf.py --iso path/to/disc.iso

Writes baserom/us/SLUS_200.15 (the ELF, unchanged), baserom/us/SYSTEM.CNF, and
baserom/us/er.rom (the bytes of its one PT_LOAD segment, i.e. `objcopy -O binary`),
then checks them against config/sha1sums.txt.
Default image: baserom/er_us.iso (or ../Eternal Ring.iso if present).
"""
import argparse
import hashlib
import io
import struct
import sys
from pathlib import Path

import pycdlib

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "baserom" / "us"
ELF_NAME = "SLUS_200.15"


def sha1(b: bytes) -> str:
    return hashlib.sha1(b).hexdigest()


def load_sums() -> dict:
    sums = {}
    for line in (ROOT / "config" / "sha1sums.txt").read_text(encoding="utf-8").splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            digest, name = line.split()
            sums[name] = digest
    return sums


def rom_view(elf: bytes) -> bytes:
    """The PT_LOAD segment's file bytes (what objcopy -O binary writes)."""
    phoff, = struct.unpack_from("<I", elf, 0x1C)
    phnum, = struct.unpack_from("<H", elf, 0x2C)
    loads = []
    for i in range(phnum):
        p_type, p_off, _vaddr, _paddr, p_filesz = struct.unpack_from("<5I", elf, phoff + 32 * i)
        if p_type == 1:
            loads.append((p_off, p_filesz))
    if len(loads) != 1:
        sys.exit(f"expected one PT_LOAD segment, found {len(loads)}")
    off, size = loads[0]
    return elf[off:off + size]


def default_iso_path() -> Path:
    local = ROOT / "baserom" / "er_us.iso"
    if local.exists():
        return local
    sibling = ROOT.parent / "Eternal Ring.iso"
    if sibling.exists():
        return sibling
    return local


def main() -> None:
    parser = argparse.ArgumentParser(description="Extract SLUS_200.15 and er.rom from Eternal Ring ISO.")
    parser.add_argument("positional_iso", nargs="?", help="Path to Eternal Ring ISO")
    parser.add_argument("--iso", dest="flag_iso", help="Path to Eternal Ring ISO")
    args = parser.parse_args()
    iso_arg = args.flag_iso or args.positional_iso
    iso_path = Path(iso_arg) if iso_arg else default_iso_path()
    if not iso_path.exists():
        sys.exit(f"disc image not found: {iso_path}")
    iso = pycdlib.PyCdlib()
    iso.open(str(iso_path))
    files = {}
    for name in (ELF_NAME, "SYSTEM.CNF"):
        buf = io.BytesIO()
        iso.get_file_from_iso_fp(buf, iso_path=f"/{name};1")
        files[name] = buf.getvalue()
    iso.close()
    files["er.rom"] = rom_view(files[ELF_NAME])

    sums = load_sums()
    OUT.mkdir(parents=True, exist_ok=True)
    ok = True
    for name, data in files.items():
        (OUT / name).write_bytes(data)
        want = sums.get(name)
        got = sha1(data)
        status = "OK" if want == got else ("UNCHECKED" if want is None else "MISMATCH")
        ok &= status != "MISMATCH"
        print(f"{status:9s} {got}  baserom/us/{name}")
    if not ok:
        sys.exit("SHA-1 mismatch: this is not the USA retail disc (SLUS-20015)")


if __name__ == "__main__":
    main()
