/* Effect slot clearing, stage hook wrappers, and render mask configuration. */
#ifndef ER_CORE_GAME_LOOP_C_H
#define ER_CORE_GAME_LOOP_C_H

#include "common.h"
#include "game_work.h"

extern u8 D_001FF8AF[];
extern u32 memory_work_buf_primary[];

extern void Memory_ZeroWords(void *dst, s32 word_count);
#endif
