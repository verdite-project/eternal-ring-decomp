/* Entity wing-boss action states, movement, jump attacks, and callbacks. */
#ifndef ER_ENTITY_ENTITY_ACT_F_H
#define ER_ENTITY_ENTITY_ACT_F_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 offset[4]; /* 0x00 */
    f32 vel_y; /* 0x10 */
    u8 anim_rise; /* 0x14 */
    u8 anim_end; /* 0x15 */
    u16 pad_16; /* 0x16 */
    f32 dist; /* 0x18 */
} EntityActFAttackParam;

extern f32 D_0035B9DC;
extern f32 D_0035B9E0;
extern f32 D_0035B9E4;
extern f32 D_0035B9E8;
extern f32 D_0035B9EC;
extern EntityActFAttackParam D_0032FCF0;
extern f32 D_0032FD08[];
extern u8 player_combat_flag[];

extern void effect_free_voice_cb(void *ctrl);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern f32 entity_ctrl_dist_xz_to_target(ActorCtrl *ctrl);
extern s32 entity_motion_op_b540(ModelInstance *actor, s32 anim_id, s32 flags);
extern s32 entity_motion_op_b6b0(ActorCtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_b930(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
// match: caller passes target pos and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_try_apply(ActorCtrl *ctrl, s32 mode);
extern s32 effect_push_step_primary(ActorCtrl *ctrl, s32 anim_base);
extern void entity_act_c_step_ctrl(ActorCtrl *ctrl, ModelInstance *actor);
extern f32 entity_w36_h_clamp_y(ActorCtrl *ctrl, f32 target_y);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern f32 entity_w31_a_calc_target_yaw_diff(ActorCtrl *ctrl, f32 *pos);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_abs_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w31_d_pick_step_handler(
        ActorCtrl *ctrl, s32 weight, void *handler_a, void *handler_b);
extern void *entity_w31_d_get_step_handler(ActorCtrl *ctrl);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w42_h_select_band_action(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_00133458(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_00133A60(ActorCtrl *ctrl, ModelInstance *actor);
extern void entity_w44_e_death_fall(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_setup_callbacks(ActorCtrl *ctrl);
void entity_act_f_idle_turn(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_select_next(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_strafe_circle(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_dash_attack(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_launch_jump(ActorCtrl *ctrl);
void entity_act_f_on_hit_a(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_f_on_hit_bc(ActorCtrl *ctrl);
void entity_act_f_retreat(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_act_f_jump_arc(ActorCtrl *ctrl, ModelInstance *actor, EntityActFAttackParam *param);
void entity_act_f_init_wings(ActorCtrl *ctrl);
#endif
