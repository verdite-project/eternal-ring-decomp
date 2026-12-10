#!/usr/bin/env python3
"""Semantic-first progress & readability scanner for er-decomp on Windows.

    tools/update_progress_win.py [--clang-results PATH]

Computes honest progress against the full 3,609-function SLUS_200.15 catalog
(config/functions_catalog.json synced with config/symbol_addrs.txt):
  - Quarantined Sony SDK 1.6 (src/sce/) uses its verified baseline counts.
  - Game C99 files under src/game/ are verified with host Clang (-std=gnu99)
    and tools/lint_readability.py; clean compiling files count toward
    semantic_verified_code / matched_code / complete_units.
  - Refreshes build/readability.json, docs/progress/summary.json, and
    docs/progress/badge-*.json (plus README.md progress table if tagged).
"""
from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor
import datetime
import glob
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))

import lint_readability  # noqa: E402
import readability_scan  # noqa: E402

DECOMP_MODE = ROOT / "config" / "decomp_mode.json"
CATALOG_PATH = ROOT / "config" / "functions_catalog.json"
OVERRIDES_PATH = ROOT / "config" / "semantic_overrides.json"
SYMBOL_ADDRS = ROOT / "config" / "symbol_addrs.txt"
READABILITY_OUT = ROOT / "build" / "readability.json"
DOCS_DIR = ROOT / "docs" / "progress"
SUMMARY_OUT = DOCS_DIR / "summary.json"
README_PATH = ROOT / "README.md"

SYMBOL_RE = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$")
AUTO_FUNC_RE = re.compile(r"^(?:func|sub)_[0-9A-Fa-f]{8}$")
AUTO_DATA_RE = re.compile(r"^(?:D|jtbl)_[0-9A-Fa-f]{8}$")
FUNC_DEF_RE = re.compile(
    r"^(?:(?:static|inline|extern)\s+)*(?:const\s+|volatile\s+)*"
    r"[A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*(?:\([^;{}]*\)[^;{}]*)*\)\s*\{",
    re.M,
)
STRUCT_RE = re.compile(r"(?:typedef\s+)?struct\s+(\w*)\s*\{([^{}]*)\}\s*(\w*)\s*;", re.S)
FIELD_DECL_RE = re.compile(r"^\s*(?:const\s+|volatile\s+)*([A-Za-z_]\w*(?:\s*\*+)?)\s+([^;]+);", re.M)


def find_clang() -> str | None:
    found = shutil.which("clang")
    if found:
        return found
    winget = Path(os.environ.get("LOCALAPPDATA", "")) / "Microsoft" / "WinGet" / "Packages"
    candidates = [
        *glob.glob(str(winget / "*" / "mingw64" / "bin" / "clang.exe")),
        r"C:\Program Files\LLVM\bin\clang.exe",
    ]
    for cand in candidates:
        if cand and os.path.isfile(cand):
            return cand
    return None


def pct(part: int | float, whole: int | float) -> float:
    return (100.0 * part / whole) if whole else 0.0


def badge_json(label: str, value: float) -> dict:
    r = round(value, 1)
    color = (
        "red" if r < 25
        else "orange" if r < 50
        else "yellow" if r < 75
        else "yellowgreen" if r < 100
        else "brightgreen"
    )
    return {"schemaVersion": 1, "label": label, "message": f"{r:.1f}%", "color": color}


def parse_symbols() -> tuple[dict[str, int], dict[int, str], dict[int, str]]:
    name_to_addr: dict[str, int] = {}
    func_addr_to_name: dict[int, str] = {}
    data_addr_to_name: dict[int, str] = {}
    if not SYMBOL_ADDRS.is_file():
        return name_to_addr, func_addr_to_name, data_addr_to_name
    for line in SYMBOL_ADDRS.read_text(encoding="utf-8", errors="replace").splitlines():
        m = SYMBOL_RE.match(line)
        if not m:
            continue
        name, addr, rest = m.group(1), int(m.group(2), 16), m.group(3)
        name_to_addr[name] = addr
        if "type:func" in rest:
            func_addr_to_name[addr] = name
        elif not rest.strip() or "//" in rest:
            data_addr_to_name[addr] = name
    return name_to_addr, func_addr_to_name, data_addr_to_name


