# Contributor rules

The rules for every change to this repository, by people and by coding agents alike. They are
written for **writing a function the first time**: nothing lands that would need a cleanup pass
later. `tools/lint.py` checks the mechanical half (see [Checks](#checks)); the rest is on the
author and the reviewer.

## The one hard rule
1. The full build ends with the ROM SHA-1 check OK (`build/er.rom: OK (matches retail)`), and
   `tools/lint.py` passes. Every commit does both.

## Names
2. Functions are `Module_VerbNoun`. Types are PascalCase. Globals, members, parameters and locals
   are snake_case. No `g` prefix. No address, certainty or work-batch suffix in any identifier
   (`core_w44_b_init_stage_resources` is not a name: `w44_b` is a work batch).
3. A name is a claim. It must be justified in one sentence from this repository's code or the
   retail disc (strings, tables, data it reads). Other games' decompilations are leads, never
   evidence. An honest `func_<ADDR>` beats a guessed name. Name what the function does
   (`Enemy_TurnToPlayer`), never its position (`ThinkMode6Step5`).
4. [`docs/FUNCTION_NAMES.md`](docs/FUNCTION_NAMES.md) is the single record: one row per named
   function with certainty 0-3 and its evidence (3 = clear from the function itself; 2 = from
   callers/callees or the game data it reads; 1 = subsystem clear, role guessed; 0 = best
   guess), plus a change log (date, address, old -> new, certainty, evidence). Every rename gets
   a log row: use `tools/rename.py`. After a rename, check docs and comments for the old name
   (`rename.py` lists them).
5. Honest placeholders: functions `func_<ADDR>`; data not yet owned by a C unit `D_<ADDR>` (the
   count may only fall); struct members `unk_<hex offset>`, gaps `pad_<hex offset>[n]`, unknown
   bits `unk_<byte>_<bit>`. Offsets never go into real names.
6. Locals and parameters get role names on the first match (`flags`, `index`, `result`,
   `target_pos`). No `argN`, `var_`, `temp_`, `spXX`, register names. `i`, `n`, `p`, `x` are
   fine.
7. Read the dispatcher, table or SDK call before naming a `Start`/`Step`/`Cmd`/`Proc`/`Get`
   function. A wrapper and its callee may not justify each other.

## Files and translation units
8. `src/game/<subsystem>/` tree; files are named for what they hold (`actor_motion.c`), never
   for a work batch or a fragment number.
9. One `.c` file is one retail translation unit. Unmatched functions of that unit sit in the
   same file as `INCLUDE_ASM` lines in address order. No one-function-per-file, no `.c` included
   from a `.c`. Unit boundaries come from evidence: data and literal order, `static` callees,
   per-unit flags, `__FILE__` strings.
10. Every data object is defined in the `.c` file that owns it, in retail layout order, once that
    unit's data layout is known. No data dumping ground, no `data.h`.
11. Strings used by one unit are written as literals. Float constants are written as literals
    (with the exact decimal retail's assembler needs), never read through an extern.

## Headers and declarations
12. One header per subsystem, `include/game/<subsystem>.h`, laid out as: constants, forward
    types, type definitions, extern data, prototypes, inline functions. Self-contained. Records
    shared by several subsystems go in `include/common.h` or `include/<thing>.h`. No per-unit
    headers; a file not in `config/lint_legacy.txt` includes none of the old ones under `src/game`
    (lint `legacy_include`).
13. One declaration each. A function has exactly one prototype, in the header of the subsystem
    that defines it. A global is declared once there. **No `extern` and no non-static prototype
    in a `.c` file.** File-local functions are `static`.
14. One struct definition per real object, in its header. No "view" structs (per-file partial
    copies with pad gaps), no types named after the file or function that uses them, no
    `typedef struct` in a `.c` unless truly private to it, no raw offset access (`p + 0x24A0`,
    `*(s32 *)((u8 *)p + 0x1C)`). A new member you discover goes into the one definition.
15. If callers seem to need different prototypes, find the real cause first (argument/return
    width, signedness, float/int order, a missing prototype in retail) and record the finding in
    [`docs/MATCHING.md`](docs/MATCHING.md). A file-local declaration is the last resort and
    carries a one-line reason. Where retail called a function with no prototype in scope, the
    caller keeps such a declaration (`extern s32 Fn(...);`, reason on the line above) if the true
    prototype's header is not otherwise needed there; if it is, the call is written
    `CALL_UNPROTOTYPED(s32, Fn, (params))(args)` (`include/common.h`) instead, since a second
    declaration would conflict. No other function-pointer cast (lint `fn_casts`).
16. SDK functions are declared once, with the SDK's real prototypes and records, in
    `include/sdk/*.h`. Never re-declare them in game code. Hardware registers go through register
    macros (`include/sdk/eeregs.h`; the `volatile` lives in the macro).
17. Every declaration of a global agrees with its definition. Never read a global through a cast
    to another type (it changes gp-relative vs absolute addressing as well as being wrong).

## Types
18. Fix the declaration, not the call: minimise casts. `Vec`/`Mtx` (or the SDK vector types) for
    vectors and matrices, `char` only for text, real pointer types instead of `void *`/`s32`.
19. Game code uses the `include/types.h` typedefs (`s32`, `u8`, `f32`), never raw `int`/`float`.
    Pointer-sized integers are `sptr`/`uptr`, only where retail does integer address arithmetic.
    `sizeof(T)` instead of literal sizes.
20. Enums and defines for ids, cases, kinds and bit flags only when every value is evidenced;
    otherwise plain integers. Decimal for quantities, hex for addresses, masks and ids.

## Spelled that way for the match
21. `volatile`, `__attribute__((aligned))`, `section` attributes, `register`, odd index
    spellings, `pad`/`unused` locals, empty statements and file-local declarations are allowed
    only when the plain form fails, and each carries a one-line comment saying why (on the same
    line or the line before). Try the real cause first (right type, right prototype, right unit).
22. No `#if`/`#ifdef` to please a compiler. No `NONMATCHING` C under `src/`: a function is
    matched C or it is `INCLUDE_ASM`. Best attempts that do not match yet live only in
    `docs/near_misses/`, which nothing builds or lints.
23. No inline asm in `.c` files. VU0/COP2 code may use asm only as a macro defined in a header.
    The R5900 cache prefetch `pref` is written with `EE_PREFETCH(hint, addr)` from
    `include/ee_cache.h`, the only non-VU0 asm macro allowed so far (provisional, pending the
    maintainers' decision: `docs/PLAN.md`, open decision 2).
24. Per-unit compiler options live only in `config/game_cflags.txt`, one unit per line, with a
    comment saying why. A unit that needs its own flags is evidence of a separate retail unit.
25. A static inline that reproduces retail inlining is named `<Function>Inline`; shared ones live
    in the subsystem header.

## Comments, format, warnings
26. No addresses, offsets, register talk, "matches", "m2c", banners or narration of the
    decompilation in comments. Do not document game logic. Keep a comment only for a constraint
    the code cannot state: a retail quirk, a hardware need, a kept-for-match reason (a plain
    one-line reason; the old `// match:` prefix is not used for new comments). ASCII only.
27. Run `FORMAT_UNCRUSTIFY=1 tools/format.py <files>` (or `--uncrustify`) on every touched file
    before every commit; lint `format` checks with uncrustify, so plain `tools/format.py`, which
    drops the blank lines uncrustify adds, makes it fail. `--check --uncrustify` must pass; files
    under `src/` and `include/` are committed mode 644, never executable (lint `file_modes`),
    with LF line endings (lint `line_endings`).
28. Zero warnings from the period build. Every file under `src/game` and `include/` passes modern
    clang `-fsyntax-only` with zero errors and zero warnings. No implicit `int`, no implicit
    returns, no call without a prototype in scope.

## Repository hygiene
29. No game content in the repo (no disc data, text dumps, extracted assets). Docs describe
    formats; tools regenerate content locally.
30. Commit messages: what, why, evidence, what was left and why. No machine paths (a home
    directory, a drive letter, a WSL path). A script-produced commit names its command. Few
    logical commits, each passing the build and lint.
31. Compiler facts go into `docs/MATCHING.md` only when verified by building, each with an
    example function.
32. Tools nobody uses are deleted. One-off task tooling stays out of tree.

## Working limits
33. After three distinct failed approaches on one function (or one typed rewrite), stop: keep it
    as `INCLUDE_ASM` (or on its old form), record the best attempt as
    `docs/near_misses/<name>.c` (what was tried and ruled out in `<name>.md`, header changes it
    needs in `<name>.headers.diff`) and update its row in `docs/NEAR_MISSES.md`, move on. When a
    function matches, its draft and row go in the same commit.
34. Agents work alone: no sub-agents. No `git stash` when several worktrees share one
    repository. Stay in your own checkout and branch; a shared header has one owner at a time.
35. Report what was verified by building separately from what was inferred.

## Checks

`tools/lint.py` turns rules 2-28 into counts, one per check (`tools/lint.py --list`). Each count
is held to a floor in `config/lint_floors.txt`; the floors are where the tree stood when the
checks arrived, and they only go down:

    tools/lint.py                # all checks; exit 1 if a count is above its floor
    tools/lint.py -v CHECK...    # the offending lines of those checks
    tools/lint.py --quick        # without the two compiling checks (period warnings, clang)
    tools/lint.py --update       # after a cleanup: lower the floors to the new counts

`--update` never raises a floor. Raising one is a hand edit to `config/lint_floors.txt`, with
the reason in the commit message. A game `.c` or `.h` that is not listed in
`config/lint_legacy.txt` is new and must have no finding at all. The one exception is a
`D_<ADDR>` placeholder for data no unit owns yet (rule 5): in a new file it is counted on the
info line as `d_refs_new`, not as a finding. Name the object instead whenever the code shows
what it is.

## Notes on ee-gcc carried over from another project

These held in the Shadow Tower Abyss decomp. **Verify each under this project's ee-gcc
2.9-ee-991111-01 before relying on it**; a confirmed one moves to `docs/MATCHING.md` with its
example function.

- Compile from the source's directory with its bare file name (`__FILE__` ends up in the
  binary).
- `LC_ALL=C`, the `period_obstack` preload, 32-bit glibc 2.42 or newer, no spaces in the
  checkout path.
- Uninitialised globals are commons; the linker script lists `<obj>(.bss COMMON)` per object to
  keep link order. Explicit zero initialisers go to `.sdata`. Arrays and records align to 8.
- `-G 8`: a known-size extern of 8 bytes or less is gp-relative; an incomplete-array extern
  forces `lui`/`addiu`.
- Independent constant stores come out in reverse source order. Switch layout follows source
  order. `movz`/`movn` sense follows the ternary orientation. The callee's declared return type
  moves registers (confirmed here, see `docs/MATCHING.md`). Reading fields into locals before a
  `switch` stops hoisted loads.
- When a function resists, compare RTL dumps (`-da`, `-fsched-verbose=6`) instead of permuting
  blindly.
