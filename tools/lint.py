#!/usr/bin/env python3
"""Count rule violations in the game code and hold each count to its floor (AGENTS.md).

    tools/lint.py                 every check; exit 1 if a count is above its floor or a new
                                  file has any violation
    tools/lint.py -v [CHECK...]   also list the offending lines (of the named checks only)
    tools/lint.py --update        lower the floors in config/lint_floors.txt to today's counts
    tools/lint.py --quick         skip the checks that compile (period warnings, modern clang)
    tools/lint.py --list          the checks and what each counts

Scope: the game is src/game/ and include/ except include/sdk/. The SDK (src/sce/,
include/sdk/) gets the same text checks on a separate, informational line: no floors.

Floors: config/lint_floors.txt holds the most findings each check may report. They only
go down: --update lowers a floor to the current count and never raises one; raising a floor
is a hand edit that reviewers see. A check missing from the file has floor 0.

New files: a game .c or .h that is not listed in config/lint_legacy.txt (the files that
existed when the floors were set) must have no finding in any check.

Most checks are regex scans of the source with comments and strings blanked, so the counts
are rough; -v shows what is counted. Two checks compile: `period_warnings` compiles every
game .c with the period compiler through tools/compile_c.sh (into build/lint/), and
`clang_errors`/`clang_warnings` run the host clang with -fsyntax-only -Wall -Wextra for a
32-bit MIPS target over every game .c (each distinct diagnostic counted once, at the file it
points into). Both need the toolchain (tools/setup.sh); together they take a few seconds.
"""
import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FLOORS = os.path.join(ROOT, "config", "lint_floors.txt")
LEGACY = os.path.join(ROOT, "config", "lint_legacy.txt")
SYMBOL_ADDRS = os.path.join(ROOT, "config", "symbol_addrs.txt")

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

# ---------------------------------------------------------------------------------------------
# Sources


class Source:
    """One file: its text, the code with comments and string/char literals blanked (same
    length, newlines kept), and its comments as (line, text)."""

    def __init__(self, rel):
        self.rel = rel
        with open(os.path.join(ROOT, rel), "rb") as f:
            self.raw = f.read()
        self.text = self.raw.decode("latin-1")
        self.lines = self.text.split("\n")
        self.code, self.comments = _split(self.text)
        self.code_lines = self.code.split("\n")
        self.comment_on = defaultdict(list)  # line -> comment texts touching it
        for line, text in self.comments:
            for k in range(text.count("\n") + 1):
                self.comment_on[line + k].append(text)

    def line_of(self, offset):
        return self.text.count("\n", 0, offset) + 1

    def commented(self, line):
        """A comment on this line or on the line before (an offset comment like /* 0x1C */ is
        not a reason)."""
        return any(not OFFSET_ONLY.fullmatch(c) for k in (line, line - 1)
                   for c in self.comment_on.get(k, ()))


OFFSET_ONLY = re.compile(r"(?:/\*|//)\s*(?:\+\s*)?0x[0-9A-Fa-f]+\s*(?:\*/)?\s*")


LEX = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def _split(text):
    out, comments, pos = [], [], 0
    for m in LEX.finditer(text):
        out.append(text[pos : m.start()])
        s = m.group()
        if s[0] == "/":
            comments.append((text.count("\n", 0, m.start()) + 1, s))
            out.append(re.sub(r"[^\n]", " ", s))
        else:
            out.append(s[0] + re.sub(r"[^\n]", " ", s[1:-1]) + s[-1])
        pos = m.end()
    out.append(text[pos:])
    return "".join(out), comments


def walk(*dirs, skip=()):
    files = []
    for d in dirs:
        for dp, dns, fns in os.walk(os.path.join(ROOT, d)):
            rel = os.path.relpath(dp, ROOT)
            dns[:] = sorted(x for x in dns if os.path.join(rel, x) not in skip)
            files += [os.path.join(rel, f) for f in sorted(fns) if f.endswith((".c", ".h"))]
    return files


# build machinery under include/ that is not game code (INCLUDE_ASM's asm is the point of it)
NOT_GAME = {"include/include_asm.h"}


def game_files():
    return [f for f in walk("src/game", "include", skip=("include/sdk",)) if f not in NOT_GAME]


def sdk_files():
    return walk("src/sce", "include/sdk")


# ---------------------------------------------------------------------------------------------
# Work-batch labels in file, function and type names

# a work batch: _w44_b, _w46_c2
BATCH = re.compile(r"_w\d+_[a-z]\d*(?=_|$)")
# a single-letter fragment label at the end: _a, _a2
LETTER = re.compile(r"_[a-z]\d*$")
FRAGMENT = re.compile(r"^(.*[a-z_])(\d+)$")


def labelled_stems(paths):
    """The .c file stems that carry a work-batch label, a fragment letter or a fragment number
    (a number whose stem has siblings: collision_ai2 next to collision_ai)."""
    by_dir = defaultdict(set)
    for p in paths:
        if p.endswith(".c"):
            by_dir[os.path.dirname(p)].add(os.path.basename(p)[:-2])
    out = {}
    for d, stems in by_dir.items():
        for s in stems:
            why = None
            if BATCH.search(s):
                why = "work-batch label"
            elif LETTER.search(s):
                why = "fragment letter"
            else:
                m = FRAGMENT.match(s)
                if m and any(o != s and (o == m.group(1) or FRAGMENT.match(o) and
                                         FRAGMENT.match(o).group(1) == m.group(1)) for o in stems):
                    why = "fragment number"
            if why:
                out[os.path.join(d, s + ".c")] = (s, why)
    return out


def pascal(stem):
    return "".join(w[:1].upper() + w[1:] for w in stem.split("_"))


# ---------------------------------------------------------------------------------------------
# Text checks: each takes a Source and returns [(line, text)]

TOP_PROTO = re.compile(
    r"^(?!\s*(?:static|typedef|extern|return|else|if|while|for|switch|do|case|goto)\b)"
    r"\s*[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:__attribute__\s*\(\(.*\)\)\s*)?;",
    re.M | re.S,
)


