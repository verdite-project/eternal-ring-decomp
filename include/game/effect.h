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
void effect_behav_emerge_step(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_raise_head(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_hover_cycle(ActorCtrl *ctrl, ModelInstance *actor);
void func_00152980(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_dive_finish(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_primary_update(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_retract_step(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_init_slot(ActorCtrl *ctrl, ModelInstance *actor, s32 slot_idx);
void effect_behav_copy_spawn_pos(f32 *out_pos, ActorCtrl *ctrl, s32 slot_idx);
void effect_behav_aim_neck_bones(ActorCtrl *ctrl, ModelInstance *actor);
f32 effect_behav_calc_flap_wave(ActorCtrl *ctrl);
void effect_orb_enter(ActorCtrl *ctrl);
void effect_orb_idle_wait(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_update(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_on_hit(ActorCtrl *ctrl);
void effect_orb_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_steer_hover(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_choose_mode(ActorCtrl *ctrl);
void effect_orb_set_linked_param(ActorCtrl *ctrl, f32 value);
void effect_orb_update_child_rings(ActorCtrl *ctrl);
void effect_burst_trigger(ActorCtrl *ctrl, void *target);
s32 effect_burst_run(ActorCtrl *ctrl, void *target);
s32 effect_burst_step(ActorCtrl *ctrl, void *target, s32 anim_id);
s32 effect_push_step_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_sfx_motion_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_motion_mask_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
s32 effect_sfx_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
s32 func_001500C8(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
void effect_free_voice_cb(ActorCtrl *ctrl);
void effect_set_origin(ActorCtrl *ctrl, f32 *vec);
s32 effect_beam_on_trigger_a(ActorCtrl *ctrl);
s32 effect_beam_on_trigger_b(ActorCtrl *ctrl);
void effect_beam_recover(ActorCtrl *ctrl);
void effect_beam_start_attack(ActorCtrl *ctrl);
void effect_beam_set_mode(ActorCtrl *ctrl, s32 mode);
void effect_beam_play_voice(ActorCtrl *ctrl, s32 index, s32 param_a);
void effect_guardian_spawn(ActorCtrl *ctrl);
void effect_w29_b_max_actor_mark(ActorCtrl *actor_slot, s32 value);
void effect_w29_b_max_actor_rank(ActorCtrl *actor_slot, s32 value);
f32 effect_w29_b_get_actor_resist(ActorCtrl *actor_slot, s32 index);
#endif
