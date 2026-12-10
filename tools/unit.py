#!/usr/bin/env python3
"""Make, merge and check translation units with INCLUDE_ASM lines.

    tools/unit.py merge <out.c> <frag.c> <frag.c> ...
        Join C units that sit in one retail unit into <out.c>: their text in
        address order, an INCLUDE_ASM line for every retail function between
        them, the #include lines merged at the top. The fragments other than
        <out.c> are deleted. Duplicate declarations are left for you to fold
        (C allows a repeated extern or prototype, not a repeated typedef).
    tools/unit.py new <out.c> <start> <end>
        A unit of INCLUDE_ASM lines only, for the functions in [start, end)
        (hex addresses; both must be function boundaries outside every unit).
    tools/unit.py check <file.c>
        Compile one unit and compare it with retail: a verdict per function
        (C or asm) with the first differing instruction, then each data
        section. Works before the unit is in the build. Exit 0 = identical.
    tools/unit.py funcs <start> <end>
        The retail functions in [start, end) and the section pieces each owns.

Positions come from asm/funcs/index.txt (tools/disasm.py) and, for merge, from
the last build (build/er.us.yaml and tools/carve.py's objects): run
./build.sh first.
"""
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lib_layout import (Obj, bases_from, load_gp, load_retail,  # noqa: E402
                        load_symbols)

ROOT = Path(__file__).resolve().parent.parent
INDEX = ROOT / "asm/funcs/index.txt"
YAML = ROOT / "build/er.us.yaml"
RETAIL_ELF = ROOT / "baserom/us/SLUS_200.15"
ROM_BASE = 0x00100000
TEXT_END = 0x001F0354
INCLUDE_ASM = re.compile(r"^\s*INCLUDE_ASM\(\s*(\w+)\s*\)\s*;", re.M)
INCLUDE = re.compile(r'^\s*#\s*include\s+[<"][^>"]+[>"].*$', re.M)


def index():
    """[(start, end, name, pieces)] in address order."""
    if not INDEX.exists():
        sys.exit("asm/funcs/index.txt missing: run ./build.sh")
    out = []
    for line in INDEX.read_text().splitlines():
        if line.startswith("#") or not line.strip():
            continue
        p = line.split()
        out.append((int(p[0], 16), int(p[1], 16), p[2], " ".join(p[3:])))
    return out


def text_units():
    """[(start, type, name)] of the .text subsegments of the last build."""
    if not YAML.exists():
        sys.exit("build/er.us.yaml missing: run ./build.sh")
    out = []
    for m in re.finditer(r"- \[0x([0-9A-F]+), (\w+), ([\w/]+)\]", YAML.read_text()):
        a = int(m.group(1), 16) + ROM_BASE
        if a >= TEXT_END:
            break
        out.append((a, m.group(2), m.group(3)))
    return out


def rel(path):
    return str(Path(path).resolve().relative_to(ROOT))


def text_range(src):
    """[start, end) of a C unit's .text in retail, from the last build."""
    name = src[len("src/"):].rsplit(".", 1)[0]
    starts = [a for a, t, n in text_units() if n == name and t == "c"]
    if not starts:
        sys.exit(f"{src}: not in build/er.us.yaml (not a C unit of the last build?)")
    o = Obj(str(ROOT / "build/carve" / (src + ".o")), src)
    return starts[0], starts[0] + o.secs[".text"][1]


def split_header(text):
    """(leading comment block, #include lines, rest) of a C file."""
    m = re.match(r"\s*(/\*.*?\*/\s*\n|(?://[^\n]*\n)+)", text, re.S)
    head = m.group(1) if m else ""
    rest = text[m.end():] if m else text
    incs = [l.strip() for l in INCLUDE.findall(rest)]
    rest = INCLUDE.sub("", rest)
    return head, incs, rest.strip("\n")


def merge(out, frags):
    out = rel(out)
    frags = [rel(f) for f in frags]
    ranges = sorted((text_range(f), f) for f in frags)
    funcs = index()
    units = text_units()
    blocks, includes, head = [], [], None
    for k, ((start, end), f) in enumerate(ranges):
        text = (ROOT / f).read_text(encoding="utf-8")
        h, incs, body = split_header(text)
        if head is None:
            # the fragment's address range no longer describes the unit
            head = re.sub(r"\s*\(0x[0-9A-Fa-f]+\s*-\s*0x[0-9A-Fa-f]+\)", "", h)
        for i in incs:
            if i not in includes:
                includes.append(i)
        if k:
            prev_end = ranges[k - 1][0][1]
            others = [n for a, t, n in units if prev_end <= a < start and t != "asm"]
            if others:
                sys.exit(f"other units lie between {ranges[k - 1][1]} and {f}: {', '.join(others)}")
            gap = [n for a, e, n, _ in funcs if prev_end <= a < start]
            blocks.append("\n".join(f"INCLUDE_ASM({n});" for n in gap))
        blocks.append(body)
    if '#include "include_asm.h"' not in includes:
        includes.append('#include "include_asm.h"')
    text = (head or "") + "\n".join(includes) + "\n\n" + "\n\n".join(b for b in blocks if b) + "\n"
    (ROOT / out).write_text(text, encoding="utf-8")
    for (_, f) in ranges:
        if f != out:
            (ROOT / f).unlink()
    n = sum(b.count("INCLUDE_ASM(") for b in blocks)
    print(f"{out}: {len(frags)} fragments, {n} INCLUDE_ASM lines")