def depth_at(code):
    """Brace depth at the start of each line."""
    depth, out = 0, []
    for line in code.split("\n"):
        out.append(depth)
        depth += line.count("{") - line.count("}")
    return out


def kept_reason(s, line):
    """A kept file-local declaration (rule 15): a plain reason comment on its line or the line
    before (not an old `// match:` comment, not an offset comment)."""
    return any(not OFFSET_ONLY.fullmatch(c) and not re.match(r"//\s*match:", c)
               for k in (line, line - 1) for c in s.comment_on.get(k, ()))


def c_externs(s, kept):
    if not s.rel.endswith(".c"):
        return []
    return [(i + 1, s.lines[i]) for i, l in enumerate(s.code_lines)
            if re.match(r"\s*extern\b", l) and kept_reason(s, i + 1) == kept]


def c_extern(s):
    return c_externs(s, False)


def kept_decl(s):
    return c_externs(s, True)


def legacy_include(s):
    """#include lines that reach a per-file header under src/game (resolved as compile_c.sh
    does: the including file's directory, include/, then src/game)."""
    out = []
    here = os.path.dirname(s.rel)
    for i, l in enumerate(s.code_lines):
        m = re.match(r'\s*#\s*include\s+"([^"]+)"', s.lines[i])
        if not m:
            continue
        for base in (here, "include", "src/game"):
            p = os.path.normpath(os.path.join(base, m.group(1)))
            if os.path.exists(os.path.join(ROOT, p)):
                if p.startswith("src/game/") and p.endswith(".h"):
                    out.append((i + 1, s.lines[i].strip()))
                break
    return out


def c_proto(s):
    if not s.rel.endswith(".c"):
        return []
    depth = depth_at(s.code)
    out = []
    for m in TOP_PROTO.finditer(s.code):
        line = s.line_of(m.start(1))
        first = s.line_of(m.start() + len(m.group()) - len(m.group().lstrip()))
        if depth[first - 1] == 0 and not s.code_lines[first - 1].lstrip().startswith("#"):
            out.append((line, s.lines[line - 1]))
    return out


def c_typedef_record(s):
    if not s.rel.endswith(".c"):
        return []
    return [(s.line_of(m.start()), s.lines[s.line_of(m.start()) - 1])
            for m in re.finditer(r"\btypedef\s+(?:struct|union)\b", s.code)]


def game_header_in_src(s):
    return [(1, "header under src/game")] if s.rel.startswith("src/game/") and s.rel.endswith(".h") else []


TYPE_DEF = re.compile(r"\btypedef\s+(?:struct|union|enum)\s*(\w+)?|\}\s*(\w+)\s*(?:\[[^\]]*\])?\s*;")
TYPE_BATCH = re.compile(r"W\d+[A-Z]\d*(?=[A-Z]|$)")


def make_type_label(label_pascals):
    pat = re.compile(r"^(?:%s)(?=[A-Z0-9]|$)" % "|".join(sorted(map(re.escape, label_pascals),
                                                              key=len, reverse=True))) \
        if label_pascals else None

    def check(s):
        out, seen = [], set()
        for m in TYPE_DEF.finditer(s.code):
            name = m.group(1) or m.group(2)
            if not name or name in seen or not name[:1].isupper():
                continue
            if m.group(2) and not re.search(r"\btypedef\b", s.code[max(0, m.start() - 20000) : m.start()]):
                continue
            if TYPE_BATCH.search(name) or (pat and pat.match(name)):
                seen.add(name)
                line = s.line_of(m.start())
                out.append((line, name))
        return out

    return check


def d_refs(s):
    return [(s.line_of(m.start()), m.group()) for m in re.finditer(r"\bD_[0-9A-F]{8}\b", s.code)]


OFFSET_PLUS = re.compile(r"\+\s*0x[0-9A-Fa-f]+\s*\)")
OFFSET_CAST = re.compile(r"\*\s*\(\s*[\w\s]+\*+\s*\)\s*\(\s*\(\s*(?:u8|s8|char|unsigned\s+char)\s*\*\s*\)")


def raw_offset(s):
    out = []
    for i, l in enumerate(s.code_lines):
        if l.lstrip().startswith("#"):
            continue
        if OFFSET_PLUS.search(l) or OFFSET_CAST.search(l):
            out.append((i + 1, s.lines[i]))
    return out


PTR_CAST = re.compile(
    r"(?<![\w\)\]])\(\s*(?:const\s+|volatile\s+|struct\s+|union\s+|unsigned\s+|signed\s+)*"
    r"[A-Za-z_]\w*\s*(?:const\s*)?\*+\s*(?:const\s*)?\)\s*(?=[\w\(&\*\"])")


def ptr_casts(s):
    out = []
    for i, l in enumerate(s.code_lines):
        if l.lstrip().startswith("#"):
            continue
        out += [(i + 1, m.group().strip()) for m in PTR_CAST.finditer(l)]
    return out


MATCH_SPELLINGS = {
    "volatile": re.compile(r"(?<!asm\s)(?<!__asm__\s)(?<!asm)\bvolatile\b(?!\s*\()"),
    "aligned": re.compile(r"__attribute__\s*\(\(\s*aligned\b"),
    "section": re.compile(r"__attribute__\s*\(\(\s*section\b"),
    "register": re.compile(r"\bregister\b"),
}


def make_spelling(kind, want_commented):
    pat = MATCH_SPELLINGS[kind]

    def check(s):
        out = []
        for i, l in enumerate(s.code_lines):
            if kind == "volatile" and re.search(r"\b(?:asm|__asm__|__asm)\s+(?:__)?volatile", l):
                l = re.sub(r"\b(?:asm|__asm__|__asm)\s+(?:__)?volatile(?:__)?", "", l)
            for _ in pat.finditer(l):
                if s.commented(i + 1) == want_commented:
                    out.append((i + 1, s.lines[i].strip()))
        return out

    return check


