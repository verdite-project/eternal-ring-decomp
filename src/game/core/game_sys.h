/* Stage model scroll helpers, GS VRAM strip shifts, and debug/effect utilities. */
#ifndef ER_CORE_GAME_SYS_H
#define ER_CORE_GAME_SYS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/libgraph.h"
#include "actor.h"

#define STAGE_SPR_BASE 0x70000000

typedef struct {
    u8 pad00[0x294]; /* 0x000 */
    u8 overlay_queue[4]; /* 0x294 */
} StageGameWork;

extern f32 sin_cos_table[];
extern sceVu0FMATRIX world_view_matrix;
extern StageGameWork game_work_state;
extern u8 menu_spell_slots[];
extern s8 D_003541F0[];
extern f32 D_00358CC4;
extern u32 game_frame_counter;
extern s8 D_0035B950[];

extern void FlushCache(s32 mode);
extern void LightMatrix_BuildScaled(void *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void Memory_ZeroWords(void *dst, s32 word_count);
extern s32 System_GuardCheckStubA();
extern void game_loop_a_send_vif1_light_packet(
        void *packet, sceVu0FMATRIX *view_mat, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void func_0010CA48(ModelInstance *model);
extern void func_00115CE8(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
        s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y);
extern s32 printf(const s8 *fmt, ...);
void stage_model_step_scroll_phase(ModelInstance *model);
void stage_model_wave_scroll_phase(ModelInstance *model);
void stage_model_draw_alt_pass(ModelInstance *model);
void gs_vram_shift_down(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y);
void gs_vram_shift_right(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_x);
s32 stage_debug_guard_log(s32 code, s32 result_val);
void stage_shift_overlay_queue(void);
void stage_clear_effect_slots(void);
#endif
