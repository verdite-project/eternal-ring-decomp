#!/usr/bin/env python3
"""Inspect Eternal Ring's unnamed ERDATA.BIN sector TOC from the user's disc.

    tools/extract_gamedata.py [path/to/disc.iso]

Reads ERDATA.BIN from the disc image (default: baserom/er_us.iso or ../Eternal Ring.iso)
and writes under build/gamedata/ (gitignored):

  files.txt     the archive's unnamed (sector_offset, sector_count) table
"""
import struct
import sys
from pathlib import Path

import pycdlib

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "gamedata"
ARCHIVE = "/ERDATA.BIN;1"
SECTOR_SIZE = 2048


def default_iso_path() -> Path:
    local = ROOT / "baserom" / "er_us.iso"
    if local.exists():
        return local
    sibling = ROOT.parent / "Eternal Ring.iso"
    if sibling.exists():
        return sibling
    return local


def main() -> int:
    iso_path = Path(sys.argv[1]) if len(sys.argv) > 1 else default_iso_path()
    if not iso_path.exists():
        print(f"no disc image at {iso_path}", file=sys.stderr)
        return 1

    iso = pycdlib.PyCdlib()
    iso.open(str(iso_path))
    try:
        rec = iso.get_record(iso_path=ARCHIVE)
        total_bytes = rec.get_data_length()
        total_sectors = total_bytes // SECTOR_SIZE
        with iso.open_file_from_iso(iso_path=ARCHIVE) as archive:
            toc_bytes = archive.read(64 * 1024)
    finally:
        iso.close()

    entries = []
    # Scan initial TOC sector region for valid (sector_offset, sector_count) pairs
    first_off, first_cnt = struct.unpack_from("<II", toc_bytes, 0)
    scan_limit = min(len(toc_bytes), max(2048, first_cnt * 8 if 0 < first_cnt < 8192 else 4096))
    for off in range(0, scan_limit, 8):
        sec_off, sec_cnt = struct.unpack_from("<II", toc_bytes, off)
        if sec_cnt == 0 and sec_off == 0:
            continue
        if sec_off + sec_cnt <= total_sectors and sec_cnt > 0:
            entries.append((off // 8, sec_off, sec_cnt, sec_cnt * SECTOR_SIZE))

    OUT.mkdir(parents=True, exist_ok=True)
    lines = [
        f"# ERDATA.BIN: {total_bytes:,} bytes ({total_sectors:,} sectors)",
        "# index\tsector_offset\tsector_count\tbyte_size",
    ]
    for idx, sec_off, sec_cnt, bsz in entries:
        lines.append(f"{idx:04d}\t0x{sec_off:06X}\t{sec_cnt:6d}\t{bsz:10d}")
    (OUT / "files.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {OUT / 'files.txt'} ({len(entries)} non-empty TOC slots in first {scan_limit} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