# Inline-asm policy (from the Shadow Tower Abyss decomp's tools/check_inline_asm.py): asm only
# for VU0 (COP2) code, only as the body of a macro defined in a header, in the
# asm("..." : ...) form; besides VU0 instructions (or a .word of a COP2 opcode) only the helper
# moves, quadword loads/stores and loop steps in ASM_HELPERS. Named exceptions: the macros in
# ASM_NAMED (macro name -> the only instructions its asm may hold, no VU0 instruction needed);
# provisional, see docs/PLAN.md, open decision 2.
ASM = re.compile(r"\b(?:__asm__|__asm|asm)\b")
ASM_QUALIFIED = re.compile(r"(?:\s*(?:__volatile__|__volatile|volatile)\b)?\s*\(")
VU0_OP = re.compile(r"(?:lqc2|sqc2|qmtc2|qmfc2|ctc2|cfc2|v[a-z0-9]+)(?:\.(?:[xyzw]+|n?i))*$")
ASM_HELPERS = {"lq", "sq", "lwc1", "swc1", "mfc1", "mtc1", "move", "addi", "addiu", "bne", "bnez", "nop"}
ASM_NAMED = {"EE_PREFETCH": {"pref"}}  # include/ee_cache.h: the R5900 cache prefetch


def _asm_statement(body, bare, at, named=None):
    m = ASM_QUALIFIED.match(bare, at)
    if not m:
        return 'only the asm("..." : ...) form is allowed'
    depth, end, i = 1, None, m.end()
    while i < len(bare) and depth:
        depth += {"(": 1, ")": -1}.get(bare[i], 0)
        if end is None and (depth == 0 or (bare[i] == ":" and depth == 1)):
            end = i
        i += 1
    if depth:
        return "asm statement does not end inside its macro"
    if re.search(r"[^\s\"]", bare[m.end() : end]):
        return "the asm template must be string literals only"
    template = "".join(s[1:-1] for s in re.findall(r'"(?:\\.|[^"\\])*"', body[m.end() : end]))
    vu0 = False
    for line in re.split(r"\\n|\\r|;", template.replace("\\t", " ")):
        line = re.sub(r"^\s*(?:[\w.$%]+:\s*)+", "", line.split("#")[0]).strip()
        if not line or line.startswith(".set"):
            continue
        op = line.split()[0]
        if named is not None:
            if op not in named:
                return f"`{op}` is not allowed in this macro"
            vu0 = True
            continue
        word = re.fullmatch(r"\.word\s+(0x[0-9A-Fa-f]{8})", line)
        if VU0_OP.match(op) or (word and int(word[1], 16) >> 26 == 0x12):
            vu0 = True
        elif op not in ASM_HELPERS:
            return f"`{op}` is not a VU0 instruction"
    return None if vu0 else "asm statement has no VU0 instruction"


def make_asm_checks():
    def in_c(s):
        if not s.rel.endswith(".c"):
            return []
        m = ASM.search(s.code)
        return [(s.line_of(m.start()), "inline asm in a .c file")] if m else []

    def in_h(s):
        if not s.rel.endswith(".h") or not ASM.search(s.code):
            return []
        # s.code has comments blanked and string contents blanked; the template needs the
        # strings, so use the text with comments blanked only
        text = LEX.sub(lambda m: re.sub(r"[^\n]", " ", m.group()) if m.group()[0] == "/" else m.group(),
                       s.text)
        out = []
        for m in re.finditer(r"(?:[^\n]*\\\n)*[^\n]*(?:\n|$)", text):
            body = re.sub(r"\\\n", "  ", m.group())
            bare = LEX.sub(lambda t: t.group()[0] + " " * (len(t.group()) - 2) + t.group()[-1]
                           if t.group()[0] in "\"'" else t.group(), body)
            for a in ASM.finditer(bare):
                line = text.count("\n", 0, m.start()) + 1
                define = re.match(r"\s*#\s*define\s+(\w+)", body)
                if not define:
                    err = "inline asm outside a #define"
                else:
                    err = _asm_statement(body, bare, a.end(), ASM_NAMED.get(define[1]))
                if err:
                    out.append((line, err))
        return out

    return in_c, in_h


def preproc_if(s):
    out = []
    n = len(s.code_lines)
    for i, l in enumerate(s.code_lines):
        m = re.match(r"\s*#\s*(if|ifdef|ifndef|elif)\b\s*(\w*)", l)
        if not m:
            continue
        if m.group(1) == "ifndef" and s.rel.endswith(".h"):
            j = i + 1
            while j < n and not s.code_lines[j].strip():
                j += 1
            if j < n and re.match(r"\s*#\s*define\s+%s\b" % re.escape(m.group(2)), s.code_lines[j]):
                continue  # include guard
        out.append((i + 1, s.lines[i].strip()))
    return out


def nonmatching(s):
    return [(i + 1, l.strip()) for i, l in enumerate(s.lines) if "NONMATCHING" in l]


def comment_check(pattern, flags=0, exclude=None):
    pat = re.compile(pattern, flags)

    def check(s):
        out = []
        for line, text in s.comments:
            if exclude and re.match(exclude, text):
                continue
            if pat.search(text):
                out.append((line, text.split("\n")[0][:100]))
        return out

    return check


REGS = (r"\$(?:[avtsk]\d|sp|ra|gp|fp|zero|at|\d+|f\d+)\b"
        r"|\b(?:v[01]|a[0-3]|t\d|s[0-8]|ra|gp)\b")


def offset_member_comments(s):
    out = []
    for line, text in s.comments:
        if re.match(r"(?:/\*|//)\s*(?:\+\s*)?0x[0-9A-Fa-f]{1,5}\b", text) and \
                ";" in s.code_lines[line - 1]:
            out.append((line, s.lines[line - 1].strip()))
    return out


def non_ascii(s):
    return [(i + 1, l.strip()[:80]) for i, l in enumerate(s.lines) if re.search(r"[\x80-\xff]", l)]


M2C = re.compile(r"\b(?:temp_\w+|var_\w+|phi_\w+|sp[0-9A-F]{1,4}|arg[0-9]+)\b")


