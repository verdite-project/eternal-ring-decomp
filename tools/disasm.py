#!/usr/bin/env python3
"""Stage 1 of the split: one assembly file per function of the retail .text.

    tools/disasm.py             write asm/funcs/<name>.s for every function
    tools/disasm.py --report    also print the section pieces each function owns

The input is only the retail ELF (baserom/us/) and committed config
(config/er.us.yaml, config/symbol_addrs.txt): nothing tools/carve.py finds.
That is what lets a C unit include the retail asm of a function it does not
match yet (INCLUDE_ASM, include/include_asm.h) before carve compiles it.

splat runs on a configuration with the whole .text as one C segment and every
data section as one data segment (build/disasm/, a build product). Each of its
function files is then rewritten for the game's patched ee-as 2.9 and for
inclusion into a compiler output file (see `function_file`):

  * `.set noreorder` / `.set noat` around the function, and `.set reorder` /
    `.set at` after it: gcc's output around it is in reorder mode, and the
    assembler must not touch the retail instructions.
  * no macro.inc: labels are written out (`.globl`, `.type`, `.size`).
  * gp-relative operands as ee-as 2.9 takes them (`lw $2, sym` with
    `.extern sym, 4`), as tools/split.py does for splat's units.
  * the section pieces the function owns travel with it. Under ee-gcc 2.9 a
    function's float literals (.lit4, one word per load site, written by the
    assembler from li.s), its strings (.rodata, or .sdata when 8 bytes or
    less), its constant-pool entries (.sdata) and its jump tables (.rodata)
    are emitted while that function is compiled, so in a unit they sit
    between those of the functions before and after it. The function file
    emits them the same way: each lit4 load becomes the `li.s` gcc wrote, and
    the other pieces are written into .rodata/.sdata ahead of the code with
    the labels the code uses (local labels, as gcc's $LC are).

A piece is owned by a function when that function is the first (lowest
address) to reference it and no data word points at it. docs/BUILD.md lists
the layout facts this relies on and how they were verified.

Names come from config/symbol_addrs.txt; anything else is func_/D_/jtbl_
plus the address. build/funcs_syms.ld gives every symbol the function files
reference its retail address with PROVIDE, so a reference resolves whether or
not a unit defines that name (a static the C calls something else, a string
another function of the unit owns).
"""
import os
import re
import shutil
import struct
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lib_layout import load_retail  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
WORK = ROOT / "build/disasm"
OUT = ROOT / "asm/funcs"
SYMS_LD = ROOT / "build/funcs_syms.ld"
STAMP = OUT / ".stamp"
ROM_BASE = 0x00100000

# (section, splat type, start, end) of the main segment, as carve.py's SECTIONS
SECTIONS = [
    (".data", "data", 0x001F0380, 0x00352770),
    (".rodata", "rodata", 0x00353E00, 0x00358B18),
    (".lit4", "lit4", 0x00358B80, 0x0035B784),
    (".sdata", "sdata", 0x0035B800, 0x0035C410),
    (".sbss", "sbss", 0x0035C480, 0x0035C56C),
    (".bss", "bss", 0x0035C580, 0x01B7BAA0),
]
TEXT_END = 0x001F0354
BSS_ROM = 0x25C410
BEGIN = "      # --- tools/carve.py: generated from here ---"
END = "      # --- tools/carve.py: generated up to here ---"


def yaml_text():
    text = (ROOT / "config/er.us.yaml").read_text(encoding="utf-8")
    subs = ["      - [0x000000, c, funcs]"]
    for sec, typ, start, end in SECTIONS:
        name = sec[1:]
        if sec in (".sbss", ".bss"):
            subs.append(f"      - {{ start: 0x{BSS_ROM:06X}, type: {typ}, vram: 0x{start:08X}, name: {name} }}")
        else:
            subs.append(f"      - [0x{start - ROM_BASE:06X}, {typ}, {name}]")
        if sec == ".data":
            subs.append("      - { start: 0x252770, type: data, name: vudata, linker_section: .vudata }")
    a = text.index(BEGIN) + len(BEGIN) + 1
    b = text.index(END)
    text = text[:a] + "\n".join(subs) + "\n" + text[b:]
    rel = os.path.relpath(ROOT, WORK)
    repl = {
        "base_path": rel,
        "asm_path": "build/disasm/asm",
        "src_path": "build/disasm/src",
        "build_path": "build/disasm",
        "ld_script_path": "build/disasm/splat.ld",
        "undefined_funcs_auto_path": "build/disasm/undefined_funcs_auto.txt",
        "undefined_syms_auto_path": "build/disasm/undefined_syms_auto.txt",
    }
    for k, v in repl.items():
        text = re.sub(rf"^(  {k}:)[^\n]*$", rf"\1 {v}", text, flags=re.M)
    text = re.sub(r"^  symbol_addrs_path:\n(    - [^\n]*\n)+",
                  "  symbol_addrs_path:\n    - config/symbol_addrs.txt\n", text, flags=re.M)
    return text


