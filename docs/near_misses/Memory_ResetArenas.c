/*
 * Memory_ResetArenas (0x101270): exact, blocked by rule (a raw pointer cast; see Memory_ResetArenas.md).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs game/item.h in its unit.
 */
void Memory_ResetArenas(void) {
    MemoryArena *arena = &memory_arena_work;
    u8 *pool = memory_pool_storage;
    u8 *cursor;

    cursor = memory_arena_main_offset + pool;
    /* exact only through this cast (see Memory_ResetArenas.md) */
    *(u8 **)&arena->primary_base = cursor;
    arena->primary_cursor = cursor;
    cursor += memory_arena_primary_size;
    arena->mid_base = cursor;
    D_0035B86C = memory_arena_sub_offset + pool;
    cursor += memory_arena_mid_size;
    D_0035B864 = pool;
    D_0035B870 = pool;
    memory_arena = arena;
    arena->tail_base = cursor;
    arena->tail_cursor = cursor;
}