def m2c_locals(s):
    return [(s.line_of(m.start()), m.group()) for m in M2C.finditer(s.code)]


RAW_TYPE = re.compile(r"\b(?:int|unsigned|short|long|float|double)\b")


def raw_types(s):
    if s.rel == "include/types.h":
        return []  # defines the typedefs
    out = []
    for i, l in enumerate(s.code_lines):
        out += [(i + 1, m.group()) for m in RAW_TYPE.finditer(l)]
    return out


HEX_NAME = re.compile(r"\b(?![usf](?:8|16|32|64)\b)[a-z](?=[0-9A-F]*\d)[0-9A-F]{2,4}\b")
MATCH_ARTIFACT = re.compile(r"\b(?:new_var|dummy)\w*\b")
INLINE_ADDRESS = re.compile(r"\(\s*(?:const\s+|volatile\s+)*[\w ]+?\s*\*+\s*\)\s*(0x[0-9A-Fa-f]{7,8})\b"
                            r"|\b(0x7000[0-9A-Fa-f]{4})\b")


def regex_check(pat):
    return lambda s: [(s.line_of(m.start()), m.group()) for m in pat.finditer(s.code)]


def inline_address(s):
    out = []
    for m in INLINE_ADDRESS.finditer(s.code):
        line = s.line_of(m.start())
        if s.code_lines[line - 1].lstrip().startswith("#define"):
            continue  # the one named definition
        out.append((line, m.group(1) or m.group(2)))
    return out


# The two function-pointer casts allowed (rule 15), each in the one macro that spells it:
# CALL_UNPROTOTYPED (a call retail made without a prototype, where the true one is in scope) and
# ACTOR_VALUE_STEP (a step handler that returns a value). Any other such cast is a finding.
FN_CAST_MACROS = {("include/common.h", "#define CALL_UNPROTOTYPED"), ("include/actor.h", "#define ACTOR_VALUE_STEP")}
FN_CAST = re.compile(r"\(\s*[A-Za-z_][\w\s*]*\(\s*\*\s*\)\s*\([^()]*\)\s*\)\s*[\w(&*]")


def fn_casts(s):
    out = []
    for m in FN_CAST.finditer(s.code):
        line = s.line_of(m.start())
        if (s.rel, s.code_lines[line - 1].split("(")[0].strip()) in FN_CAST_MACROS:
            continue
        out.append((line, m.group().strip()))
    return out

# Declarations that disagree (rules 13 and 17); ported from the handover's lint_readability.py.
# Pointers compare as "a pointer" (pointer types wait on the shared structs).
TYPE_WORDS = {"void", "char", "int", "float", "double", "short", "long", "signed", "unsigned",
              "const", "volatile", "struct", "union", "enum", "s8", "s16", "s32", "s64", "u8", "u16",
              "u32", "u64", "f32", "f64"}
PROTOTYPE = re.compile(r"^(?:extern\s+|static\s+|inline\s+)*([A-Za-z_][\w \t*]*?)\b(\w+)\s*"
                       r"\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)\s*([;{])", re.M)
SCALAR_SPELLING = {"s32": "int", "signed int": "int", "unsigned int": "u32", "unsigned": "u32",
                   "float": "f32", "char": "s8", "signed char": "s8", "unsigned char": "u8",
                   "short": "s16", "unsigned short": "u16", "double": "f64"}


def _normalize_type(text):
    text = re.sub(r"\(\s*\*\s*\w*\s*\)", "(*)", text)
    text = re.sub(r"(\w+)\s*(?:\[[^\]]*\]\s*)+$", r"*\1", text.strip())
    tokens = re.findall(r"\w+|\*|\(|\)|\[|\]|\.\.\.", text)
    words = [t for t in tokens if re.match(r"\w", t)]
    if ("(" not in tokens and len(words) >= 2 and tokens[-1] == words[-1] and words[-1] not in TYPE_WORDS
            and words[-2] not in ("struct", "union", "enum")):
        tokens = tokens[:-1]
    result = ""
    for prev, t in zip([""] + tokens, tokens):
        if re.match(r"\w", prev) and (re.match(r"\w", t) or t in "*("):
            result += " "
        result += t
    return result


def _split_parameters(text):
    params, depth, start = [], 0, 0
    for i, ch in enumerate(text):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if ch == "," and depth == 0:
            params.append(text[start:i])
            start = i + 1
    params.append(text[start:])
    return [p for p in params if p.strip()]


def _shape(type_name):
    if "(" in type_name:
        return "(*)()"
    if "*" in type_name:
        return "*"
    if re.fullmatch(r"(?:const )?(?:[A-Z]\w*|sceVu0\w+)", type_name):
        return "*"  # array typedefs (sceVu0FVECTOR ...)
    return {"s32": "int"}.get(type_name, type_name)


def _prototypes(code):
    code = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), code,
                  flags=re.M)
    for m in PROTOTYPE.finditer(code):
        ret, name, params, end = m.groups()
        if name in ("if", "while", "for", "switch", "return", "sizeof") or not params.strip():
            continue
        types = [_normalize_type(ret)] + [_normalize_type(p) for p in _split_parameters(params)]
        sig = f"{types[0]} ({', '.join(types[1:])})"
        yield code.count("\n", 0, m.start()) + 1, name, sig, tuple(map(_shape, types)), end == "{"


def _global_variables(code):
    code = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), code,
                  flags=re.M)
    depth, start, text = 0, 0, []
    for i, ch in enumerate(code):
        if ch == "{":
            depth += 1
            if depth == 1:
                text.append("{")
        elif ch == "}":
            depth -= 1
            if depth == 0:
                text.append("}")
                if re.search(r"\)\s*\{\}$", "".join(text)):
                    text, start = [], i + 1
        elif depth == 0 and ch == ";":
            yield from _variables(start, "".join(text))
            text, start = [], i + 1
        elif depth == 0:
            text.append(ch)


