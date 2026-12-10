/* Stage model scroll helpers, GS VRAM strip shifts, and debug/effect utilities. */
#ifndef ER_CORE_GAME_SYS_H
#define ER_CORE_GAME_SYS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/libgraph.h"
#include "actor.h"
#include "game_work.h"

#define STAGE_SPR_BASE 0x70000000

extern f32 sin_cos_table[];
extern sceVu0FMATRIX world_view_matrix;
extern GameWork game_work_state;
extern u8 menu_spell_slots[];
extern s8 D_003541F0[];
extern u32 game_frame_counter;
extern s8 D_0035B950[];

extern void FlushCache(s32 mode);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern s32 System_GuardCheckStubA();
extern void func_0010CA48(ModelInstance *model);
extern void func_00115CE8(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
        s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y);
extern s32 printf(const s8 *fmt, ...);
#endif
