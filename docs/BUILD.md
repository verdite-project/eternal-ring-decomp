# Build

`make` (or `./build.sh`) goes from a checkout with the disc image at
`baserom/er_us.iso` to `build/er.rom` and checks its SHA-1 against
`config/sha1sums.txt`. `make clean` removes everything the build writes;
`make progress` builds and prints the objdiff progress report.

## Pipeline

Each step runs only when its inputs changed (`build.sh` decides).

| Step | Input | Output |
| --- | --- | --- |
| `tools/setup.sh` | `tools/requirements.txt` | `.venv`, `tools/cc/` (period compilers, ld 2.10, objdiff-cli) |
| `tools/extract_elf.py` | the disc image | `baserom/us/SLUS_200.15`, `baserom/us/er.rom` |
| `tools/disasm.py` | baserom, `config/er.us.yaml`, `config/symbol_addrs.txt` | `asm/funcs/<name>.s` (one per retail function), `asm/funcs/index.txt`, `build/funcs_syms.ld` |
| `tools/carve.py` | every unit under `src/`, `include/`, `config/`, `asm/funcs/` | `build/er.us.yaml`, `build/link_order.us.txt`, `build/symbol_addrs.carve.txt` |
| `tools/split.py` | `build/er.us.yaml` | the rest of `asm/`: gap units `asm/text_*.s`, `asm/data/*.s`, `asm/matchings/<unit>/` |
| `tools/gen_ninja.py` | link order | `build.ninja`, `build/er.ld`, `objdiff.json` |
| ninja | | `build/src/**.o`, `build/er.elf`, `build/er.rom`, `build/er.ok` |

- **disasm** runs splat over the whole retail `.text` as one C segment and
  rewrites each function file for inclusion into compiler output (below). It
  reads nothing the units produce, so a unit can include retail asm before
  carve compiles it. `tools/disasm.py --verify` assembles every file alone
  and compares it with retail; `--report` lists the section-piece analysis.
- **carve** compiles every unit (`tools/compile_c.sh`) and places it in the
  retail image by masked byte search of `.text` and by the relocations into
  its data sections. Every unit must be placed whole with every byte equal,
  or the build stops: each unit is proven byte-identical on its own. Unclaimed
  stretches become splat "gap" units. A non-zero stretch that the 8-byte
  alignment of a `.text` gap unit would skip starts the gap unit itself; one
  at an address no unit can start at fails the build, naming the address
  (ld would otherwise fill it with zeros and only the SHA-1 would notice).
- **link**: ld 2.10 with `build/er.ld` (the retail section addresses, inputs
  in link order) and three implicit scripts: splat's
  `config/undefined_{syms,funcs}_auto.txt` and `build/funcs_syms.ld`, which
  PROVIDEs the retail address of every symbol `asm/funcs/` references.

Per-unit compiler flags: `config/game_cflags.txt`, one line `<path> <flags>`
with a comment saying why; the flags replace the game default
`-G 8 -fno-edge-lcm` (docs/MATCHING.md says why).

## INCLUDE_ASM

A `.c` file is one retail translation unit. Functions not matched yet are
`INCLUDE_ASM(name);` lines at file scope, in address order between the C
functions (`include/include_asm.h`):

    #define INCLUDE_ASM(NAME) __asm__(".include \"funcs/" #NAME ".s\"")

gcc 2.9 writes a top-level asm statement in source order among the
functions, so the included code lands at its retail place; the game
assembler gets `-I asm`. `asm/funcs/<name>.s` holds:

- `.set noreorder` / `.set noat` around the code and `.set at` /
  `.set reorder` after it (gcc's output is in reorder mode; the patched
  ee-as 2.9 fills delay slots there, and must leave retail code alone);
- labels written out (`.globl`, `.type`, `.size`, local `.L` labels) instead
  of macro.inc, which the compiler output does not include;
- gp-relative operands in the form ee-as 2.9 takes: `lw $2, sym` with
  `.extern sym, 4` (it has no `%gp_rel`);