def _variables(start, statement):
    offset = start + len(statement) - len(statement.lstrip())
    statement = statement.strip()
    if not statement or re.match(r"typedef\b", statement):
        return
    decls = [re.sub(r"=.*", "", part, flags=re.S).strip() for part in statement.split(",")]
    if "(" in decls[0]:
        return
    if "{}" in decls[0]:
        decls[0] = decls[0].rsplit("}", 1)[1]
    first = re.fullmatch(r"((?:extern|static)\s+)?(.*?)\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)", decls[0], re.S)
    if not first or not first.group(2) or first.group(2) in ("struct", "union", "enum"):
        return
    storage = (first.group(1) or "").strip()
    base = re.sub(r"\s+", " ", re.sub(r"\b(?:const|volatile)\b", "", first.group(2))).strip()
    yield offset, storage, first.group(4), _data_shape(base, first.group(3), first.group(5))
    for d in decls[1:]:
        m = re.fullmatch(r"(\**)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)", d)
        if m:
            yield offset, storage, m.group(2), _data_shape(base, m.group(1), m.group(3))


def _data_shape(base, stars, dims):
    if stars:
        return "pointer"
    if dims.strip() or re.match(r"(?:struct|union)\b|[A-Z]|sce", base):
        return "aggregate"
    return SCALAR_SPELLING.get(base, base)


def make_conflict_checks(sources):
    defs, decls, spelling = defaultdict(Counter), defaultdict(Counter), {}
    ddefs, ddecls = defaultdict(Counter), defaultdict(Counter)
    protos, globs = {}, {}
    for s in sources:
        protos[s.rel] = list(_prototypes(s.code))
        globs[s.rel] = list(_global_variables(s.code))
        for _, name, sig, form, is_def in protos[s.rel]:
            (defs if is_def else decls)[name][form] += 1
            spelling.setdefault((name, form), sig)
        for _, storage, name, form in globs[s.rel]:
            if storage == "extern":
                ddecls[name][form] += 1
            elif not storage:
                ddefs[name][form] += 1
    pindex = {}
    for name, counts in decls.items():
        if name in defs:
            form = defs[name].most_common(1)[0][0]
            pindex[name] = (form, spelling[name, form], "its definition")
        elif len(counts) > 1:
            form, n = sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))[0]
            pindex[name] = (form, spelling[name, form], f"{n} of {sum(counts.values())} declarations")
    dindex = {}
    for name, counts in ddecls.items():
        if name in ddefs:
            dindex[name] = (ddefs[name].most_common(1)[0][0], "its definition")
        elif len(counts) > 1:
            form, n = sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))[0]
            dindex[name] = (form, f"{n} of {sum(counts.values())} declarations")

    def proto_conflict(s):
        return [(line, f"{name}: {sig}, but {pindex[name][2]} says {pindex[name][1]}")
                for line, name, sig, form, is_def in protos.get(s.rel, ())
                if not is_def and name in pindex and pindex[name][0] != form
                and not (s.rel.endswith(".c") and kept_reason(s, line))]

    def data_conflict(s):
        return [(s.line_of(off), f"{name}: {form}, but {dindex[name][1]} says {dindex[name][0]}")
                for off, storage, name, form in globs.get(s.rel, ())
                if storage != "static" and name in dindex and dindex[name][0] != form]

    return proto_conflict, data_conflict


# ---------------------------------------------------------------------------------------------
# Whole-tree checks: each returns [(file, line, text)]


def symbols():
    in_game = False
    pat = re.compile(r"^\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$")
    for number, line in enumerate(open(SYMBOL_ADDRS, encoding="utf-8"), 1):
        if line.startswith("// game:"):
            in_game = True
        m = pat.match(line)
        if m:
            yield number, m.group(1), int(m.group(2), 16), "type:func" in m.group(3), in_game


def symbol_table():
    where = "config/symbol_addrs.txt"
    seen, addrs, prev, out = {}, {}, None, []
    for line, name, addr, _, in_game in symbols():
        if name in seen:
            out.append((where, line, f"{name} named twice (also line {seen[name]})"))
        seen[name] = line
        if not in_game:
            continue
        if prev and addr < prev[1]:
            out.append((where, line, f"{name} = 0x{addr:08X} after {prev[0]} = 0x{prev[1]:08X}"))
        prev = (name, addr)
        if addr in addrs:
            out.append((where, line, f"{name} and {addrs[addr]} share 0x{addr:08X}"))
        addrs[addr] = name
    return out


def make_label_funcs(stems):
    stem_pat = re.compile(r"^(?:%s)_" % "|".join(sorted(map(re.escape, stems), key=len, reverse=True))) \
        if stems else None

    def check():
        out = []
        for line, name, _, is_func, in_game in symbols():
            if in_game and (BATCH.search(name) or (stem_pat and stem_pat.match(name))):
                out.append(("config/symbol_addrs.txt", line, name))
        return out

    return check


SPLAT_NAME = re.compile(r"\b(?:func|D)_([0-9A-F]{8})\b")
DEFINITION = re.compile(r"^(?:static\s+)?(?:inline\s+)?[A-Za-z_][\w \t*]*?\b(\w+)\s*\([^;{]*\)\s*\{", re.M)


def make_name_checks(sources):
    names, by_addr = {}, {}
    for _, name, addr, _, in_game in symbols():
        names.setdefault(name, addr)
        if in_game:
            by_addr[addr] = name

    def stale():
        out = []
        for s in sources:
            for m in SPLAT_NAME.finditer(s.code):
                real = by_addr.get(int(m.group(1), 16))
                if real and real != m.group():
                    out.append((s.rel, s.line_of(m.start()), f"{m.group()} is {real}"))
        return out

    def order():
        out = []
        for s in sources:
            if not s.rel.endswith(".c"):
                continue
            prev = None
            for m in DEFINITION.finditer(s.code):
                name = m.group(1)
                sp = re.fullmatch(r"func_([0-9A-F]{8})", name)
                addr = int(sp.group(1), 16) if sp else names.get(name)
                if addr is None:
                    continue
                if prev and addr < prev[1]:
                    out.append((s.rel, s.line_of(m.start()),
                                f"{name} (0x{addr:08X}) after {prev[0]} (0x{prev[1]:08X})"))
                prev = (name, addr)
        return out

    return stale, order


