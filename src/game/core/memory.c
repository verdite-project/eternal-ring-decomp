/* Memory pool clearing and initial arena partition setup. */
#include "common.h"
#include "core/game.h"
#include "game/core.h"
#include "core/memory.h"
#include "include_asm.h"

void Memory_InitArenas(void) {
    u8 *pool;

    pool = memory_pool_storage;
    Memory_ZeroWords(pool, MEMORY_POOL_CLEAR_WORDS);
    memory_arena_sub_offset = MEMORY_ARENA_SUB_OFFSET;
    memory_arena_main_offset = MEMORY_ARENA_MAIN_OFFSET;
    memory_arena_primary_size = MEMORY_ARENA_PRIMARY_SIZE;
    memory_arena_mid_size = MEMORY_ARENA_MID_SIZE;
    memory_arena_tail_size = MEMORY_ARENA_TAIL_SIZE;
    Memory_ResetArenas();
    memory_main_pool_addr = pool + memory_arena_main_offset;
    stage_asset_buf_a = D_0185C700;
    stage_asset_buf_b = D_0185C700;
    stage_asset_buf_c = D_018BC700;
    Memory_ZeroWords(memory_work_buf_primary, MEMORY_WORK_BUF_PRIMARY_WORDS);
    Memory_ZeroWords(active_actor_slots, MEMORY_WORK_BUF_SECONDARY_WORDS);
}

void Memory_ZeroWords(void *dst, s32 word_count) {
    u32 *cursor = (u32 *)dst;
    u32 remaining = word_count;

    while (remaining-- != 0) {
        *cursor++ = 0;
    }
}

void Memory_CopyWords(void *dst, const void *src, s32 word_count) {
    u32 *dst_words = (u32 *)dst;
    const u32 *src_words = (const u32 *)src;
    u32 remaining = word_count;

    while (remaining-- != 0) {
        *dst_words++ = *src_words++;
    }
}

INCLUDE_ASM(Memory_ResetArenas);
INCLUDE_ASM(Memory_ConfigureArenas);
