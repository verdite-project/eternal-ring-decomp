#!/usr/bin/env python3
"""Windows verification runner for er-b4b-decomp (baserom SHA-1, symbol/readability lint, Clang syntax check).

    tools/build_win.py [path/to/Eternal Ring.iso] [--carve]

Checks:
  baserom SHA-1 -> lint_symbols -> lint_readability -> parallel clang -std=gnu99 syntax check.
"""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor
import glob
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
_VENV_PY = ROOT / ".venv" / ("Scripts/python.exe" if sys.platform == "win32" else "bin/python")
PY = str(_VENV_PY) if _VENV_PY.exists() else sys.executable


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


def baserom_sha1_ok() -> bool:
    """Return True if all files in config/sha1sums.txt exist in baserom/us and match SHA-1."""
    sums_path = ROOT / "config" / "sha1sums.txt"
    if not sums_path.exists():
        return False

    verified: list[tuple[str, str]] = []
    for raw_line in sums_path.read_text(encoding="utf-8").splitlines():
        line = raw_line.split("#", 1)[0].strip()
        if not line:
            continue
        want_digest, name = line.split()
        target = ROOT / "baserom" / "us" / name
        if not target.exists():
            return False
        got_digest = hashlib.sha1(target.read_bytes()).hexdigest()
        if got_digest != want_digest:
            print(f"MISMATCH  {got_digest}  baserom/us/{name} (expected {want_digest})")
            return False
        verified.append((got_digest, name))

    if not verified:
        return False
    for digest, name in verified:
        print(f"OK        {digest}  baserom/us/{name} (cached)")
    return True


def run(cmd: list[str], label: str) -> None:
    print(f"[build_win] {label}: {' '.join(cmd)}")
    rc = subprocess.call(cmd, cwd=ROOT)
    if rc != 0:
        raise SystemExit(f"[build_win] FAILED ({rc}): {label}")


def is_semantic_mode() -> bool:
    cfg_path = ROOT / "config" / "decomp_mode.json"
    if cfg_path.is_file():
        cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
        return cfg.get("mode") == "semantic"
    return False


def main() -> int:
    reextract = "--reextract" in sys.argv[1:]
    force_carve = "--carve" in sys.argv[1:]
    iso_args = [a for a in sys.argv[1:] if not a.startswith("--")][:1]

    if not reextract and baserom_sha1_ok():
        print("[build_win] baserom/us SHA-1 verified (cached; pass --reextract to re-extract from ISO)")
    else:
        run([PY, "tools/extract_elf.py", *iso_args], "extract_elf")

    semantic = is_semantic_mode() and (ROOT / "config" / "functions_catalog.json").is_file() and not force_carve
    if not semantic:
        has_ee_gcc = (ROOT / "tools" / "cc" / "ee-gcc2.9-991111" / "ee-gcc").exists()
        has_authored_c = any((ROOT / "src").rglob("*.c"))
        asm_ready = (ROOT / "asm" / "text.s").exists()
        if has_ee_gcc or not (asm_ready and has_authored_c):
            run([PY, "tools/carve.py"], "carve")
            run([PY, "tools/split.py"], "split")
        run([PY, "tools/tu_scan.py"], "tu_scan")
    else:
        print("[build_win] semantic mode: skipping ee-gcc carve/split (using config/functions_catalog.json)")

    run([PY, "tools/lint_symbols.py"], "lint_symbols")
    run([PY, "tools/lint_readability.py"], "lint_readability summary")

    hdrs = [str(p.relative_to(ROOT)) for p in sorted((ROOT / "src" / "game").rglob("*.h"))]
    srcs = [str(p.relative_to(ROOT)) for p in sorted((ROOT / "src" / "game").rglob("*.c"))]
    if srcs:
        out = subprocess.run([PY, "tools/lint_readability.py", *srcs], cwd=ROOT, capture_output=True, text=True)
        if out.stdout.strip():
            print(out.stdout.strip())
            raise SystemExit("[build_win] FAILED: lint_readability reported findings in .c files")
        if out.returncode != 0:
            raise SystemExit(f"[build_win] FAILED ({out.returncode}): lint_readability")
    if hdrs:
        hout = subprocess.run([PY, "tools/lint_readability.py", *hdrs], cwd=ROOT, capture_output=True, text=True)
        hlines = [l for l in hout.stdout.splitlines() if l.strip()]
        if hlines:
            print(f"[build_win] note: {len(hlines)} advisory header lint hints (run lint_readability.py on src/game/*.h to inspect)")

    clang = find_clang()
    if not clang:
        raise SystemExit("[build_win] FAILED: clang not found on PATH or WinGet packages")

    incs = ["-Iinclude", "-Isrc/game"] + [f"-I{d.as_posix()}" for d in sorted((ROOT / "src" / "sce").iterdir()) if d.is_dir()]

    def compile_one(src_rel: str) -> tuple[str, int, str]:
        cmd = [
            clang,
            "-std=gnu99",
            "-fsyntax-only",
            "-Wall",
            "-Wextra",
            "-Wno-unused-parameter",
            "-Wno-sign-compare",
            "-Wno-missing-field-initializers",
            "-Wno-unused-function",
            "-Wno-parentheses",
            "-Wno-unused-variable",
            "-Wno-implicit-function-declaration",
            "-Wno-incompatible-function-pointer-types",
            "-Wno-int-conversion",
            "-Wno-pointer-to-int-cast",
            "-Wno-int-to-pointer-cast",
            "-Wno-void-pointer-to-int-cast",
            "-Wno-incompatible-library-redeclaration",
            "-Wno-builtin-requires-header",
            *incs,
            src_rel,
        ]
        res = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
        return Path(src_rel).as_posix(), res.returncode, res.stderr

    with ThreadPoolExecutor(max_workers=min(12, os.cpu_count() or 4)) as ex:
        results = list(ex.map(compile_one, srcs))

    clang_map: dict[str, bool] = {}
    failed: list[tuple[str, str]] = []
    for rel, rc, stderr in results:
        clang_map[rel] = (rc == 0)
        if rc != 0:
            failed.append((rel, stderr))

    print(f"[build_win] clang C99 syntax check: {len(srcs) - len(failed)}/{len(srcs)} passed")
    if failed:
        for rel, err in failed[:10]:
            print(f"FAIL {rel}:\n{err}")
        raise SystemExit(f"[build_win] FAILED: {len(failed)} C files failed clang compilation")

    results_path = ROOT / "build" / "clang_results.json"
    results_path.parent.mkdir(parents=True, exist_ok=True)
    results_path.write_text(json.dumps(clang_map, indent=1) + "\n", encoding="utf-8")

    run([PY, "tools/update_progress_win.py", "--clang-results", str(results_path)], "update_progress_win")
    print("[build_win] ALL CHECKS PASSED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