FORBIDDEN = re.compile(r"^(?:asm/|build/|baserom/|tools/cc/|\.venv/|build\.ninja$|objdiff\.json$"
                       r"|config/undefined_)|\.(?:iso|elf|rom|bin|irx)$", re.I)


def forbidden_files():
    res = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True)
    return [(p, 1, "generated or disc-derived file committed") for p in res.stdout.split()
            if FORBIDDEN.search(p)]


def file_modes():
    res = subprocess.run(["git", "ls-files", "-s", "--", "src", "include"], cwd=ROOT,
                         capture_output=True, text=True)
    out = []
    for line in res.stdout.splitlines():
        meta, _, path = line.partition("\t")
        if meta.split()[0] == "100755":
            out.append((path, 1, "source file committed with the executable bit (mode 100755)"))
    return out


def line_endings():
    res = subprocess.run(["git", "ls-files", "--eol", "--", "src", "include"], cwd=ROOT,
                         capture_output=True, text=True)
    out = []
    for line in res.stdout.splitlines():
        meta, _, path = line.partition("\t")
        if meta.split()[0] in ("i/crlf", "i/mixed"):
            out.append((path, 1, "source file committed with CRLF line endings"))
    return out


def label_files(labelled):
    return lambda: [(p, 1, f"{stem}: {why}") for p, (stem, why) in sorted(labelled.items())]


def format_check(paths):
    def check():
        venv_py = os.path.join(ROOT, ".venv", "bin", "python")
        py = venv_py if os.path.exists(venv_py) else sys.executable
        res = subprocess.run([py, os.path.join(ROOT, "tools", "format.py"), "--check", "--uncrustify"]
                             + [os.path.join(ROOT, p) for p in paths],
                             cwd=ROOT, capture_output=True, text=True)
        if res.returncode not in (0, 1):
            sys.exit(f"lint.py: tools/format.py failed:\n{res.stderr}")
        out = []
        for l in res.stderr.splitlines():
            if l.endswith(".c") or l.endswith(".h"):
                out.append((os.path.relpath(os.path.join(ROOT, l), ROOT), 1, "not formatted"))
        return out

    return check


def include_dirs():
    """The include path of tools/compile_c.sh for a game unit."""
    dirs = ["include"]
    sce = os.path.join(ROOT, "src", "sce")
    dirs += [os.path.join("src", "sce", d) for d in sorted(os.listdir(sce))
             if os.path.isdir(os.path.join(sce, d))]
    return dirs + ["src/game"]


DIAG = re.compile(r"^(.+?):(\d+):(?:(\d+):)? (warning|error): (.*)$")


def _norm(path, cwd):
    p = os.path.normpath(os.path.join(cwd, path))
    return os.path.relpath(p, ROOT)


def period_warnings(cfiles):
    def check():
        if not os.path.exists(os.path.join(ROOT, "tools", "cc", "binutils-2.10-ee", "bin", "ld")):
            sys.exit("lint.py: period_warnings needs the toolchain (tools/setup.sh), or use --quick")

        def one(rel):
            out = os.path.join("build", "lint", rel + ".o")
            res = subprocess.run([os.path.join(ROOT, "tools", "compile_c.sh"), rel, out], cwd=ROOT,
                                 capture_output=True, text=True)
            found = []
            for l in res.stderr.splitlines():
                m = DIAG.match(l)
                if m:
                    found.append((_norm(m.group(1), os.path.join(ROOT, os.path.dirname(rel))),
                                  int(m.group(2)), f"{m.group(4)}: {m.group(5)}"))
            if res.returncode != 0 and not any(f[2].startswith("error") for f in found):
                found.append((rel, 1, "error: compile failed: " + res.stderr.strip()[:200]))
            return found

        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
            res = [f for fs in ex.map(one, cfiles) for f in fs]
        return sorted(set(res))

    return check


CLANG_FLAGS = ["--target=mipsel-unknown-linux-gnu", "-std=gnu99", "-fsyntax-only", "-Wall", "-Wextra",
               "-nostdinc", "-ferror-limit=0", "-fno-color-diagnostics", "-fno-caret-diagnostics",
               "-fno-diagnostics-show-option"]


def clang_diagnostics(cfiles):
    cache = {}

    def run():
        if "d" in cache:
            return cache["d"]
        clang = os.environ.get("CLANG") or shutil.which("clang")
        if not clang:
            sys.exit("lint.py: the clang checks need clang on PATH (or CLANG=...), or use --quick")
        incs = [a for d in include_dirs() for a in ("-I", os.path.join(ROOT, d))]

        def one(rel):
            res = subprocess.run([clang, *CLANG_FLAGS, *incs, rel], cwd=ROOT, capture_output=True,
                                 text=True)
            found = []
            for l in res.stderr.splitlines():
                m = DIAG.match(l)
                if m:
                    found.append((m.group(4), _norm(m.group(1), ROOT), int(m.group(2)),
                                  int(m.group(3) or 0), m.group(5)))
            return found

        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
            diags = {d for ds in ex.map(one, cfiles) for d in ds}
        cache["d"] = sorted(diags)
        return cache["d"]

    def kind(k):
        return lambda: [(f, line, msg) for kk, f, line, _, msg in run() if kk == k]

    return kind("error"), kind("warning")


# ---------------------------------------------------------------------------------------------
# Driver

