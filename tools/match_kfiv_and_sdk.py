#!/usr/bin/env python3
"""Relocation-masked SDK matcher and KFIV cross-reference analyzer for Eternal Ring.

    tools/match_kfiv_and_sdk.py                  write docs/KFIV_CROSS_MATCH_REPORT.md only
    tools/match_kfiv_and_sdk.py --write-symbols  also update config/symbol_addrs.txt with
                                                 proven SDK/CRT names + verified entry points

Follows the "Earn the Name" law:
  - Only verified Sony SDK / CRT symbols (from PS2_Macro / ps2_analyzer / .rodata strings /
    relocation-masked SDK signatures) and proven entry points (_start, main) are written to
    config/symbol_addrs.txt.
  - King's Field IV (kfiv-decomp) lineage overlaps are documented in
    docs/KFIV_CROSS_MATCH_REPORT.md for human/AI review without guessing game symbols.
"""
from __future__ import annotations

from collections import defaultdict
import argparse
import json
import re
import struct
from pathlib import Path

try:
    from elftools.elf.elffile import ELFFile
except ImportError:
    ELFFile = None

ROOT = Path(__file__).resolve().parent.parent
PS2_ROOT = ROOT.parent.parent.parent
ER_DECOMP_SYMBOLS = ROOT.parent / "decomp" / "symbols.json"
ER_SDK_AUDIT = ROOT.parent / "decomp" / "docs" / "sdk_binding_audit.json"
SDK_SIG_DB = PS2_ROOT / "utilities" / "PS2_Macro" / "sce_sdk22_masked_signatures.json"
KFIV_ROOT = PS2_ROOT / "games" / "King's Field 4" / "kfiv-decomp"
ELF_PATH = ROOT / "baserom" / "us" / "SLUS_200.15"
SYMBOL_ADDRS = ROOT / "config" / "symbol_addrs.txt"
REPORT_MD = ROOT / "docs" / "KFIV_CROSS_MATCH_REPORT.md"

VALID_IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
GLABEL_RE = re.compile(r"^glabel\s+(\S+)\s*$", re.MULTILINE)
C_STR_RE = re.compile(r'"((?:[^"\\]|\\.)*)"')


