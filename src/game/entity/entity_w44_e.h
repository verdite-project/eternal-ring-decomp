/* Entity aimed bone effect, local velocity transforms, and fall death. */
#ifndef ER_ENTITY_ENTITY_W44_E_H
#define ER_ENTITY_ENTITY_W44_E_H

#include "common.h"
#include "actor.h"

extern void entity_ctrl_calc_aim_angles(ActorCtrl *ctrl, f32 *out_angles, f32 *from_pos);
extern void entity_free_voice(ActorCtrl *ctrl, s32 stop_flag);
extern s32 entity_play_sfx_1c6(ActorCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
extern void entity_act_e_deactivate(ActorCtrl *ctrl);
extern void func_00113C30(ModelInstance *actor, s32 bone_idx, f32 *out_pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
void entity_w44_e_set_local_velocity(ActorCtrl *ctrl, f32 *local_vel);
void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
void entity_w44_e_set_strafe_velocity(ActorCtrl *ctrl, f32 vel_x, f32 vel_z);
void entity_w44_e_death_fall(ActorCtrl *ctrl, ModelInstance *actor);
#endif