DESCRIPTIONS = {
    "extern_in_c": "`extern` declarations in a .c file (a kept one, with its reason above, is info)",
    "proto_in_c": "non-static function prototypes at file scope in a .c file",
    "typedef_record_in_c": "`typedef struct|union` in a .c file",
    "game_headers_in_src": "header files under src/game (they belong in include/game/<subsystem>.h)",
    "legacy_include": "#include of a per-file header under src/game (include/game/<subsystem>.h instead)",
    "label_types": "struct/union/enum typedef names with a work-batch or file label (CoreW43ICamera)",
    "label_funcs": "game function names in symbol_addrs.txt with a work-batch or file label",
    "label_files": "game .c file names with a work-batch label, fragment letter or fragment number",
    "d_refs": "references to D_XXXXXXXX placeholders",
    "raw_offset": "lines with raw offset access (`+ 0x..)`, `*(T *)((u8 *)p + n)`)",
    "ptr_casts": "pointer casts (rough)",
    "fn_casts": "casts to a function-pointer type outside CALL_UNPROTOTYPED / ACTOR_VALUE_STEP (rule 15)",
    "volatile": "`volatile` without a comment on the same or the previous line",
    "aligned": "`__attribute__((aligned` without a comment on the same or the previous line",
    "section": "`__attribute__((section` without a comment on the same or the previous line",
    "register": "`register` without a comment on the same or the previous line",
    "asm_in_c": "game .c files with inline asm (asm belongs in a header macro)",
    "asm_in_h": "header asm outside the policy (a #define'd asm(\"...\" : ...) with a VU0 instruction, "
                "or the named EE_PREFETCH pref macro)",
    "preproc_if": "#if/#ifdef/#ifndef/#elif in game code (include guards excepted)",
    "nonmatching": "NONMATCHING anywhere",
    "comment_addr": "comments with an address (0x00XXXXXX)",
    "comment_m2c": "comments mentioning m2c",
    "comment_match_word": "comments saying match/matches/matching/matched (other than `// match:`)",
    "comment_match_colon": "old-style `// match:` comments",
    "comment_regs": "comments naming CPU registers ($v0, a0, s1, ra ...)",
    "comment_offsets": "offset comments on struct members (`s32 x; /* 0x1C */`)",
    "non_ascii": "lines with non-ASCII bytes",
    "m2c_locals": "m2c-style names in code (temp_, var_, phi_, spXX, argN)",
    "hex_names": "offset-style names (f1B4, s44, p0C)",
    "match_artifacts": "permuter leftovers (new_var, dummy)",
    "raw_types": "raw C types in code (int, unsigned, short, long, float, double)",
    "inline_address": "raw addresses in code ((u32 *)0x1000B000, 0x7000xxxx) outside a #define",
    "proto_conflict": "a prototype that disagrees with the definition (or most declarations)",
    "data_conflict": "a global declared with another type/shape than its definition (or most declarations)",
    "symbol_table": "config/symbol_addrs.txt: a name twice, two names for one address, game section out of order",
    "stale_names": "func_/D_XXXXXXXX in code where symbol_addrs.txt names the address",
    "function_order": "functions of a .c file out of address order",
    "forbidden_files": "generated or disc-derived files committed",
    "file_modes": "files under src/ or include/ committed executable (git mode 100755)",
    "line_endings": "files under src/ or include/ committed with CRLF line endings",
    "format": "files tools/format.py --check (with uncrustify) would change",
    "period_warnings": "warnings from the period compiler on game units",
    "clang_errors": "modern clang errors (-fsyntax-only, 32-bit MIPS), each distinct one once",
    "clang_warnings": "modern clang warnings (-Wall -Wextra), each distinct one once",
}
COMPILING = ("period_warnings", "clang_errors", "clang_warnings")
INFO = ("c_files", "func_names", "kept_decl", "kept_volatile", "kept_aligned", "kept_section", "kept_register")


def build_checks(game, quick):
    labelled = labelled_stems([s.rel for s in game])
    stems = [st for st, _ in labelled.values()]
    asm_c, asm_h = make_asm_checks()
    stale, order = make_name_checks(game)
    proto_conflict, data_conflict = make_conflict_checks(game)
    per_file = {
        "extern_in_c": c_extern,
        "proto_in_c": c_proto,
        "typedef_record_in_c": c_typedef_record,
        "game_headers_in_src": game_header_in_src,
        "legacy_include": legacy_include,
        "label_types": make_type_label({pascal(st) for st in stems}),
        "d_refs": d_refs,
        "raw_offset": raw_offset,
        "ptr_casts": ptr_casts,
        "fn_casts": fn_casts,
        "volatile": make_spelling("volatile", False),
        "aligned": make_spelling("aligned", False),
        "section": make_spelling("section", False),
        "register": make_spelling("register", False),
        "asm_in_c": asm_c,
        "asm_in_h": asm_h,
        "preproc_if": preproc_if,
        "nonmatching": nonmatching,
        "comment_addr": comment_check(r"0x00[0-9A-Fa-f]{6}"),
        "comment_m2c": comment_check(r"\bm2c\b", re.I),
        "comment_match_word": comment_check(r"\bmatch(?:es|ing|ed)?\b", re.I, exclude=r"//\s*match:"),
        "comment_match_colon": comment_check(r"^//\s*match:"),
        "comment_regs": comment_check(REGS),
        "comment_offsets": offset_member_comments,
        "non_ascii": non_ascii,
        "m2c_locals": m2c_locals,
        "hex_names": regex_check(HEX_NAME),
        "match_artifacts": regex_check(MATCH_ARTIFACT),
        "raw_types": raw_types,
        "inline_address": inline_address,
        "proto_conflict": proto_conflict,
        "data_conflict": data_conflict,
    }
    whole = {
        "label_funcs": make_label_funcs(stems),
        "label_files": label_files(labelled),
        "symbol_table": symbol_table,
        "stale_names": stale,
        "function_order": order,
        "forbidden_files": forbidden_files,
        "file_modes": file_modes,
        "line_endings": line_endings,
        "format": format_check(["src", "include"]),
    }
    if not quick:
        cfiles = [s.rel for s in game if s.rel.endswith(".c") and s.rel.startswith("src/game/")]
        whole["period_warnings"] = period_warnings(cfiles)
        whole["clang_errors"], whole["clang_warnings"] = clang_diagnostics(cfiles)
    info = {
        "kept_decl": kept_decl,
        "kept_volatile": make_spelling("volatile", True),
        "kept_aligned": make_spelling("aligned", True),
        "kept_section": make_spelling("section", True),
        "kept_register": make_spelling("register", True),
    }
    return per_file, whole, info


