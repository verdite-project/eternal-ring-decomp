# sceSifWriteBackDCache

This is a 43-word assembly routine in
[`sifcmd_wb.c`](../../src/sce/libkernl/sifcmd_wb.c). Its source file has a
C extension, but the function report correctly excludes it from matched C.

## Range and loop structure

A nonpositive byte length returns immediately. Otherwise the first and last
addresses are rounded down to 64-byte lines. For a valid, nonwrapping input
range, the line count is the unsigned difference between those two aligned
addresses divided by 64, plus one. The final byte is at `addr + len - 1`,
so a range ending on a line boundary does not include the next line.

The first loop handles the remainder modulo eight, advancing by 64 bytes each
time. The second handles eight lines per iteration and advances 512 bytes.
The single-line path has two barriers around a cache operation. Each group
of eight has a leading barrier and another after every line. The disassembly
contains nine `cache 0x18` sites and eleven `sync` sites across the two loops.

## Why the original implementation remains

Every iteration requires cache maintenance and ordering. Replacing these
operations with ordinary loads, stores or `EE_PREFETCH` would change the
routine's observable effects. A C loop with those operations omitted would
have no useful effect. Rule 23 does not authorise an assembly macro for this
sequence. The loop description is retained here instead of an empty C body.

## Compiler support check

Standalone probes with both period compilers, ee-gcc 2.9-ee-990721 and
2.9-ee-991111-01, produced implicit declaration warnings for
`__builtin_mips_cache`, `__builtin___clear_cache`, `__builtin_mips_sync`
and `__sync_synchronize`. The assembly contained external calls or
tail jumps to those identifiers. None emitted the required cache
operation or barrier. This rules out those four spellings on the
project toolchains. It does not establish what a different compiler
might implement.
