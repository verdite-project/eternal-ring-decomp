/* The arena carve of the memory pool, optionally back to its default layout. */
#include "common.h"
#include "game/core.h"

void Memory_ConfigureArenas(s32 reset_defaults) {
    u8 *cursor;

    memory_arena = &memory_arena_work;
    if (reset_defaults == 1) {
        memory_arena_main_offset = MEMORY_ARENA_MAIN_OFFSET;
        memory_arena_primary_size = MEMORY_ARENA_PRIMARY_SIZE;
        memory_arena_mid_size = MEMORY_ARENA_MID_SIZE;
        memory_arena_tail_size = MEMORY_ARENA_TAIL_SIZE;
    }

    cursor = memory_arena_main_offset + memory_pool_storage;
    memory_arena->primary_base = cursor;
    memory_arena->primary_cursor = cursor;
    Memory_ZeroWords(cursor, memory_arena_primary_size >> 2);
    cursor += memory_arena_primary_size;
    memory_arena->mid_base = cursor;
    cursor += memory_arena_mid_size;
    memory_arena->tail_base = cursor;
    memory_arena->tail_cursor = cursor;
    /* retail calls it with no prototype in scope (implicit int) */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(cursor, memory_arena_tail_size >> 2);
}
