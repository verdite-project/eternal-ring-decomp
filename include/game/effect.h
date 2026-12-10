#ifndef ER_GAME_EFFECT_H
#define ER_GAME_EFFECT_H

#include "common.h"
#include "actor.h"

s32 effect_behav_rand_slot(void);
void effect_behav_set_neck_visible(ModelInstance *actor, s32 visible);
void effect_behav_aim_wing_bones(ModelInstance *actor, f32 tilt);
void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha);
void effect_emit_a_noop(void);
void effect_emit_a_close_menu(s32 menu_id);
void effect_emit_e_orb_noop_a(void);
void effect_emit_e_orb_noop_b(void);
void effect_fx_noop_a(void);
void effect_fx_noop_b(void);
void effect_fx_noop_c(void);
void effect_fx_noop_d(void);
s32 effect_get_burst_count(void);
s32 effect_is_within_arena(f32 *pos);
void effect_w28_e_draw_item_icon(s32 icon_id, s32 pos_x, s32 pos_y, s32 shade, s32 alpha, s32 mode);
void effect_w29_b_set_active_actor_marks(s32 value);
void effect_w33_c_copy_camera_ground_pos(void);
void effect_w35_c_beam_noop_a(void);
void effect_w35_c_beam_noop_b(void);
s32 effect_w45_a_is_special_spell(s32 spell_id);
void func_00162A40(f32 *pos, f32 *rot, f32 *vel, f32 max_angle);
void func_00162BF8(f32 *target_pos, f32 *src_pos, f32 *out_yaw, f32 *out_pitch);
void func_0017BC40(void);
void effect_w33_c_spawn_camera_flash(f32 *color, f32 alpha);
#endif
