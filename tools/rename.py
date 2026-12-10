#!/usr/bin/env python3
"""Rename a game function everywhere and record it in docs/FUNCTION_NAMES.md.

    tools/rename.py OLD NEW --certainty N --evidence "..."   [--dry-run]

- replaces OLD as a whole identifier in every tracked file under src/, include/ and in
  config/symbol_addrs.txt (when OLD is a func_<ADDR> placeholder that has no entry there, NEW
  is added to the game section in address order);
- updates the function's row in docs/FUNCTION_NAMES.md (adds one for a new name, removes it
  when NEW is a func_<ADDR> placeholder) and the certainty counts;
- appends a change-log row: date, address, old -> new with certainties, evidence;
- lists what still mentions OLD: docs, README and the like, and identifiers that contain it.

NEW = OLD changes only the certainty and evidence. Certainty: 3 = clear from the function
itself; 2 = from its callers/callees or the game data it reads; 1 = subsystem clear, role
guessed; 0 = best guess. Evidence is one sentence from this repository's code or the disc.
Rebuild and run the gate afterwards.
"""
import argparse
import datetime
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SYMBOLS = "config/symbol_addrs.txt"
NAMES = "docs/FUNCTION_NAMES.md"
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
PLACEHOLDER = re.compile(r"func_([0-9A-F]{8})")
SYM_LINE = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$")
ROW = re.compile(r"^\| `([0-9A-F]{8})` \| (\w+) \| (\d) \| (.*) \|$")


def tracked(*prefixes):
    """Tracked files under the prefixes, plus untracked ones git does not ignore (a new unit
    not added yet)."""
    out = ""
    for extra in ([], ["--others", "--exclude-standard"]):
        out += subprocess.run(["git", "ls-files", "-z", *extra, "--", *prefixes], cwd=ROOT,
                              capture_output=True, check=True).stdout.decode()
    return [p for p in out.split("\0") if p and os.path.isfile(os.path.join(ROOT, p))
            and not os.path.islink(os.path.join(ROOT, p))]


def read(rel):
    with open(os.path.join(ROOT, rel), "rb") as f:
        return f.read().decode("latin-1")


def write(rel, text):
    path = os.path.join(ROOT, rel)
    mode = os.stat(path).st_mode
    with open(path, "wb") as f:
        f.write(text.encode("latin-1"))
    os.chmod(path, mode)


def address_of(name):
    m = PLACEHOLDER.fullmatch(name)
    if m:
        return int(m.group(1), 16)
    for line in read(SYMBOLS).splitlines():
        s = SYM_LINE.match(line)
        if s and s.group(1) == name and "type:func" in s.group(3):
            return int(s.group(2), 16)
    return None


def add_symbol(text, name, addr):
    """Insert `name = addr; // type:func` into the game section in address order."""
    lines = text.split("\n")
    start = next(i for i, l in enumerate(lines) if l.startswith("// game:"))
    at = len(lines)
    for i in range(start + 1, len(lines)):
        s = SYM_LINE.match(lines[i])
        if s and int(s.group(2), 16) > addr:
            at = i
            break
    else:
        while at > start + 1 and not lines[at - 1].strip():
            at -= 1
    lines.insert(at, f"{name} = 0x{addr:08X}; // type:func")
    return "\n".join(lines)


