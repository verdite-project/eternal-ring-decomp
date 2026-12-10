/* Core display double-buffer swapping and GS GIF DMA transfer helpers. */
#ifndef ER_CORE_DISPLAY_H
#define ER_CORE_DISPLAY_H

#include "common.h"
#include "sdk/libgraph.h"
#include "game_work.h"

extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern u8 D_0032EAE0[];
extern s32 context1_buffer_half;
extern s32 context2_buffer_half;
extern s32 vsync_even_field;
#endif
