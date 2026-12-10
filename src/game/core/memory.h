/* Core memory arena layout and word-level clear/copy helpers. */
#ifndef ER_CORE_MEMORY_H
#define ER_CORE_MEMORY_H

#include "common.h"

#define MEMORY_POOL_CLEAR_WORDS 0x540000
#define MEMORY_ARENA_SUB_OFFSET 0x30000
#define MEMORY_ARENA_MAIN_OFFSET 0x200000
#define MEMORY_ARENA_PRIMARY_SIZE 0x1000000
#define MEMORY_ARENA_MID_SIZE 0x80000
#define MEMORY_ARENA_TAIL_SIZE 0x280000
#define MEMORY_WORK_BUF_PRIMARY_WORDS 0x4800
#define MEMORY_WORK_BUF_SECONDARY_WORDS 0x6000

/* the loaded stage file's header: its sound banks are found through sound_data (the voice
   headers and samples and the sequences) and sound_sizes */
typedef struct {
    u8 pad_000[0x124];
    u8 bgm_mode; /* 1: four sequences (day and night), else one */
    u8 bgm_kind;
    u8 pad_126[2];
    s32 sound_data
            [8]; /* 0, 1: sound effect voice header, samples; 2, 3: BGM voice; 4-7: sequences */
    s32 sound_sizes[8];
} StageHeader;

typedef struct {
    StageHeader *stage_header; /* 0x00 */
    u8 *primary_base; /* 0x04 */
    u8 *tail_base; /* 0x08 */
    u8 *primary_cursor; /* 0x0C */
    u8 *tail_cursor; /* 0x10 */
    u32 pad_14[3]; /* 0x14 */
    u8 *mid_base; /* 0x20 */
} MemoryArena;

extern MemoryArena memory_arena_work;
extern MemoryArena *memory_arena;
extern u32 memory_arena_primary_size;
extern u32 memory_arena_mid_size;
extern u32 memory_arena_tail_size;
extern u32 memory_arena_main_offset;
extern u32 memory_arena_sub_offset;
extern u8 *D_0035B864;
extern u8 *D_0035B86C;
extern u8 *D_0035B870;
extern u8 *memory_main_pool_addr;
extern u8 *stage_asset_buf_a;
extern u8 *stage_asset_buf_b;
extern u8 *stage_asset_buf_c;
extern u8 memory_pool_storage[];
extern u8 D_0185C700[];
extern u8 D_018BC700[];
extern u32 memory_work_buf_primary[];

void Memory_ZeroWords(void *dst, s32 word_count);
#endif
