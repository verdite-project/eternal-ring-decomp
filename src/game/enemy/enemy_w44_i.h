/* Enemy spawn helpers, hop-step state machine, and noop stub (0x001534D8 - 0x0015369B, 0x0015B178). */
#ifndef ER_ENEMY_ENEMY_W44_I_H
#define ER_ENEMY_ENEMY_W44_I_H

#include "common.h"
#include "actor.h"

extern void entity_act_e_deactivate(ActorCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
extern void entity_free_voice(ActorCtrl *ctrl, s32 stop_flag);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w41_b_has_entity_id(ActorCtrl *ctrl, s32 entity_id);
s32 enemy_w44_i_count_active_spawns(ActorCtrl *ctrl);
void enemy_w44_i_deactivate_spawns(ActorCtrl *ctrl);
void enemy_w44_i_hop_step(ActorCtrl *ctrl);
#endif