def run_splat():
    if WORK.exists():
        shutil.rmtree(WORK)
    WORK.mkdir(parents=True)
    cfg = WORK / "er.funcs.yaml"
    cfg.write_text(yaml_text(), encoding="utf-8")
    from spimdisasm.mips.symbols.MipsSymbolBase import SymbolBase
    SymbolBase.isFloat = lambda self, index: False
    SymbolBase.isDouble = lambda self, index: False
    from splat.scripts import split
    cwd = os.getcwd()
    os.chdir(ROOT)
    try:
        split.main([cfg], modes=["all"], verbose=False, use_cache=False)
    finally:
        os.chdir(cwd)


INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s+(\S+)\s*(.*)$")
REF = re.compile(r"%(gp_rel|hi|lo)\(([A-Za-z_.$][\w.$]*)(?:\s*([+-])\s*(0x[0-9A-Fa-f]+|\d+))?\)")
AUTO = re.compile(r"^(?:D|jtbl|func)_([0-9A-F]+)$")
LOAD_WIDTH = {"lb": 1, "lbu": 1, "lh": 2, "lhu": 2, "lw": 4, "lwu": 4, "lwc1": 4,
              "ld": 8, "ldc1": 8, "lq": 16, "lqc2": 16}
# the instructions that only take an address (lui/addiu pairs, la): a string's users
ADDRESS_OPS = {"lui", "addiu", "la", "daddiu", "ori"}
SEC_RANGE = {s: (a, b) for s, _, a, b in SECTIONS}


def sec_of(addr):
    for s, (a, b) in SEC_RANGE.items():
        if a <= addr < b:
            return s
    return ".text" if ROM_BASE <= addr < TEXT_END else None


class Func:
    def __init__(self, path):
        self.path = path
        self.lines = path.read_text(encoding="utf-8").splitlines()
        m = re.search(r"^nonmatching (\S+), (0x[0-9A-F]+)$", "\n".join(self.lines), re.M)
        self.name, self.size = m.group(1), int(m.group(2), 16)
        self.start = None
        self.refs = []      # (insn addr, mnemonic, kind, name, addend, line index)
        for i, l in enumerate(self.lines):
            m = INSN.match(l)
            if not m:
                continue
            addr = int(m.group(1), 16)
            if self.start is None:
                self.start = addr
            for r in REF.finditer(m.group(4)):
                add = int(r.group(4), 0) if r.group(4) else 0
                if r.group(3) == "-":
                    add = -add
                self.refs.append((addr, m.group(3), r.group(1), r.group(2), add, i))
        self.end = self.start + self.size


def resolve(name, n2a):
    m = AUTO.match(name)
    if m:
        return int(m.group(1), 16)
    return n2a.get(name)


def load_funcs():
    from lib_layout import load_symbols
    n2a, _ = load_symbols(generated=False)
    funcs = [Func(p) for p in sorted((WORK / "asm/matchings/funcs").glob("*.s"))]
    funcs.sort(key=lambda f: f.start)
    return funcs, n2a


def str_len(data, off):
    """Length of the string at data[off:] including its NUL, or None if the
    bytes there are not text."""
    n = data.find(b"\0", off)
    if n < 0:
        return None
    s = data[off:n]
    if any(c < 0x20 and c not in (9, 10, 13, 27) for c in s):
        return None
    return n - off + 1


class Piece:
    def __init__(self, sec, addr, kind, size, align, owner):
        self.sec, self.addr, self.kind, self.size, self.align = sec, addr, kind, size, align
        self.owner = owner
        self.pointed = False    # data elsewhere holds its address

    @property
    def end(self):
        return self.addr + self.size