def new(out, start, end):
    out = rel(out)
    funcs = index()
    starts = {a for a, *_ in funcs}
    if start not in starts or (end not in starts and end != TEXT_END):
        sys.exit("start and end must be function starts (see tools/unit.py funcs)")
    for a, t, n in text_units():
        if t != "asm" and start <= a < end:
            sys.exit(f"{n} lies in [{start:#x}, {end:#x})")
    names = [n for a, e, n, _ in funcs if start <= a < end]
    text = (f'#include "common.h"\n#include "include_asm.h"\n\n'
            + "\n".join(f"INCLUDE_ASM({n});" for n in names) + "\n")
    (ROOT / out).write_text(text, encoding="utf-8")
    print(f"{out}: {len(names)} INCLUDE_ASM lines")


def show(start, end):
    for a, e, n, p in index():
        if start <= a < end:
            print(f"{a:08X} {e:08X} {n} {p}")


def dis(word, vram):
    import rabbitizer
    rabbitizer.config.regNames_gprAbiNames = rabbitizer.Abi.NUMERIC
    rabbitizer.config.regNames_fprAbiNames = rabbitizer.Abi.NUMERIC
    return rabbitizer.Instruction(word, vram=vram,
                                  category=rabbitizer.InstrCategory.R5900).disassemble()


def check(src):
    src = rel(src)
    out = f"build/check/{src}.o"
    r = subprocess.run([str(ROOT / "tools/compile_c.sh"), src, out], cwd=ROOT)
    if r.returncode:
        return 2
    o = Obj(str(ROOT / out), src)
    if ".text" not in o.secs:
        print("no .text")
        return 1
    asm = set(INCLUDE_ASM.findall((ROOT / src).read_text(encoding="utf-8")))
    retail = load_retail(str(RETAIL_ELF))
    gp = load_gp(str(RETAIL_ELF))
    tbase, tdata = retail[".text"]
    known = {n: a for a, _, n, _ in index()}
    n2a, _ = load_symbols()
    votes = {}
    for off, name in o.funcs:
        a = known.get(name, n2a.get(name))
        if a is not None:
            votes[a - off] = votes.get(a - off, 0) + 1
    if not votes:
        print("no function of the unit has a known address (name one func_XXXXXXXX or "
              "INCLUDE_ASM one)")
        return 1
    base = max(votes, key=votes.get)
    _, size, _, data = o.secs[".text"]
    mask = o.mask(".text")
    from elftools.elf.elffile import ELFFile
    with open(ROOT / out, "rb") as f:
        sizes = {s.name: s["st_size"] for s in ELFFile(f).get_section_by_name(".symtab").iter_symbols()}
    offs = [off for off, _ in o.funcs] + [size]
    bad = 0
    print(f"{src}: .text at {base:08X}, {size:#x} bytes")
    for k, (off, name) in enumerate(o.funcs):
        n = (sizes.get(name) or offs[k + 1] - off) // 4
        kind = "asm" if name in asm else "C"
        want = known.get(name, n2a.get(name))
        where = "" if want in (None, base + off) else f" (retail has it at {want:08X})"
        first = None
        for i in range(n):
            w = off + 4 * i
            ours = struct.unpack_from("<I", data, w)[0]
            theirs = struct.unpack_from("<I", tdata, base - tbase + w)[0]
            if (ours ^ theirs) & mask[w // 4]:
                first = (base + w, dis(ours, base + w), dis(theirs, base + w))
                break
        if first is None and not where:
            print(f"  {base + off:08X} {kind:3} {name}: OK ({n} instructions)")
            continue
        bad += 1
        print(f"  {base + off:08X} {kind:3} {name}: DIFFERS{where}")
        if first:
            print(f"      first at {first[0]:08X}: yours {first[1]}  retail {first[2]}")
    # the data sections, placed by the relocations in .text
    found = bases_from(o, ".text", base, retail, gp)
    for sec in (".data", ".rodata", ".lit4", ".sdata"):
        if sec not in o.secs:
            continue
        bases = found.get(sec, set())
        if len(bases) != 1:
            print(f"  {sec}: cannot place it ({'no' if not bases else 'conflicting'} references "
                  "from .text); the build's carve check decides")
            continue
        addr = next(iter(bases))
        _, size, _, sdata = o.secs[sec]
        vbase, rdata = retail[sec]
        if addr < vbase or addr + size > vbase + len(rdata):
            # a reference whose retail instruction differs decodes to a bogus address
            bad += 1
            print(f"  {sec}: cannot place it (the references from .text give {addr:08X}, outside "
                  f"retail {sec} {vbase:08X}-{vbase + len(rdata):08X}); fix .text first")
            continue
        m = o.mask(sec)
        diff = None
        for i in range(size // 4):
            a = struct.unpack_from("<I", sdata, 4 * i)[0]
            b = struct.unpack_from("<I", rdata, addr - vbase + 4 * i)[0]
            if (a ^ b) & m[i]:
                diff = (addr + 4 * i, a, b)
                break
        if diff is None and sdata[size // 4 * 4:] == rdata[addr - vbase + size // 4 * 4:addr - vbase + size]:
            print(f"  {sec}: OK at {addr:08X} ({size:#x} bytes)")
        else:
            bad += 1
            print(f"  {sec}: DIFFERS at {addr:08X}" +
                  (f": first at {diff[0]:08X}, yours {diff[1]:08X} retail {diff[2]:08X}" if diff else ""))
    return 1 if bad else 0


def main():
    a = sys.argv[1:]
    if len(a) >= 3 and a[0] == "merge":
        merge(a[1], a[2:])
    elif len(a) == 4 and a[0] == "new":
        new(a[1], int(a[2], 16), int(a[3], 16))
    elif len(a) == 2 and a[0] == "check":
        sys.exit(check(a[1]))
    elif len(a) == 3 and a[0] == "funcs":
        show(int(a[1], 16), int(a[2], 16))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