def update_names(text, old, new, addr, certainty, evidence):
    lines = text.split("\n")
    rows = [i for i, l in enumerate(lines) if ROW.match(l)]
    old_row = next((i for i in rows if ROW.match(lines[i]).group(2) == old), None)
    old_cert = ROW.match(lines[old_row]).group(3) if old_row is not None else "-"
    row = f"| `{addr:08X}` | {new} | {certainty} | {evidence} |"
    if old_row is not None:
        if PLACEHOLDER.fullmatch(new):
            del lines[old_row]
        else:
            lines[old_row] = row
    elif not PLACEHOLDER.fullmatch(new):
        head = next(i for i, l in enumerate(lines) if l.startswith("## Functions"))
        at = next((i for i in rows if i > head and int(ROW.match(lines[i]).group(1), 16) > addr), None)
        if at is None:
            at = max([i for i in rows if i > head], default=head + 3) + 1
        lines.insert(at, row)
    # change log: after the last row of the table under "## Change log"
    log = next(i for i, l in enumerate(lines) if l.startswith("## Change log"))
    end = log + 1
    while end < len(lines) and not lines[end].startswith("| ---"):
        end += 1
    end += 1
    while end < len(lines) and lines[end].startswith("|"):
        end += 1
    change = f"`{old}` {old_cert} -> `{new}` {certainty if not PLACEHOLDER.fullmatch(new) else '-'}"
    lines.insert(end, f"| {datetime.date.today().isoformat()} | `{addr:08X}` | {change} | {evidence} |")
    # certainty counts
    counts = {str(c): 0 for c in range(4)}
    head = next(i for i, l in enumerate(lines) if l.startswith("## Functions"))
    for l in lines[head:]:
        m = ROW.match(l)
        if m:
            counts[m.group(3)] += 1
    for i, l in enumerate(lines):
        m = re.match(r"^\| ([0-3]) \| (.*) \| \d+ \|$", l)
        if m:
            lines[i] = f"| {m.group(1)} | {m.group(2)} | {counts[m.group(1)]} |"
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("old")
    ap.add_argument("new")
    ap.add_argument("--certainty", type=int, required=True, choices=range(4))
    ap.add_argument("--evidence", required=True)
    ap.add_argument("--dry-run", action="store_true", help="report, change nothing")
    args = ap.parse_args()
    old, new = args.old, args.new
    if not IDENT.fullmatch(old) or not IDENT.fullmatch(new):
        sys.exit("rename.py: names must be C identifiers")
    if "|" in args.evidence or "\n" in args.evidence:
        sys.exit("rename.py: evidence is one line without '|'")
    if PLACEHOLDER.fullmatch(new) and address_of(old) != int(new[5:], 16):
        sys.exit(f"rename.py: {new} is not the address of {old}")
    addr = address_of(old)
    if addr is None:
        sys.exit(f"rename.py: {old} is neither a func_<ADDR> placeholder nor a function in {SYMBOLS}")

    files = [f for f in tracked("src", "include") if f.endswith((".c", ".h", ".s", ".inc"))] + [SYMBOLS]
    texts = {f: read(f) for f in files}
    word = re.compile(r"\b%s\b" % re.escape(old))
    uses = {f: len(word.findall(t)) for f, t in texts.items() if word.search(t)}
    if new != old:
        clash = [f for f, t in texts.items() if re.search(r"\b%s\b" % re.escape(new), t)]
        if clash:
            sys.exit(f"rename.py: {new} already exists ({', '.join(clash[:5])})")
        if not uses:
            sys.exit(f"rename.py: {old} appears nowhere in src/, include/ or {SYMBOLS}")

    print(f"{old} (0x{addr:08X}) -> {new}: {sum(uses.values())} uses in {len(uses)} files")
    if args.dry_run:
        for f, n in sorted(uses.items()):
            print(f"  {f}: {n}")
        return 0

    if new != old:
        for f in uses:
            write(f, word.sub(new, texts[f]))
        if SYMBOLS not in uses and not PLACEHOLDER.fullmatch(new):
            write(SYMBOLS, add_symbol(read(SYMBOLS), new, addr))
        if PLACEHOLDER.fullmatch(new):  # back to a placeholder: drop its symbol line
            write(SYMBOLS, "\n".join(l for l in read(SYMBOLS).split("\n")
                                     if not (SYM_LINE.match(l) and SYM_LINE.match(l).group(1) == new)))
    write(NAMES, update_names(read(NAMES), old, new, addr, args.certainty, args.evidence))

    # what still mentions the old name
    left = []
    for f in tracked():
        if f == NAMES or not f.endswith((".md", ".txt", ".c", ".h", ".py", ".sh", ".yaml", ".in")):
            continue
        for n, line in enumerate(read(f).split("\n"), 1):
            if old in line and old != new:
                left.append(f"{f}:{n}: {line.strip()[:120]}")
    if left:
        print("still mentions the old name (fix by hand where it means this function):")
        print("\n".join("  " + l for l in left))
    print(f"updated {len(uses)} files and {NAMES}; now rebuild and run the gate")
    return 0


if __name__ == "__main__":
    sys.exit(main())
