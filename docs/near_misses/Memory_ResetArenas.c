/*
 * Memory_ResetArenas (0x101270): near 5.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void Memory_ResetArenas(void) {
    MemoryArena *arena = &memory_arena_work;
    u8 *pool = memory_pool_storage;
    u8 *cursor;

    cursor = memory_arena_main_offset + pool;
    arena->primary_cursor = cursor;
    arena->primary_base = cursor;
    cursor += memory_arena_primary_size;
    arena->mid_base = cursor;
    D_0035B86C = memory_arena_sub_offset + pool;
    cursor += memory_arena_mid_size;
    arena->tail_base = cursor;
    D_0035B864 = pool;
    D_0035B870 = pool;
    memory_arena = arena;
    arena->tail_cursor = cursor;
}