- **the section pieces the function owns**, so the unit's sections stay
  contiguous and in order with the function in asm:
  - each `.lit4` load is written as the `li.s $fN, <value>` gcc writes
    (value in gcc's `%.20e` form); the assembler then allocates the literal
    itself at that point of the unit, as it does for C;
  - its strings (`.rdata`, `.align 3`; strings of 8 bytes or less go to
    `.sdata`) and jump tables (`.rdata`, `.align 4`, entries are the local
    `.L` labels) are written ahead of the code under local labels with the
    names the code uses (`D_XXXXXXXX`, `jtbl_XXXXXXXX`);
  - a local array initialiser (copied to the stack) is referenced only at
    its start: a string piece followed by unreferenced non-zero bytes up to
    the function's next piece is such a block, and the function owns all of
    it (`func_001694A0`'s 0x80 bytes of element names at 0x354ED0).

A piece belongs to the lowest-address function that references it, if
only functions reference it, only by address (`lui`/`addiu`, `la`), and it
reads as a NUL-terminated string at an 8-aligned address (a lone NUL
followed by non-zero bytes before the next symbol is not `""` but a table
whose first byte is zero: `func_00127868`'s position table at 0x354410,
copied through a pointer, so the code only takes its address); a jump table is
a run of words pointing into the function that references it. Everything
else (variables, tables, data that data points at) is file scope and stays
where it is: in a gap data unit, referenced by name, until the unit defines
it in C. Two exceptions keep a function's pieces in their retail places: a
string that data also points at but that lies between two pieces of the
function taking its address is that function's literal (`func_001C3118`'s
`"ETERNAL.ICO"`, which `func_001C4B40`'s initialiser also points at), and
zero bytes beyond the alignment between two pieces of one function are
written out as `.space` (a dead literal; `func_001C2448`'s C keeps
the 16 bytes before its jump table as an unread `static const` declared after its last
string).

The function is a global symbol. objdiff must not count it as matched:
for a unit with INCLUDE_ASM lines, `gen_ninja.py` builds the objdiff base
object `build/base/src/<path>.c.o` as a copy of the compiled unit with
those function symbols renamed (`~` replaces their first letter), and the
unit is not `complete`. Progress therefore counts only C functions.

Names: the files use `config/symbol_addrs.txt` names, otherwise
`func_`/`D_`/`jtbl_` + address. A name a unit gives a function that
`symbol_addrs.txt` does not list is fine: the asm calls `func_XXXXXXXX`,
which `build/funcs_syms.ld` resolves to the same address.

## ee-gcc 2.9 section layout (verified)

Verified by building with ee-gcc 2.9-ee-991111-01 `-O2 -G 8` and the
patched ee-as 2.9, and over the whole retail image by `tools/disasm.py`:

- Functions are `.p2align 3`. `.extern` lines come at the end of the
  output file, so the assembler decides gp-relative access at the end of
  the file (relaxation), from the `.extern` sizes and definitions it saw.
- Float constants are `li.s`; the assembler puts the word in `.lit4` with
  one word per load site, no pooling, unless the value has a zero half
  (then `lui`/`mtc1`, no literal). Retail agrees: all 2817 `.lit4` words
  have exactly one `lwc1` site, each function's literals are consecutive in
  load-site order, and they rise with function address across the game.
  An initialized `static f32` goes to `.sdata`, an array initializer to
  `.rdata` (test unit compiled by hand). The `.sdata` floats game code reads
  are variables, not constant pools: their order does not follow function
  order (e.g. 0x0035BA08..0x0035BA2C).
- String literals go to `.rdata` with `.align 3` (`.sdata`, `.align 3`, up
  to 8 bytes), emitted while the function that first uses them is compiled
  (`movie_slots.c`, `iop_boot.c`); a string used again later in the unit is
  not emitted again. Jump tables go to `.rdata` with `.align 4`, emitted in
  the middle of their function (`ring_ops2.c`). Retail string and table
  pieces rise with function address everywhere except the places listed in
  the header of `asm/funcs/index.txt` (file-scope string tables between
  them, and libc).
- Swapping C for INCLUDE_ASM keeps every section byte-identical:
  `map_w35_j_leap_attack` (2 literals), `save_w41_a_step_vm` (jump table)
  and `Movie_PlayEndingStaff` (2 strings) were replaced by their INCLUDE_ASM
  lines and the ROM still matched. The pilot units `map_w35_j`, `item_act_b`
  (a `.rodata` string and nine `.sdata` strings), `save_w41_a` (C and asm
  jump tables) and `core_w43_i` were merged from fragments with asm between.

## Working with units

    tools/unit.py funcs 1459A8 145E08          # retail functions + pieces in a range
    tools/unit.py merge src/game/map/x.c src/game/map/x.c src/game/map/x2.c
    tools/unit.py new src/game/core/y.c 100F70 101160
    tools/unit.py check src/game/map/x.c       # per-function + per-section verdict
    tools/match.py diff src/game/map/x.c       # side-by-side of differing functions
    tools/match.py asm func_001459A8           # splat's asm, for m2c / decomp.me
    make                                       # full build + ROM SHA-1

`merge` needs a built tree (unit positions come from `build/er.us.yaml`).
It joins the fragments in address order, writes INCLUDE_ASM lines for the
functions between them, merges the `#include` lines and deletes the other
fragments; fold repeated declarations by hand (a repeated typedef does not
compile). It refuses if another unit lies between two fragments: such
fragments are either one unit with that one too, or different units.

To match a function: replace its `INCLUDE_ASM(f);` line with the C
function (plus its declaration in the subsystem header) and rebuild.

Traps:

- An INCLUDE_ASM function must not be declared `static` (gcc warns that it
  is never defined). Make it static when it is matched.
- Put INCLUDE_ASM lines between functions, not between two data
  definitions of one section: the included file ends in `.text`, and gcc,
  which does not see the switch, would put the next definition there.
- A string shared by two functions belongs to the first. If the first is
  still asm and a later one is C, the C emits a second copy: match the
  first one first.
- A unit whose functions own pieces with file-scope data between them (see
  the index header) builds only once that data is defined in C at its
  place.
- A file-scope variable the asm references by `D_XXXXXXXX` should be
  named in C under that name or another; if C defines it `static` under
  the same `D_` name, the asm's `.extern` makes it global.
- Units are placed by masked byte search: a unit consisting of very short
  INCLUDE_ASM functions only may match in several places; INCLUDE_ASM
  names (`func_XXXXXXXX` or `symbol_addrs.txt`) pick the right one.

## Unit notes

Merges are proven only by the build staying byte-identical; a merge that shifts bytes is a
boundary and is recorded here.

| unit | merged | result |
| --- | --- | --- |
| core/memory.c 0x101160-0x1012C8 | Memory_InitArenas + memory.c + INCLUDE_ASM Memory_ResetArenas | accepted; Memory_ConfigureArenas (0x1012C8-0x101370) is a unit of its own, core/memory_config.c: it calls Memory_ZeroWords without a prototype in scope (`jal` + epilogue where Memory_InitArenas ends in `j`) |
| entity/entity_ops5.c 0x12FBE8-0x12FCA0 | entity_try_apply + func_0012FC38 (inlines entity_try_apply, so one unit) | accepted |
| ui/status_panel.c 0x168CD8-0x16B438 | item_act_b.c + text_001694A0 (asm) + sound_w49_i.c + status_panel.c: `.sdata` literals `"~%3d"`, `"~/%3d"`, `"~%7d"`, `" H P"`, ... of StatusPanel_DrawStats (0x169020) are read by func_001694A0 and StatusPanel_DrawElementPowers; with StatusPanel_DrawElementPowers in C the compiled unit's `.sdata` is retail's 0x5A bytes (one `"~%3d"`) | accepted; the retail unit continues to at least 0x1748E0 (same literals in func_0016CAC0 .. func_0016DFF8, `"r"` in ControllerMenu_Update), pending |
| ui/status_panel.c 0x168CD8-0x1717A8 | + effect_emit_a.c, list_menu.c, effect_emit_a2.c, item_w28_i.c, item_act_c.c, item_act_c2.c, item_act_d.c and the asm between them: func_0016CAC0, func_0016DA60 and func_0016DFF8 read `.sdata` format literals of StatusPanel_DrawStats, func_0016DFF8 reads func_001694A0's element-name initialiser block, func_0016DA60 reads func_0016C2D8's 0x40-byte initialiser block, func_0016CAC0 reads ListMenu_Update's format literal, func_0016FB60 and func_00170AC0 read item_act_d_draw_page_tabs' literals; built as one unit with the fragments' strings written as literals the ROM matches | accepted (gate); the unit still continues past 0x1717A8 |
| ui/status_panel.c 0x168CD8-0x1748E0 | + item_act_d2.c, item_act_e.c and the asm between them (func_00171880 .. ControllerMenu_Update): ControllerMenu_Update reads the `"r"` .sdata literal of StatusPanel_DrawElementPowers; built as one unit the ROM matches | accepted (gate); nothing found yet that ties 0x1748E0 onwards to it |
| ui/load_save_shop.c 0x1748E0-0x175D38 | new unit (load/save screens, gem shop): no literal, initialiser or static is shared with status_panel.c, so no evidence either way; it may yet be part of it | accepted (gate), boundary unproven |
| ring/ring_equip_labels.c 0x166260-0x166410 | func_00166260 (INCLUDE_ASM) + ring_ops6.c: RingMenu_FormatEquippedLabels and ring_format_accessory_name both print `""` and `"\x01%s"`; built as one unit the literals land once at retail 0x35C1E0/0x35C1E8 | accepted (gate) |
| save/save_ops.c 0x1C4240-0x1C46C4 | INCLUDE_ASM func_001C4240, func_001C4390 + the five McSave_Show functions (.rodata 0x356788, 0xC2 bytes) | accepted; now part of save/mc_save_load.c |
| save/mc_save_load.c 0x1C20E8-0x1C4DEC | mc_card_check.c, ui_ops3.c, 9 INCLUDE_ASM + ui_ops4.c, ui_ops5.c, save_ops.c, mc_no_space_prompt.c, save_ops2.c, save_pack.c, save_ops3.c: `"/BISLUS-20015"` and `"%s%02d/icon.sys"` of func_001C2448 are read by func_001C3118, `"ETERNAL.ICO"` of func_001C3118 is pointed at by func_001C4B40's initialiser; func_001C2448 shows McSave_CheckCard's `"Checking MEMORY CARD(PS2)..."` | accepted (needed the two disasm.py piece rules above); the retail unit probably starts at McSave_UpdateScreen (0x1C1928) |
| script/script_vm.c 0x1BCD68-0x1BE2C4 | func_001BCD68 (only the VM calls it), libdev_ops6.c, libdev_ops7.c, save_w41_a.c, save_w32_j.c, event_ops.c + 13 INCLUDE_ASM (the .sbss statics 0x35C54C/0x35C550 and the global variable block 0x1B1EEB0 are read across the fragments) | accepted |
