#ifndef ER_GAME_UI_H
#define ER_GAME_UI_H

#include "common.h"
#include "actor.h"

void ui_menu_effect_noop_a(void);
void ui_menu_effect_noop_b(void);
f32 ui_menu_effect_sin_acos_a(f32 value);
s32 ui_menu_effect_probe_max_a(void *probe_pos, f32 *out_max);
f32 ui_menu_effect_sin_acos_b(f32 value);
s32 ui_menu_effect_probe_max_b(void *probe_pos, f32 *out_max);
void ui_menu_effect_calc_radial_offset(s32 slot_index, s32 step, f32 *out_vec);
f32 ui_menu_effect_sin_acos_c(f32 value);
s32 ui_menu_effect_probe_max_c(void *probe_pos, f32 *out_max);
void ui_menu_effect_step_back_by_rot(f32 *pos, f32 *rot);
s32 CdArchive_PollSync(void);
s32 CdArchive_UpdateRead(void);
void CdArchive_WaitAll(void);
void McSave_InitWork(s32 port, s32 mode);
s32 McSave_RequestCardInfo(void);
s32 McSave_RequestDir(void);
void McSave_Noop(void);
s32 McSave_OpenWriteFile(char *path);
s32 McSave_OpenReadFile(char *path);
s32 McSave_WriteFile(void *buf, s32 size);
s32 McSave_ReadFile(void *buf, s32 size);
s32 McSave_CloseFile(void);
s32 McSave_FormatCard(void);
void ui_w28_j_draw_pulse_yellow(s32 enabled);
void ui_w28_j_draw_pulse_magenta(s32 enabled);
void ui_w34_j_noop_a(void);
void ui_w34_j_noop_b(void);
void ui_w34_j_noop_c(void);
void ui_w34_j_noop_d(void);
void ui_w34_j_noop_e(void);
void ui_w34_j_noop_f(void);
void ui_w34_j_noop_g(void);
void ui_w34_j_noop_h(void);
void ui_w34_j_noop_i(void);
void ui_w34_j_noop_j(void);
void ui_w34_j_noop_k(void);
void ui_w34_j_noop_l(void);
void ui_w35_e_noop_a(void);
void ui_w35_e_noop_b(void);
void ui_w35_e_noop_c(void);
void ui_w35_e_noop_d(void);
void ui_w35_e_noop_e(void);
void ui_w35_e_noop_f(void);
void ui_w35_e_noop_g(void);
void ui_w35_e_noop_h(void);
void ui_w35_e_noop_i(void);
void ui_w35_e_noop_j(void);
void ui_w35_e_noop_k(void);
void ui_w35_e_noop_l(void);
void ui_w35_e_noop_m(void);
void ui_w35_e_noop_n(void);
u8 *func_001653E0(u8 *data);
void func_001BAE58(void);
void func_00166410(s32 tex_id, s32 vram_addr, s32 clut_addr);
void func_001775B0(s32 tex_id, s32 mode);
void func_00166CD0(void);
void func_00169FC8(s32 x, s32 y);
void func_0016A808(s32 x, s32 y, s32 height, s32 active);
s32 func_0016B6F0(s32 mode, s32 param1);
void func_00177858(s32 pos_x, s32 pos_y, s8 *text);
void func_00167B20(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
s32 func_001B86C0(void);
s32 func_00166A60(s32 ring_id);
void func_00175DD8(s32 x, s32 y, s32 color, s32 width, s32 style, s32 alpha);
s32 ui_w29_g_sync_actor_model_flag(ActorCtrl *slot);
void ui_w29_g_reset_actor_and_update_range(ActorCtrl *slot, ModelInstance *actor);
#endif
