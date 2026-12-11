/*
 * func_00127840 (0x127840): near 6 of 8.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "include_asm.h"

INCLUDE_ASM(func_001276B0);

void func_00127840(s32 index) {
    TextureTableHeader *table;
    TextureTableEntry *entry;
    u8 *base;
    TextureChunkAddr chunk;

    base = (u8 *)memory_arena->pad_14[2];
    table = (TextureTableHeader *)base;
    entry = table->entries;
    chunk.addr = (u32)base + entry[index - 1].offset;
    Texture_LoadTm2((TextureHeader *)chunk.ptr);
}