def analyse(funcs, n2a, retail):
    """The section pieces each function owns: {func name: [Piece]}, the .lit4
    words loaded by each function {func name: [(line index, value bits)]},
    and a list of problems (strings)."""
    problems = []
    # every reference into .rodata/.sdata/.lit4: target -> [(func, mnemonic, kind, addend)]
    refs = {}
    by_func = {}
    for f in funcs:
        for addr, mn, kind, name, add, li in f.refs:
            base = resolve(name, n2a)
            if base is None:
                continue
            tgt = base + add
            if sec_of(tgt) in (".rodata", ".sdata", ".lit4"):
                refs.setdefault(tgt, []).append((f, mn, kind, add, addr, li))
                by_func.setdefault(f.name, []).append(tgt)
    # data words that point there (string tables, pointers)
    data_ref = set()
    for sec in (".data", ".vudata", ".rodata", ".sdata", ".lit4"):
        vbase, data = retail[sec]
        for off in range(0, len(data) - 3, 4):
            v = struct.unpack_from("<I", data, off)[0]
            if sec_of(v) in (".rodata", ".sdata", ".lit4"):
                data_ref.add(v)
    starts = {s: sorted(t for t in set(refs) | data_ref if sec_of(t) == s)
              for s in (".rodata", ".sdata", ".lit4")}

    def next_start(sec, a):
        import bisect
        lst = starts[sec]
        i = bisect.bisect_right(lst, a)
        return lst[i] if i < len(lst) else SEC_RANGE[sec][1]

    pieces, lit4 = {}, {}
    pointed = []        # strings data words also point at: (owner, Piece)
    for tgt in sorted(refs):
        users = refs[tgt]
        sec = sec_of(tgt)
        owner = min(users, key=lambda u: u[0].start)[0]
        if sec == ".lit4":
            vbase, data = retail[".lit4"]
            bits = struct.unpack_from("<I", data, tgt - vbase)[0]
            if (len(users) != 1 or users[0][1] != "lwc1" or users[0][2] != "gp_rel"
                    or users[0][3] or tgt in data_ref):
                problems.append(f"{tgt:08X} .lit4: not a single lwc1 load site "
                                f"({', '.join(u[0].name + ' ' + u[1] for u in users)})")
                continue
            if not (bits & 0xFFFF and bits >> 16):
                problems.append(f"{tgt:08X} .lit4: {bits:08X} would not be a literal under li.s")
                continue
            lit4.setdefault(owner.name, []).append((users[0][5], bits, tgt))
            continue
        vbase, data = retail[sec]
        off = tgt - vbase
        if tgt in data_ref or any(u[3] for u in users):
            sl = str_len(data, off)
            if (not any(u[3] for u in users) and all(u[1] in ADDRESS_OPS for u in users)
                    and sl is not None and tgt + sl <= next_start(sec, tgt) and tgt % 8 == 0):
                pointed.append(Piece(sec, tgt, "string", sl, 8, owner))
            continue        # a data object: file scope, not a piece (but see below)
        loads = {u[1] for u in users if u[1] in LOAD_WIDTH}
        nxt = next_start(sec, tgt)
        if all(u[0] is owner for u in users) and sec == ".rodata" and any(
                u[2] == "hi" and "jtbl_" in owner.lines[u[5]] for u in users):
            n = 0
            while tgt + 4 * n < nxt:
                w = struct.unpack_from("<I", data, off + 4 * n)[0]
                if not owner.start <= w < owner.end:
                    break
                n += 1
            pieces.setdefault(owner.name, []).append(Piece(sec, tgt, "jtbl", 4 * n, 16, owner))
            continue
        if any(u[1] not in ADDRESS_OPS for u in users):
            continue    # loaded, stored or shared: a variable or a table, file scope
        sl = str_len(data, off)
        if sl == 1 and any(data[off + 1:nxt - vbase]):
            sl = None
        if sl is not None and tgt + sl <= nxt and tgt % 8 == 0:
            pieces.setdefault(owner.name, []).append(Piece(sec, tgt, "string", sl, 8, owner))
            continue
        # anything else is an object: file scope
    # A string that data also points at (a local initialiser of a later
    # function holding its address) but that lies between two pieces of the
    # one function whose code takes its address is that function's literal:
    # gcc emitted it there and pooled the later use (func_001C3118's
    # "ETERNAL.ICO", also in func_001C4B40's initialiser). The data that
    # points at it still names it: build/funcs_syms.ld provides the address.
    for p in pointed:
        own = [q for q in pieces.get(p.owner.name, []) if q.sec == p.sec]
        if any(q.end <= p.addr for q in own) and any(q.addr >= p.end for q in own):
            p.pointed = True
            pieces[p.owner.name].append(p)
    # A string piece followed by unreferenced non-zero bytes up to the next
    # piece of the same function is the start of a local initialiser block
    # (func_001694A0 copies 0x80 bytes of element names from it): the
    # function emitted the whole stretch, so it owns all of it.
    for owned in pieces.values():
        for sec in (".rodata", ".sdata"):
            ps = sorted((p for p in owned if p.sec == sec), key=lambda p: p.addr)
            vbase, data = retail[sec]
            for p, q in zip(ps, ps[1:]):
                if (p.kind == "string" and next_start(sec, p.addr) == q.addr
                        and any(data[p.end - vbase:q.addr - vbase])):
                    p.kind, p.size = "block", q.addr - p.addr
    return pieces, lit4, problems