def load_elf_text(elf_path: Path) -> tuple[int, bytes, bytes]:
    if ELFFile is not None:
        with elf_path.open("rb") as f:
            elf = ELFFile(f)
            text = elf.get_section_by_name(".text")
            rodata = elf.get_section_by_name(".rodata")
            return text["sh_addr"], text.data(), (rodata.data() if rodata else b"")
    data = elf_path.read_bytes()
    e_shoff, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<I10xHHH", data, 32)
    shdrs = [struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = data[shdrs[e_shstrndx][4]:shdrs[e_shstrndx][4] + shdrs[e_shstrndx][5]]
    secs = {}
    for sh in shdrs:
        end = shstr.find(b"\x00", sh[0])
        name = shstr[sh[0]:end].decode("utf-8", "replace")
        secs[name] = (sh[3], data[sh[4]:sh[4] + sh[5]])
    return secs[".text"][0], secs[".text"][1], secs.get(".rodata", (0, b""))[1]


def parse_splat_glabels(asm_dir: Path) -> set[str]:
    names: set[str] = set()
    for p in asm_dir.glob("text*.s"):
        names.update(GLABEL_RE.findall(p.read_text(encoding="utf-8", errors="replace")))
    return names


def match_masked_sdk_sigs(tbase: int, tdata: bytes) -> list[tuple[int, str, str]]:
    if not SDK_SIG_DB.exists():
        return []
    doc = json.loads(SDK_SIG_DB.read_text(encoding="utf-8"))
    sigs = doc.get("signatures", [])
    if not sigs:
        return []
    twords = struct.unpack(f"<{len(tdata) // 4}I", tdata[: len(tdata) // 4 * 4])
    idx: dict[int, list[int]] = {}
    for i, w in enumerate(twords):
        idx.setdefault(w, []).append(i)
    hits: list[tuple[int, str, str]] = []
    for sig in sigs:
        words = sig.get("words", [])
        masks = sig.get("masks", [])
        name = sig.get("name", "")
        if not words or len(words) != len(masks) or not VALID_IDENT.match(name):
            continue
        anc = next((k for k, m in enumerate(masks) if m == 0xFFFFFFFF and words[k] != 0), None)
        if anc is None:
            continue
        matched = []
        for pos in idx.get(words[anc], []):
            st = pos - anc
            if st < 0 or st + len(words) > len(twords):
                continue
            if all((twords[st + k] & masks[k]) == (words[k] & masks[k]) for k in range(len(words))):
                matched.append(tbase + st * 4)
        if len(matched) == 1:
            hits.append((matched[0], name, "masked_sdk22"))
    return hits


def collect_verified_sdk_symbols(tbase: int, tsize: int, tdata: bytes) -> list[tuple[int, str, str]]:
    found: dict[int, tuple[str, str]] = {}
    used_names: set[str] = {"_start", "main"}

    if ER_DECOMP_SYMBOLS.exists():
        sym_doc = json.loads(ER_DECOMP_SYMBOLS.read_text(encoding="utf-8"))
        for va_hex, info in sorted(sym_doc.get("functions", {}).items(), key=lambda kv: int(kv[0], 16)):
            addr = int(va_hex, 16)
            if not (tbase <= addr < tbase + tsize) or (addr & 3) != 0:
                continue
            raw_name = info.get("name", "")
            status = info.get("status", "")
            if status not in ("sdk_quarantined", "crt_quarantined"):
                continue
            clean = raw_name.split("::", 1)[-1]
            if (
                not clean
                or clean.startswith(("internal_sub_", "sub_", "entry_", "TODO"))
                or clean == "sceVu0MemReadQ"
                or not VALID_IDENT.match(clean)
                or clean in used_names
            ):
                continue
            found[addr] = (clean, status)
            used_names.add(clean)

    for addr, name, src in collect_klib_syscalls(tbase, tdata):
        if addr not in found and name not in used_names:
            found[addr] = (name, src)
            used_names.add(name)

    for addr, name, src in collect_verified_sdk_wrappers(tbase, tdata, found):
        if addr not in found and name not in used_names:
            found[addr] = (name, src)
            used_names.add(name)

    for addr, name, src in match_masked_sdk_sigs(tbase, tdata):
        if addr >= 0x001CE130 and addr not in found and name not in used_names:
            found[addr] = (name, src)
            used_names.add(name)

    return [(addr, name, src) for addr, (name, src) in sorted(found.items())]


def _read_u32(tbase: int, tdata: bytes, va: int) -> int | None:
    off = va - tbase
    if 0 <= off <= len(tdata) - 4:
        return struct.unpack_from("<I", tdata, off)[0]
    return None


def _has_jal_to(tbase: int, tdata: bytes, fn_va: int, n_words: int, target_va: int) -> bool:
    jal_word = 0x0C000000 | ((target_va >> 2) & 0x03FFFFFF)
    for k in range(n_words):
        if _read_u32(tbase, tdata, fn_va + k * 4) == jal_word:
            return True
    return False


def collect_klib_syscalls(tbase: int, tdata: bytes) -> list[tuple[int, str, str]]:
    """Recover Sony PS2 EE Kernel syscall names from `klib` 4-instruction stubs in 0x001CFD40..0x001D0600."""
    klib_path = KFIV_ROOT / "src" / "sce" / "libkernl" / "klib.s"
    if not klib_path.exists():
        return []

    by_num: dict[int, list[str]] = defaultdict(list)
    for line in klib_path.read_text(encoding="utf-8", errors="ignore").splitlines():
        m = re.match(r"^\s*KCALL\s+([A-Za-z_][A-Za-z0-9_]*)\s*,\s*(-?\d+)", line)
        if m:
            by_num[int(m.group(2))].append(m.group(1))

    # SDK 1.6.x raw alarm syscalls wrapped by SetAlarm/ReleaseAlarm in intr.c
    sdk16_extras = {24: ["_SetAlarm"], 25: ["_ReleaseAlarm"], -30: ["_iSetAlarm"], -31: ["_iReleaseAlarm"]}
    for k, names in sdk16_extras.items():
        by_num.setdefault(k, []).extend(names)

    seen_num: dict[int, int] = defaultdict(int)
    results: list[tuple[int, str, str]] = []
    for va in range(0x001CFD40, 0x001D0600, 0x10):
        w0 = _read_u32(tbase, tdata, va)
        w1 = _read_u32(tbase, tdata, va + 4)
        w2 = _read_u32(tbase, tdata, va + 8)
        w3 = _read_u32(tbase, tdata, va + 12)
        if (
            w0 is not None
            and (w0 & 0xFFFF0000) == 0x24030000  # addiu $3, $0, IMM
            and w1 == 0x0000000C                  # syscall
            and w2 == 0x03E00008                  # jr $31
            and w3 == 0x00000000                  # nop
        ):
            imm = w0 & 0xFFFF
            num = imm - 0x10000 if imm >= 0x8000 else imm
            occ = seen_num[num]
            seen_num[num] += 1
            cands = by_num.get(num, [])
            if occ < len(cands):
                results.append((va, cands[occ], "sdk_quarantined"))
    return results


def collect_verified_sdk_wrappers(
    tbase: int,
    tdata: bytes,
    found: dict[int, tuple[str, str]],
) -> list[tuple[int, str, str]]:
    """Verify exact Sony libkernl / libdev / fileio / sif wrappers by machine instruction / call target."""
    out: list[tuple[int, str, str]] = []
    intr_wrappers = [
        (0x001D0950, "DisableIntc", 0x001CFEB0),
        (0x001D09B8, "EnableIntc", 0x001CFEA0),
        (0x001D0A20, "DisableDmac", 0x001CFED0),
        (0x001D0A88, "EnableDmac", 0x001CFEC0),
        (0x001D0B60, "ReleaseAlarm", 0x001CFEF0),
        (0x001D0BC8, "iEnableIntc", 0x001CFF00),
        (0x001D0BE8, "iDisableIntc", 0x001CFF10),
        (0x001D0C08, "iEnableDmac", 0x001CFF20),
        (0x001D0C28, "iDisableDmac", 0x001CFF30),
        (0x001D0C48, "iSetAlarm", 0x001CFF40),
        (0x001D0C68, "iReleaseAlarm", 0x001CFF50),
    ]
    for va, name, callee in intr_wrappers:
        if _has_jal_to(tbase, tdata, va, 24, callee):
            out.append((va, name, "sdk_quarantined"))

    # sceFsReset (0x001D2BA0): lui $3, 0x35; daddu $2, $0, $0; jr $31; sw $0, 0x1284($3)
    if [_read_u32(tbase, tdata, 0x001D2BA0 + 4 * k) for k in range(4)] == [0x3C030035, 0x0000102D, 0x03E00008, 0xAC601284]:
        out.append((0x001D2BA0, "sceFsReset", "sdk_quarantined"))

    # sceSifLoadModule (0x001D3770 -> jal _sceSifLoadModule with a3=0) & sceSifLoadElfPart (0x001D3880 -> jal _sceSifLoadElfPart with a3=1)
    if _has_jal_to(tbase, tdata, 0x001D3770, 8, 0x001D3590) and _read_u32(tbase, tdata, 0x001D377C) == 0x0000382D:
        out.append((0x001D3770, "sceSifLoadModule", "sdk_quarantined"))
    if _has_jal_to(tbase, tdata, 0x001D3880, 8, 0x001D3790) and _read_u32(tbase, tdata, 0x001D388C) == 0x24070001:
        out.append((0x001D3880, "sceSifLoadElfPart", "sdk_quarantined"))

    # sceDevVu0Reset (0x001D5218) & sceDevVu1Reset (0x001D56C8): cfc2.ni $2,$vi28; ori $2,$2,(0x2|0x200); ctc2.ni $2,$vi28
    if [_read_u32(tbase, tdata, 0x001D5218 + 4 * k) for k in range(3)] == [0x4842E000, 0x34420002, 0x48C2E000]:
        out.append((0x001D5218, "sceDevVu0Reset", "sdk_quarantined"))
    if [_read_u32(tbase, tdata, 0x001D56C8 + 4 * k) for k in range(3)] == [0x4842E000, 0x34420200, 0x48C2E000]:
        out.append((0x001D56C8, "sceDevVu1Reset", "sdk_quarantined"))

    return out


def scan_kfiv_lineage(rodata: bytes) -> dict:
    info = {
        "kfiv_present": KFIV_ROOT.exists(),
        "kfiv_sce_count": 0,
        "kfiv_game_count": 0,
        "shared_sdk_symbols": [],
        "shared_rodata_strings": [],
    }
    if not KFIV_ROOT.exists():
        return info

    kfiv_syms_path = KFIV_ROOT / "config" / "symbol_addrs.txt"
    kfiv_sce: set[str] = set()
    kfiv_game: set[str] = set()
    in_game = False
    for line in kfiv_syms_path.read_text(encoding="utf-8", errors="replace").splitlines():
        if line.startswith("// game:"):
            in_game = True
        m = re.match(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*0x([0-9A-Fa-f]+)\s*;", line)
        if not m:
            continue
        if in_game:
            kfiv_game.add(m.group(1))
        else:
            kfiv_sce.add(m.group(1))
    info["kfiv_sce_count"] = len(kfiv_sce)
    info["kfiv_game_count"] = len(kfiv_game)

    # Extract ASCII literals from Eternal Ring .rodata
    er_strings = {
        m.group(0).decode("ascii", errors="ignore")
        for m in re.finditer(rb"[\x20-\x7e]{4,}", rodata)
    }

    kfiv_strings: dict[str, list[str]] = {}
    for sub in ("game", "sce"):
        sdir = KFIV_ROOT / "src" / sub
        for cpath in sorted(sdir.rglob("*.c")):
            rel = cpath.relative_to(KFIV_ROOT).as_posix()
            txt = cpath.read_text(encoding="utf-8", errors="replace")
            for s in C_STR_RE.findall(txt):
                if len(s) >= 4 and s in er_strings and rel not in kfiv_strings.get(s, ()):
                    kfiv_strings.setdefault(s, []).append(rel)

    info["kfiv_sce_names"] = kfiv_sce
    info["shared_rodata_strings"] = sorted((s, files) for s, files in kfiv_strings.items())
    return info


def write_symbol_addrs(sdk_entries: list[tuple[int, str, str]]) -> None:
    existing_game_lines: list[str] = []
    if SYMBOL_ADDRS.exists():
        raw_lines = SYMBOL_ADDRS.read_text(encoding="utf-8", errors="replace").splitlines()
        if "// game:" in raw_lines:
            idx = raw_lines.index("// game:")
            existing_game_lines = [l for l in raw_lines[idx + 1:] if l.strip()]

    lines = [
        "// Symbols for SLUS_200.15 (Eternal Ring, USA retail).",
        "// Keep game symbols in strict ascending address order after \"// game:\".",
        "// Populated by tools/match_kfiv_and_sdk.py using verified SDK/CRT matches only.",
        "",
        "// sce",
        "_start = 0x00100008; // type:func",
        "",
    ]
    for addr, name, src in sdk_entries:
        if addr == 0x00100008:
            continue
        lines.append(f"{name} = 0x{addr:08X}; // type:func ({src})")
    lines.append("")
    lines.append("// game:")
    if existing_game_lines:
        lines.extend(existing_game_lines)
    else:
        lines.append("main = 0x001000C0; // type:func")
    lines.append("")
    SYMBOL_ADDRS.write_text("\n".join(lines), encoding="utf-8")


def write_cross_match_report(
    sdk_entries: list[tuple[int, str, str]],
    kfiv_info: dict,
    glabels: set[str],
    tbase: int,
    tsize: int,
) -> None:
    kfiv_sce_names = kfiv_info.get("kfiv_sce_names", set())
    er_names = {name for _, name, _ in sdk_entries}
    shared_sdk = sorted(er_names & kfiv_sce_names)
    audit_sids = []
    if ER_SDK_AUDIT.exists():
        audit_doc = json.loads(ER_SDK_AUDIT.read_text(encoding="utf-8"))
        audit_sids = audit_doc.get("sif_rpc_sid_audit", [])

    lines = [
        "# Eternal Ring (`SLUS_200.15`) vs. King's Field IV (`kfiv-decomp`) Cross-Match Report",
        "",
        "Generated by `tools/match_kfiv_and_sdk.py` under the strict **Earn-the-Name** rule",
        "(no speculative game function names are auto-assigned to `config/symbol_addrs.txt`).",
        "",
        "## Summary",
        "",
        f"- **Target Boot ELF:** `SLUS_200.15` (`.text` `0x{tbase:08X}..0x{tbase + tsize:08X}`, `{tsize:,}` bytes)",
        f"- **Splat `.text` labels currently split:** `{len(glabels):,}`",
        f"- **Verified Sony SDK / CRT functions recovered:** `{len(sdk_entries):,}`",
        f"- **Reference `kfiv-decomp` symbols scanned:** `{kfiv_info['kfiv_sce_count']:,}` SCE/libc/libm + `{kfiv_info['kfiv_game_count']:,}` game",
        f"- **Verified SDK/CRT symbol names shared with `kfiv-decomp`:** `{len(shared_sdk):,}` *(SDK 1.6.x vs SDK 2.2.x)*",
        f"- **Exact `.rodata` string literals shared with `kfiv-decomp/src/game/`:** `{len(kfiv_info['shared_rodata_strings']):,}`",
        f"- **SIF RPC Service IDs (`0x8000xxxx`) detected in `SLUS_200.15`:** `{len(audit_sids):,}`",
        "",
        "## Shared Verified Sony SDK / CRT Symbols",
        "",
        "These SDK/CRT routines exist in both `SLUS_200.15` (SDK 1.6.2–1.6.5) and `kfiv-decomp` (SDK 2.2.x):",
        "",
        "| Address (`SLUS_200.15`) | Symbol | Source |",
        "| :--- | :--- | :--- |",
    ]
    for addr, name, src in sdk_entries:
        if name in kfiv_sce_names:
            lines.append(f"| `0x{addr:08X}` | `{name}` | `{src}` |")

    lines.extend([
        "",
        "## Shared `.rodata` String Literals (`kfiv-decomp/src/game/` vs. `SLUS_200.15`)",
        "",
        "| Literal String | `kfiv-decomp` Reference TU(s) |",
        "| :--- | :--- |",
    ])
    for s, files in kfiv_info["shared_rodata_strings"][:60]:
        safe_s = s.replace("|", "\\|")
        lines.append(f"| `{safe_s}` | `{', '.join(files)}` |")

    if audit_sids:
        lines.extend([
            "",
            "## Detected SIF RPC Service IDs (`SLUS_200.15`)",
            "",
            "| Service ID | Service | Callsite(s) |",
            "| :--- | :--- | :--- |",
        ])
        for row in audit_sids:
            cs = ", ".join(f"`{c}`" for c in row.get("callsites", []))
            lines.append(f"| `{row.get('sid')}` | {row.get('service')} | {cs} |")

    REPORT_MD.parent.mkdir(parents=True, exist_ok=True)
    REPORT_MD.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--write-symbols", action="store_true", help="Update config/symbol_addrs.txt")
    args = parser.parse_args()

    if not ELF_PATH.exists():
        raise SystemExit(f"Missing {ELF_PATH}; run tools/extract_elf.py first")

    tbase, tdata, rodata = load_elf_text(ELF_PATH)
    sdk_entries = collect_verified_sdk_symbols(tbase, len(tdata), tdata)
    glabels = parse_splat_glabels(ROOT / "asm") if (ROOT / "asm").exists() else set()
    kfiv_info = scan_kfiv_lineage(rodata)

    if args.write_symbols:
        write_symbol_addrs(sdk_entries)
        print(f"Updated {SYMBOL_ADDRS.relative_to(ROOT)}: _start, main, and {len(sdk_entries)} verified SDK/CRT symbols")

    write_cross_match_report(sdk_entries, kfiv_info, glabels, tbase, len(tdata))
    print(f"Wrote {REPORT_MD.relative_to(ROOT)} ({len(sdk_entries)} SDK/CRT, {len(kfiv_info['shared_rodata_strings'])} shared .rodata strings)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
