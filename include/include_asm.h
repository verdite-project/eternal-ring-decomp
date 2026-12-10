#ifndef INCLUDE_ASM_H
#define INCLUDE_ASM_H

/*
 * INCLUDE_ASM(name);  at file scope, in address order between the C functions
 * of a unit: the retail code of a function the unit does not match yet.
 *
 * tools/disasm.py writes asm/funcs/<name>.s from the retail ELF alone: the
 * function's instructions, its float literals as the li.s gcc writes (so the
 * assembler puts them in .lit4 at this point of the unit), and the strings
 * and jump tables it owns in .rodata/.sdata. Replacing the line with the
 * matched C function emits the same pieces at the same place. The function
 * is defined as a global symbol; declare it without `static` until it is
 * matched. See docs/BUILD.md.
 */
#define INCLUDE_ASM(NAME) __asm__(".include \"funcs/" #NAME ".s\"")

#endif