def check_layout(funcs, pieces, lit4, retail):
    """Do each function's pieces, emitted with their alignment, land at their
    retail addresses, with nothing but zero fill between them? Are a
    function's .lit4 words consecutive, in the order of their load sites?"""
    problems = []
    last = 0
    for f in funcs:
        loads = sorted(lit4.get(f.name, []))
        for (_, _, a), (_, _, b) in zip(loads, loads[1:]):
            if b != a + 4:
                problems.append(f"{f.name} .lit4: {b:08X} follows {a:08X} in load order")
        if loads and loads[0][2] < last:
            problems.append(f"{f.name} .lit4: {loads[0][2]:08X} lies before {last:08X}")
        if loads:
            last = loads[-1][2]
    for f in funcs:
        for sec in (".rodata", ".sdata"):
            ps = sorted((p for p in pieces.get(f.name, []) if p.sec == sec), key=lambda p: p.addr)
            if not ps:
                continue
            vbase, data = retail[sec]
            cur = ps[0].addr
            for p in ps:
                a = (cur + p.align - 1) // p.align * p.align
                if a != p.addr and not (a < p.addr and not any(data[cur - vbase:p.addr - vbase])):
                    problems.append(f"{f.name} {sec}: piece {p.addr:08X} ({p.kind}) after "
                                    f"{cur:08X}: something between: "
                                    + data[cur - vbase:p.addr - vbase][:24].hex())
                    break
                cur = p.end
    # one link order: the pieces of later functions come later, in every section
    last = {}
    for f in funcs:
        for p in sorted(pieces.get(f.name, []), key=lambda p: p.addr):
            prev = last.get(p.sec)
            if prev and prev[0] > p.addr:
                problems.append(f"{f.name} {p.sec}: piece {p.addr:08X} lies before {prev[0]:08X} "
                                f"of {prev[1]}, an earlier function")
            if not prev or p.addr > prev[0]:
                last[p.sec] = (p.addr, f.name)
    return problems


def asm_string(b):
    out = []
    for c in b:
        if c == 0x22:
            out.append('\\"')
        elif c == 0x5C:
            out.append("\\\\")
        elif 0x20 <= c < 0x7F:
            out.append(chr(c))
        else:
            out.append(f"\\{c:03o}")
    return '"' + "".join(out) + '"'


# `op reg, %gp_rel(sym)($28)` and `addiu reg, $28, %gp_rel(sym)` (as tools/split.py)
GP_MEM = re.compile(r"^(\s*(?:/\*.*?\*/)?\s*)(\S+)(\s+)(\$\w+), %gp_rel\(([^)]+)\)\(\$28\)")
GP_ADDIU = re.compile(r"^(\s*(?:/\*.*?\*/)?\s*)addiu(\s+)(\$\w+), \$28, %gp_rel\(([^)]+)\)")
VU_SPECIAL = re.compile(r"\$(ACC|Q|I|R)\b")
IDENT = re.compile(r"(?<![\w.$%])([A-Za-z_][\w]*)")