def scan_structs_from_headers() -> list[dict]:
    rows: list[dict] = []
    for hdr in sorted((ROOT / "src" / "game").rglob("*.h")):
        text = re.sub(r"//[^\n]*|/\*.*?\*/", "", hdr.read_text(encoding="utf-8", errors="replace"), flags=re.S)
        for tag, body, typedef_name in STRUCT_RE.findall(text):
            name = typedef_name or tag
            if not name:
                continue
            fields = 0
            named = 0
            padding = 0
            for fm in FIELD_DECL_RE.finditer(body):
                for part in fm.group(2).split(","):
                    ident = part.strip().lstrip("*")
                    ident = re.split(r"[\[:=]", ident, maxsplit=1)[0].strip()
                    if not ident:
                        continue
                    if readability_scan.PADDING.match(ident):
                        padding += 1
                    else:
                        fields += 1
                        if not readability_scan.UNKNOWN.match(ident):
                            named += 1
            if fields > 0:
                rows.append({"name": name, "fields": fields, "named_fields": named, "padding_fields": padding})
    return rows


def run_clang_checks(clang_exe: str, game_c_paths: list[Path]) -> dict[str, bool]:
    incs = [f"-I{ROOT / 'include'}", f"-I{ROOT / 'src' / 'game'}"] + [
        f"-I{d}" for d in sorted((ROOT / "src" / "sce").iterdir()) if d.is_dir()
    ]

    def check_one(c_path: Path) -> tuple[str, bool]:
        rel = c_path.relative_to(ROOT).as_posix()
        cmd = [
            clang_exe,
            "-std=gnu99",
            "-fsyntax-only",
            "-Wno-everything",
            *incs,
            str(c_path),
        ]
        rc = subprocess.call(cmd, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        return rel, (rc == 0)

    with ThreadPoolExecutor(max_workers=min(12, os.cpu_count() or 4)) as ex:
        return dict(ex.map(check_one, game_c_paths))


def extract_defined_funcs(c_path: Path) -> list[str]:
    _, code = lint_readability.read_code(str(c_path))
    defs: list[str] = []
    for dm in FUNC_DEF_RE.finditer(code):
        fn_name = dm.group(1)
        if fn_name in ("if", "while", "for", "switch", "else"):
            continue
        defs.append(fn_name)
    return defs


def load_mode_info() -> tuple[str, str]:
    mode = "semantic"
    verify_label = "Semantic C99 + Oracle"
    if DECOMP_MODE.is_file():
        cfg = json.loads(DECOMP_MODE.read_text(encoding="utf-8"))
        mode = cfg.get("mode", mode)
        verify_label = cfg.get("verify_label", verify_label)
    return mode, verify_label


def count_oracle_overrides() -> int:
    if not OVERRIDES_PATH.is_file():
        return 0
    data = json.loads(OVERRIDES_PATH.read_text(encoding="utf-8"))
    return len(data.get("functions", []))


def compute_global_measures(prev_measures: dict, data_addr_to_name: dict[int, str]) -> tuple[int, int]:
    prev_tot = int(prev_measures.get("total_globals", 0))
    prev_named = int(prev_measures.get("named_globals", 0))
    named_in_sym = sum(1 for n in data_addr_to_name.values() if not AUTO_DATA_RE.match(n))
    return (prev_tot or max(4087, named_in_sym), max(prev_named, named_in_sym))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--clang-results", type=Path, help="Optional JSON mapping relative .c path -> bool")
    args = ap.parse_args()

    if not CATALOG_PATH.is_file():
        raise SystemExit(f"{CATALOG_PATH.relative_to(ROOT)} not found")

    mode, verify_label = load_mode_info()
    catalog = json.loads(CATALOG_PATH.read_text(encoding="utf-8"))
    _, func_addr_to_name, data_addr_to_name = parse_symbols()

    # Preserve existing readability baseline (e.g. total_globals / named_globals from ELF scan)
    prev_readability_measures: dict = {}
    if READABILITY_OUT.is_file():
        prev_readability_measures = json.loads(READABILITY_OUT.read_text(encoding="utf-8")).get("measures", {})
    elif SUMMARY_OUT.is_file():
        prev_readability_measures = json.loads(SUMMARY_OUT.read_text(encoding="utf-8")).get("readability", {})

    # Index catalog functions and refresh current names from config/symbol_addrs.txt
    game_fn_lookup: dict[str, dict] = {}
    game_catalog_funcs: list[dict] = []
    sce_catalog_funcs: list[dict] = []

    for entry in catalog.get("functions", []):
        fn = dict(entry)
        vaddr_str = fn.get("vaddr")
        if vaddr_str:
            vaddr_int = int(vaddr_str, 16)
            live_name = func_addr_to_name.get(vaddr_int, fn["name"])
        else:
            live_name = fn["name"]
        fn["live_name"] = live_name
        fn["is_named"] = not AUTO_FUNC_RE.match(live_name)
        if fn["category"] == "game":
            game_catalog_funcs.append(fn)
            game_fn_lookup[fn["name"]] = fn
            game_fn_lookup[live_name] = fn
        else:
            sce_catalog_funcs.append(fn)

    game_c_paths = sorted((ROOT / "src" / "game").rglob("*.c"))
    sce_c_paths = sorted((ROOT / "src" / "sce").rglob("*.c"))

    if args.clang_results and args.clang_results.is_file():
        clang_ok_map: dict[str, bool] = json.loads(args.clang_results.read_text(encoding="utf-8"))
    else:
        clang_exe = find_clang()
        if not clang_exe:
            raise SystemExit("[progress-win] clang.exe not found on PATH or WinGet packages")
        clang_ok_map = run_clang_checks(clang_exe, game_c_paths)

    # Scan authored src/game/*.c units
    authored_game_units: list[dict] = []
    verified_func_ids: set[int] = set()
    authored_unit_names: set[str] = set()
    total_lines = 0
    total_authored_funcs = 0
    total_authored_bytes = 0
    clean_files = 0
    total_lint = 0

    for c_path in game_c_paths:
        rel = c_path.relative_to(ROOT).as_posix()
        unit_name = rel[:-2]  # keep e.g. src/game/... -> matches game/... below
        short_unit = unit_name[len("src/"):] if unit_name.startswith("src/") else unit_name
        authored_unit_names.add(short_unit)

        raw = c_path.read_text(encoding="utf-8", errors="replace")
        total_lines += raw.count("\n")

        defs = extract_defined_funcs(c_path)
        matched_entries: list[dict] = []
        seen_idx: set[int] = set()
        for fn_name in defs:
            cat_fn = game_fn_lookup.get(fn_name)
            if cat_fn is not None and id(cat_fn) not in seen_idx:
                seen_idx.add(id(cat_fn))
                matched_entries.append(cat_fn)

        file_findings = list(lint_readability.findings(str(c_path)))
        total_lint += len(file_findings)
        clang_ok = clang_ok_map.get(rel, False)
        is_verified = clang_ok and len(file_findings) == 0

        if not file_findings:
            clean_files += 1

        code_total = sum(e["size"] for e in matched_entries)
        named_cnt = sum(1 for e in matched_entries if e["is_named"])
        named_bytes = sum(e["size"] for e in matched_entries if e["is_named"])

        total_authored_funcs += len(matched_entries)
        total_authored_bytes += code_total

        if is_verified:
            for e in matched_entries:
                verified_func_ids.add(id(e))

        authored_game_units.append({
            "category": "game",
            "name": short_unit,
            "code_total": code_total,
            "code_matched": code_total if is_verified else 0,
            "code_named": named_bytes,
            "data_total": 0,
            "data_matched": 0,
            "functions_total": len(matched_entries),
            "functions_matched": len(matched_entries) if is_verified else 0,
            "functions_named": named_cnt,
            "authored_functions": len(matched_entries),
            "complete": is_verified,
            "fuzzy": 100.0 if is_verified else 0.0,
            "status": "Semantic C99" if is_verified else ("Lint issue" if clang_ok else "Compile err"),
        })

    advisory_header_lint = 0
    for h_path in sorted((ROOT / "src" / "game").rglob("*.h")):
        if h_path.name == "common.h":
            continue
        advisory_header_lint += len(list(lint_readability.findings(str(h_path))))

    # Remaining unauthored game gap units (excluding any already implemented semantically)
    remaining_gap_units: list[dict] = []
    for g in catalog.get("game_gap_units", []):
        if g["name"] in authored_unit_names:
            continue
        g_fns = [game_fn_lookup.get(fn_name) for fn_name in g.get("functions", [])]
        g_fns = [e for e in g_fns if e is not None]
        # If every function in a gap unit is now covered elsewhere, skip it
        remaining_fns = [e for e in g_fns if id(e) not in verified_func_ids]
        if g_fns and not remaining_fns:
            continue
        rem_total = sum(e["size"] for e in remaining_fns) if g_fns else g["code_total"]
        rem_named = sum(1 for e in remaining_fns if e["is_named"])
        rem_named_bytes = sum(e["size"] for e in remaining_fns if e["is_named"])
        remaining_gap_units.append({
            "category": "game",
            "name": g["name"] if g["name"].startswith("asm/") else f"asm/{g['name']}",
            "code_total": rem_total,
            "code_matched": 0,
            "code_named": rem_named_bytes,
            "data_total": g.get("data_total", 0),
            "data_matched": 0,
            "functions_total": len(remaining_fns) if g_fns else g["functions_total"],
            "functions_matched": 0,
            "functions_named": rem_named,
            "authored_functions": 0,
            "complete": False,
            "fuzzy": 0.0,
            "status": "ASM",
        })

    # Compute Game category totals from full catalog + verification results
    game_base = next(c["measures"] for c in catalog["baseline_categories"] if c["id"] == "game")
    game_total_code = int(game_base["total_code"])
    game_total_funcs = int(game_base["total_functions"])
    game_total_data = int(game_base["total_data"])
    game_matched_data = int(game_base["matched_data"])
    game_complete_data = int(game_base["complete_data"])

    game_verified_code = sum(e["size"] for e in game_catalog_funcs if id(e) in verified_func_ids)
    game_verified_funcs = sum(1 for e in game_catalog_funcs if id(e) in verified_func_ids)
    game_named_code = sum(e["size"] for e in game_catalog_funcs if e["is_named"])
    game_named_funcs = sum(1 for e in game_catalog_funcs if e["is_named"])
    game_complete_units = sum(1 for u in authored_game_units if u["complete"])
    game_data_units_cnt = sum(1 for d in catalog.get("data_units", []) if d["category"] == "game")
    game_total_units = max(
        int(game_base["total_units"]),
        len(authored_game_units) + len(remaining_gap_units) + game_data_units_cnt,
    )

    game_measures = {
        "complete_code": game_verified_code,
        "complete_code_percent": round(pct(game_verified_code, game_total_code), 4),
        "complete_data": game_complete_data,
        "complete_data_percent": round(pct(game_complete_data, game_total_data), 4),
        "complete_units": game_complete_units,
        "fuzzy_match_percent": round(pct(game_verified_code, game_total_code), 4),
        "matched_code": game_verified_code,
        "matched_code_percent": round(pct(game_verified_code, game_total_code), 4),
        "matched_data": game_matched_data,
        "matched_data_percent": round(pct(game_matched_data, game_total_data), 4),
        "matched_functions": game_verified_funcs,
        "matched_functions_percent": round(pct(game_verified_funcs, game_total_funcs), 4),
        "named_code": game_named_code,
        "named_functions": game_named_funcs,
        "total_code": game_total_code,
        "total_data": game_total_data,
        "total_functions": game_total_funcs,
        "total_units": game_total_units,
    }

    # Preserve SCE baseline (quarantined SDK 1.6)
    sce_base = next(c["measures"] for c in catalog["baseline_categories"] if c["id"] == "sce")
    sce_total_code = int(sce_base["total_code"])
    sce_total_funcs = int(sce_base["total_functions"])
    sce_matched_code = int(sce_base["matched_code"])
    sce_complete_code = int(sce_base["complete_code"])
    sce_matched_funcs = int(sce_base["matched_functions"])
    sce_total_data = int(sce_base["total_data"])
    sce_matched_data = int(sce_base["matched_data"])
    sce_complete_data = int(sce_base["complete_data"])
    sce_complete_units = int(sce_base["complete_units"])
    sce_total_units = int(sce_base["total_units"])
    sce_named_code = sum(e["size"] for e in sce_catalog_funcs if e["is_named"])
    sce_named_funcs = sum(1 for e in sce_catalog_funcs if e["is_named"])

    sce_measures = {
        "complete_code": sce_complete_code,
        "complete_code_percent": round(pct(sce_complete_code, sce_total_code), 4),
        "complete_data": sce_complete_data,
        "complete_data_percent": round(pct(sce_complete_data, sce_total_data), 4),
        "complete_units": sce_complete_units,
        "fuzzy_match_percent": round(float(sce_base.get("fuzzy_match_percent", pct(sce_matched_code, sce_total_code))), 4),
        "matched_code": sce_matched_code,
        "matched_code_percent": round(pct(sce_matched_code, sce_total_code), 4),
        "matched_data": sce_matched_data,
        "matched_data_percent": round(pct(sce_matched_data, sce_total_data), 4),
        "matched_functions": sce_matched_funcs,
        "matched_functions_percent": round(pct(sce_matched_funcs, sce_total_funcs), 4),
        "named_code": sce_named_code,
        "named_functions": sce_named_funcs,
        "total_code": sce_total_code,
        "total_data": sce_total_data,
        "total_functions": sce_total_funcs,
        "total_units": sce_total_units,
    }

    tot_code = game_total_code + sce_total_code
    tot_funcs = game_total_funcs + sce_total_funcs
    tot_data = game_total_data + sce_total_data
    matched_code = game_verified_code + sce_matched_code
    complete_code = game_verified_code + sce_complete_code
    matched_funcs = game_verified_funcs + sce_matched_funcs
    matched_data = game_matched_data + sce_matched_data
    complete_data = game_complete_data + sce_complete_data
    complete_units = game_complete_units + sce_complete_units
    total_units = game_total_units + sce_total_units
    oracle_verified_funcs = count_oracle_overrides()

    overall_measures = {
        "complete_code": complete_code,
        "complete_code_percent": round(pct(complete_code, tot_code), 4),
        "complete_data": complete_data,
        "complete_data_percent": round(pct(complete_data, tot_data), 4),
        "complete_units": complete_units,
        "fuzzy_match_percent": round(pct(matched_code, tot_code), 4),
        "matched_code": matched_code,
        "matched_code_percent": round(pct(matched_code, tot_code), 4),
        "matched_data": matched_data,
        "matched_data_percent": round(pct(matched_data, tot_data), 4),
        "matched_functions": matched_funcs,
        "matched_functions_percent": round(pct(matched_funcs, tot_funcs), 4),
        "named_code": game_named_code + sce_named_code,
        "named_functions": game_named_funcs + sce_named_funcs,
        "oracle_verified_functions": oracle_verified_funcs,
        "semantic_verified_code": game_verified_code,
        "semantic_verified_functions": game_verified_funcs,
        "total_code": tot_code,
        "total_data": tot_data,
        "total_functions": tot_funcs,
        "total_units": total_units,
    }

    # Update readability.json
    src_measures = readability_scan.source_measures(game_c_paths)
    struct_rows = scan_structs_from_headers()
    total_globals, named_globals = compute_global_measures(prev_readability_measures, data_addr_to_name)
    readability_measures = {
        "total_structs": len(struct_rows),
        "recovered_structs": sum(1 for r in struct_rows if r["named_fields"] == r["fields"]),
        "total_fields": sum(r["fields"] for r in struct_rows),
        "named_fields": sum(r["named_fields"] for r in struct_rows),
        "padding_fields": sum(r["padding_fields"] for r in struct_rows),
        **src_measures,
        "total_globals": total_globals,
        "named_globals": named_globals,
    }
    READABILITY_OUT.parent.mkdir(parents=True, exist_ok=True)
    READABILITY_OUT.write_text(
        json.dumps({"measures": readability_measures, "structs": struct_rows}, indent=1) + "\n",
        encoding="utf-8",
    )

    # Assemble summary unit rows (SCE quarantine summary + authored game units + remaining gaps)
    sce_unit_rows: list[dict] = []
    for su in catalog.get("sce_units", []):
        if su["code_total"] == 0 and su["data_total"] == 0:
            continue
        sce_unit_rows.append({
            "category": "sce",
            "name": su["name"],
            "code_total": su["code_total"],
            "code_matched": su["code_matched"],
            "code_named": su["code_matched"],
            "data_total": su["data_total"],
            "data_matched": su["data_matched"],
            "functions_total": su["functions_total"],
            "functions_matched": su["functions_matched"],
            "functions_named": su["functions_matched"],
            "complete": su["complete"],
            "fuzzy": 100.0 if su["complete"] else 0.0,
            "status": "Quarantined" if su["complete"] else "ASM",
        })

    units_out = authored_game_units + remaining_gap_units + sce_unit_rows
    authored_summary = {
        "files": len(game_c_paths) + len(sce_c_paths),
        "lines": total_lines,
        "functions": total_authored_funcs,
        "code_bytes": total_authored_bytes,
        "clean_files": clean_files,
        "lint_findings": total_lint,
    }

    summary = {
        "game": "Eternal Ring",
        "elf": "SLUS_200.15",
        "mode": mode,
        "verify": verify_label,
        "generated": datetime.datetime.now(datetime.timezone.utc).date().isoformat(),
        "measures": overall_measures,
        "categories": [
            {"id": "game", "name": "Game", "measures": game_measures},
            {"id": "sce", "name": "SDK and runtime libraries", "measures": sce_measures},
        ],
        "authored_c": authored_summary,
        "readability": readability_measures,
        "units": units_out,
    }

    DOCS_DIR.mkdir(parents=True, exist_ok=True)
    SUMMARY_OUT.write_text(json.dumps(summary, indent=1) + "\n", encoding="utf-8")

    badges = {
        "badge-code.json": badge_json("code", pct(matched_code, tot_code)),
        "badge-functions.json": badge_json("functions", pct(matched_funcs, tot_funcs)),
        "badge-sce.json": badge_json("sce", pct(sce_matched_code, sce_total_code)),
        "badge-game.json": badge_json("game", pct(game_verified_code, game_total_code)),
        "badge-named.json": badge_json("game named", pct(game_named_funcs, game_total_funcs)),
        "badge-structs.json": badge_json(
            "structs recovered",
            pct(readability_measures["recovered_structs"], readability_measures["total_structs"]),
        ),
    }
    for bname, bobj in badges.items():
        (DOCS_DIR / bname).write_text(json.dumps(bobj, indent=1) + "\n", encoding="utf-8")

    print(
        f"[progress-win] mode={mode} ({verify_label}): "
        f"game={game_verified_code:,}/{game_total_code:,} B ({pct(game_verified_code, game_total_code):.2f}%, {game_verified_funcs}/{game_total_funcs} fns), "
        f"overall={pct(matched_code, tot_code):.2f}%, "
        f"structs={readability_measures['recovered_structs']}/{readability_measures['total_structs']}, "
        f"oracle_overrides={oracle_verified_funcs}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