def read_floors():
    floors, order = {}, []
    if os.path.exists(FLOORS):
        for line in open(FLOORS):
            parts = line.split("#")[0].split()
            if len(parts) == 2:
                floors[parts[0]] = int(parts[1])
                order.append(parts[0])
    return floors


def write_floors(floors):
    with open(FLOORS, "w") as f:
        f.write("# The most findings each tools/lint.py check may report (AGENTS.md, rules 13-28).\n"
                "# `tools/lint.py --update` lowers these to the current counts; it never raises one.\n"
                "# Raising a floor is a hand edit with a reason in the commit message.\n")
        for name in DESCRIPTIONS:
            if name in floors:
                f.write(f"{name:<22} {floors[name]:>6}   # {DESCRIPTIONS[name]}\n")


def read_legacy():
    if not os.path.exists(LEGACY):
        return None
    return {l.strip() for l in open(LEGACY) if l.strip() and not l.startswith("#")}


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("checks", nargs="*", help="with -v: list only these checks")
    ap.add_argument("-v", "--verbose", action="store_true", help="list the offending lines")
    ap.add_argument("--update", action="store_true", help="lower the floors to the current counts")
    ap.add_argument("--quick", action="store_true", help="skip the compiling checks")
    ap.add_argument("--list", action="store_true", help="list the checks")
    ap.add_argument("--init", action="store_true", help=argparse.SUPPRESS)  # set every floor
    args = ap.parse_args()
    if args.list:
        for k, v in DESCRIPTIONS.items():
            print(f"{k:<22} {v}")
        return 0

    game = [Source(p) for p in game_files()]
    per_file, whole, info = build_checks(game, args.quick)

    findings = {}
    for name, fn in per_file.items():
        findings[name] = [(s.rel, line, text) for s in game for line, text in fn(s)]
    for name, fn in whole.items():
        findings[name] = fn()
    game_set = {s.rel for s in game}
    for name in ("format", "period_warnings", "clang_errors", "clang_warnings"):
        if name in findings:  # the game's share; the SDK's goes on the informational line
            # a compiler diagnostic in an include/sdk header that a game unit includes counts
            # for the game (rule 28 covers all of include/)
            mine = (lambda f: f in game_set or f.startswith("include/")) if name != "format" \
                else (lambda f: f in game_set)
            sdk_part = [f for f in findings[name] if not mine(f[0])]
            findings[name] = [f for f in findings[name] if mine(f[0])]
            findings["sdk:" + name] = sdk_part

    # A D_ placeholder for data no unit owns yet is honest (rule 5), also in new code: in a
    # file that is not legacy it is reported on the info line, not held to the floor.
    legacy_files = read_legacy()
    new_d_refs = 0
    if legacy_files is not None and "d_refs" in findings:
        kept = [f for f in findings["d_refs"] if f[0] not in game_set or f[0] in legacy_files]
        new_d_refs = len(findings["d_refs"]) - len(kept)
        findings["d_refs"] = kept

    counts = {k: len(findings[k]) for k in DESCRIPTIONS if k in findings}
    extra = {"d_refs_new": new_d_refs,
             "c_files": sum(s.rel.endswith(".c") and s.rel.startswith("src/game/") for s in game),
             "func_names": sum(len(re.findall(r"\bfunc_[0-9A-F]{8}\b", s.code)) for s in game)}
    for name, fn in info.items():
        extra[name] = sum(len(fn(s)) for s in game)

    if args.verbose:
        for name in DESCRIPTIONS:
            if name in findings and (not args.checks or name in args.checks) and findings[name]:
                print(f"== {name}: {DESCRIPTIONS[name]}")
                for f, line, text in findings[name]:
                    print(f"{f}:{line}: {text}")

    print("lint " + " ".join(f"{k}={v}" for k, v in counts.items()))
    print("lint-info " + " ".join(f"{k}={v}" for k, v in extra.items()))

    sdk = [Source(p) for p in sdk_files()]
    sdk_counts = {}
    for name in ("extern_in_c", "proto_in_c", "d_refs", "raw_offset", "volatile", "preproc_if",
                 "comment_addr", "comment_match_colon", "m2c_locals", "non_ascii"):
        sdk_counts[name] = sum(len(per_file[name](s)) for s in sdk)
    for name in ("format", "period_warnings", "clang_errors", "clang_warnings"):
        if "sdk:" + name in findings:
            sdk_counts[name] = len(findings["sdk:" + name])
    print("lint-sdk (informational) " + " ".join(f"{k}={v}" for k, v in sdk_counts.items()))

    floors = read_floors()
    if args.init:
        write_floors(counts)
        print(f"wrote {os.path.relpath(FLOORS, ROOT)}")
        return 0
    if args.update:
        changed = {k: min(floors.get(k, v), v) for k, v in counts.items()}
        changed.update({k: v for k, v in floors.items() if k not in counts})
        lowered = [f"{k} {floors[k]}->{changed[k]}" for k in counts if k in floors and changed[k] < floors[k]]
        write_floors(changed)
        print("floors lowered: " + (", ".join(lowered) if lowered else "none"))
        floors = changed

    fail = []
    for k, v in counts.items():
        if v > floors.get(k, 0):
            fail.append(f"{k}={v}>{floors.get(k, 0)}")

    legacy = read_legacy()
    new_bad = defaultdict(list)
    if legacy is not None:
        for name, fs in findings.items():
            if name.startswith("sdk:"):
                continue
            for f, line, text in fs:
                if f in game_set and f not in legacy:
                    new_bad[f].append(f"{name}: line {line}: {text}")
    for f, items in sorted(new_bad.items()):
        fail.append(f"new file {f} has {len(items)} violation(s)")
        for it in items[:20]:
            print(f"  {f}: {it}")

    if fail:
        print("LINT FAIL: " + "; ".join(fail))
        return 1
    print("LINT OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