def sym_base(expr):
    return re.split(r"[+-]", expr, maxsplit=1)[0].strip()


def function_file(f, pieces, lit4, retail, n2a):
    """The text of asm/funcs/<name>.s, and the global symbols it references
    without defining them ({name: address})."""
    ps = sorted(pieces, key=lambda p: (p.sec, p.addr))
    local = {}          # label -> piece
    for p in ps:
        local[f"jtbl_{p.addr:08X}" if p.kind == "jtbl" else f"D_{p.addr:08X}"] = p
    lit = {li: bits for li, bits, _ in lit4}
    lit_names = {f"D_{tgt:08X}" for _, _, tgt in lit4}
    body, defined, externs, used = [], set(local), set(), set()
    ended = False
    for i, l in enumerate(f.lines):
        s = l.strip()
        if not s or s.startswith("nonmatching ") or re.fullmatch(r"/\*[^*]*\*/", s):
            continue
        if ended:
            m = INSN.match(l)
            if m and int(m.group(2), 16) != 0:
                raise SystemExit(f"{f.name}: code after its endlabel")
            continue
        if s.startswith("glabel "):
            name = s.split()[1]
            body += [f"    .globl {name}", f"    .type {name}, @function", f"{name}:"]
            defined.add(name)
            continue
        if s.startswith("endlabel "):
            name = s.split()[1]
            body.append(f"    .size {name}, . - {name}")
            ended = True
            continue
        if s.startswith("jlabel ") or s.startswith("alabel "):
            name = s.split()[1]
            if s.startswith("alabel "):
                body.append(f"    .globl {name}")
            body.append(f"{name}:")
            defined.add(name)
            continue
        if re.fullmatch(r"\.L[0-9A-F]+:", s):
            body.append(s)
            defined.add(s[:-1])
            continue
        if s.startswith(".align"):
            if body:        # the first one: the function's own, written below
                body.append("    " + s)
            continue
        m = INSN.match(l)
        if not m:
            raise SystemExit(f"{f.name}: unexpected line {l!r}")
        if i in lit:
            mm = re.match(r"^(\s*/\*.*?\*/\s*)lwc1(\s+)(\$f\d+), %gp_rel\(D_[0-9A-F]{8}\)\(\$28\)$", l)
            if not mm:
                raise SystemExit(f"{f.name}: unexpected .lit4 load {l!r}")
            value = struct.unpack("<f", struct.pack("<I", lit[i]))[0]
            body.append(f"{mm.group(1)}li.s{mm.group(2)}{mm.group(3)}, {value:.20e}")
            continue
        if "%gp_rel" in l:
            mm = GP_ADDIU.match(l)
            if mm:
                pre, ws, reg, expr = mm.groups()
                l = f"{pre}la{ws}{reg}, {expr}" + l[mm.end():]
            else:
                mm = GP_MEM.match(l)
                if not mm:
                    raise SystemExit(f"{f.name}: unhandled %gp_rel form: {s}")
                pre, op, ws, reg, expr = mm.groups()
                l = f"{pre}{op}{ws}{reg}, {expr}" + l[mm.end():]
            externs.add(sym_base(expr))
        if "$" in l and ("vu" in l or "$v" in l):
            l = VU_SPECIAL.sub(r"\1", l)
        ops = m.group(4).split("/*")[0].split("#")[0].strip()
        used.update(r[1] for r in REF.findall(ops))
        if m.group(3)[0] in "bj" and ops:
            last = ops.split(",")[-1].strip()
            if re.fullmatch(r"\.?[A-Za-z_][\w.$]*", last):
                used.add(last)
        body.append(l)
    if not ended:
        raise SystemExit(f"{f.name}: no endlabel")
    out = [f"# {f.name}: retail asm (tools/disasm.py; do not edit)",
           ".set noreorder", ".set noat"]
    out += [f".extern {e}, 4" for e in sorted(externs - defined - lit_names)]
    cur, prev = None, None
    for p in ps:
        if p.sec != cur:
            out.append(".rdata" if p.sec == ".rodata" else ".sdata")
            cur, prev = p.sec, None
        vbase, data = retail[p.sec]
        label = f"jtbl_{p.addr:08X}" if p.kind == "jtbl" else f"D_{p.addr:08X}"
        if prev is not None:
            # zero bytes beyond the alignment between two pieces of the
            # function: something it emitted that nothing references (a dead
            # literal: func_001C2448's 16 bytes before its jump table)
            aligned = (prev.end + p.align - 1) // p.align * p.align
            if aligned < p.addr and not any(data[prev.end - vbase:p.addr - vbase]):
                out.append(f"    .space {p.addr - prev.end}")
        prev = p
        out += [f"    .align {p.align.bit_length() - 1}", f"{label}:"]
        if p.kind == "jtbl":
            for k in range(p.size // 4):
                w = struct.unpack_from("<I", data, p.addr - vbase + 4 * k)[0]
                target = f".L{w:08X}"
                if target not in defined:
                    raise SystemExit(f"{f.name}: jump table {label} entry {w:08X} has no label")
                out.append(f"    .word {target}")
        else:
            out.append(f"    .ascii {asm_string(data[p.addr - vbase:p.end - vbase])}")
    out += [".text", "    .align 3"] + body + [".set at", ".set reorder", ""]
    refs = {}
    for name in used - defined - lit_names:
        if name.startswith(".L"):
            raise SystemExit(f"{f.name}: branches to {name} in another function")
        a = resolve(name, n2a)
        if a is None:
            raise SystemExit(f"{f.name}: no address for {name}")
        refs[name] = a
    for p in ps:
        if p.pointed:
            refs[f"D_{p.addr:08X}"] = p.addr
    return "\n".join(out), refs


def generate():
    """Write asm/funcs/ and build/funcs_syms.ld."""
    run_splat()
    funcs, n2a = load_funcs()
    retail = load_retail(str(ROOT / "baserom/us/SLUS_200.15"))
    pieces, lit4, problems = analyse(funcs, n2a, retail)
    problems += check_layout(funcs, pieces, lit4, retail)
    if OUT.exists():
        shutil.rmtree(OUT)
    OUT.mkdir(parents=True)
    provide, index = {}, []
    for f in funcs:
        text, refs = function_file(f, pieces.get(f.name, []), lit4.get(f.name, []), retail, n2a)
        (OUT / f"{f.name}.s").write_text(text, encoding="utf-8")
        for name, a in refs.items():
            if provide.setdefault(name, a) != a:
                raise SystemExit(f"{name}: two addresses")
        owned = sorted(pieces.get(f.name, []), key=lambda p: p.addr)
        desc = " ".join(f"{p.sec}:{p.kind}@{p.addr:08X}+{p.size:X}" for p in owned)
        nlit = len(lit4.get(f.name, []))
        index.append(f"{f.start:08X} {f.end:08X} {f.name}" + (f" .lit4:{nlit}" if nlit else "")
                     + (f" {desc}" if desc else ""))
    head = ["# Generated by tools/disasm.py; do not edit.",
            "# start end name, then the section pieces the function owns",
            "# (.lit4:N = N float literals; section:kind@address+size).",
            "# Layout problems (a unit holding these functions needs care):"]
    head += [f"#   {p}" for p in problems]
    (OUT / "index.txt").write_text("\n".join(head + index) + "\n", encoding="utf-8")
    lines = ["/* Generated by tools/disasm.py: the retail address of every symbol",
             " * asm/funcs/ references, for names no object defines. */"]
    lines += [f"PROVIDE({n} = 0x{a:08X});" for n, a in sorted(provide.items(), key=lambda x: (x[1], x[0]))]
    SYMS_LD.parent.mkdir(parents=True, exist_ok=True)
    SYMS_LD.write_text("\n".join(lines) + "\n", encoding="utf-8")
    STAMP.write_text("")
    print(f"tools/disasm.py: {len(funcs)} functions in asm/funcs/, "
          f"{sum(len(v) for v in pieces.values())} section pieces, "
          f"{sum(len(v) for v in lit4.values())} float literals, {len(problems)} layout problems")


def report():
    funcs, n2a = load_funcs()
    retail = load_retail(str(ROOT / "baserom/us/SLUS_200.15"))
    pieces, lit4, problems = analyse(funcs, n2a, retail)
    problems += check_layout(funcs, pieces, lit4, retail)
    kinds = {}
    for ps in pieces.values():
        for p in ps:
            kinds[(p.sec, p.kind)] = kinds.get((p.sec, p.kind), 0) + 1
    print(f"{len(funcs)} functions; {sum(len(v) for v in lit4.values())} lit4 loads in "
          f"{len(lit4)} functions; pieces: {kinds}")
    print("\n".join(problems))
    print(f"{len(problems)} problems")


def verify():
    """Assemble every function file on its own, as INCLUDE_ASM does (the
    game's assembler, -G 8), and compare its .text, .lit4, .rodata and .sdata
    with the retail bytes (relocated fields masked)."""
    import subprocess
    from concurrent.futures import ThreadPoolExecutor
    from lib_layout import Obj
    funcs, n2a = load_funcs()
    retail = load_retail(str(ROOT / "baserom/us/SLUS_200.15"))
    pieces, lit4, _ = analyse(funcs, n2a, retail)
    vdir = WORK / "verify"
    vdir.mkdir(parents=True, exist_ok=True)
    as_game = ROOT / "build/ee-as-2.9-fill"
    if not as_game.exists():
        sys.exit("build/ee-as-2.9-fill missing: build once first")

    def one(f):
        src = vdir / f"{f.name}.s"
        # start each data section at the retail address modulo 16, so that
        # a jump table's .align 4 lands where it does in a unit
        ps = pieces.get(f.name, [])
        lead, pad = "", {}
        for sec, directive in ((".rodata", ".rdata"), (".sdata", ".sdata")):
            mine = [p.addr for p in ps if p.sec == sec]
            if mine and min(mine) % 16:
                pad[sec] = min(mine) % 16
                lead += f"\t{directive}\n\t.space {pad[sec]}\n"
        src.write_text(f'{lead}\t.text\n\t.include "funcs/{f.name}.s"\n')
        obj = vdir / f"{f.name}.o"
        r = subprocess.run([str(ROOT / "tools/period_env.sh"), str(as_game), "-EL", "-mcpu=5900",
                            "-mabi=eabi", "-G", "8", f"-I{ROOT / 'asm'}", "-o", str(obj), str(src)],
                           capture_output=True, text=True, cwd=ROOT)
        if r.returncode:
            return f"{f.name}: assembler failed: {r.stderr.strip()[:300]}"
        o = Obj(str(obj), f.name)
        want = {".text": f.start}
        for sec in (".rodata", ".sdata"):
            mine = [p.addr for p in ps if p.sec == sec]
            if mine:
                want[sec] = min(mine) - pad.get(sec, 0)
        if lit4.get(f.name):
            want[".lit4"] = min(t for _, _, t in lit4[f.name])
        if set(o.secs) - set(want) - {".data", ".sbss", ".bss"} or set(want) - set(o.secs):
            return f"{f.name}: sections {sorted(o.secs)}, expected {sorted(want)}"
        for sec, addr in want.items():
            _, size, _, data = o.secs[sec]
            vbase, rdata = retail[sec]
            mask = o.mask(sec)
            for k in range(pad.get(sec, 0) // 4, size // 4):
                a = struct.unpack_from("<I", data, 4 * k)[0]
                b = struct.unpack_from("<I", rdata, addr - vbase + 4 * k)[0]
                if (a ^ b) & mask[k]:
                    return f"{f.name}: {sec} differs at {addr + 4 * k:08X}: {a:08X} vs {b:08X}"
            tail = size // 4 * 4
            if data[tail:size] != rdata[addr - vbase + tail:addr - vbase + size]:
                return f"{f.name}: {sec} differs in its last bytes"
        if o.secs[".text"][1] != f.size and o.secs[".text"][1] != f.size + 4:
            return f"{f.name}: .text is {o.secs['.text'][1]:#x} bytes, expected {f.size:#x}"
        return None

    with ThreadPoolExecutor(os.cpu_count()) as ex:
        bad = [r for r in ex.map(one, funcs) if r]
    print("\n".join(bad))
    print(f"tools/disasm.py --verify: {len(funcs) - len(bad)} of {len(funcs)} function files "
          "assemble to their retail bytes")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    if "--report" in sys.argv:
        report()
    elif "--verify" in sys.argv:
        verify()
    else:
        generate()
