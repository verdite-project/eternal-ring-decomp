/* Core memory arena layout and word-level clear/copy helpers. */
#ifndef ER_CORE_MEMORY_H
#define ER_CORE_MEMORY_H

#include "common.h"
#include "game/core.h"

#define MEMORY_POOL_CLEAR_WORDS 0x540000
#define MEMORY_ARENA_SUB_OFFSET 0x30000
#define MEMORY_WORK_BUF_PRIMARY_WORDS 0x4800
#define MEMORY_WORK_BUF_SECONDARY_WORDS 0x6000

extern u32 memory_arena_sub_offset;
extern u8 *D_0035B86C;
extern u8 *D_0035B870;
extern u8 *memory_main_pool_addr;
extern u8 *stage_asset_buf_a;
extern u8 *stage_asset_buf_b;
extern u8 *stage_asset_buf_c;
extern u8 D_0185C700[];
extern u8 D_018BC700[];
#endif
