/* Collision entity behavior callbacks and animation state helpers. */
#ifndef ER_COLLISION_COLLISION_W31_F_H
#define ER_COLLISION_COLLISION_W31_F_H

#include "common.h"
#include "actor.h"

void collision_w31_f_init_parts(ActorCtrl *ctrl);
void collision_w31_f_set_track_flag(ActorCtrl *ctrl, s32 track_flag);
void collision_w31_f_set_sub_mode(ActorCtrl *ctrl, s32 sub_mode);
u8 collision_w31_f_get_anim_channel(ActorCtrl *ctrl);
s32 collision_w31_f_is_channel_anim_finished(ActorCtrl *ctrl);
void collision_w31_f_init_ctrl(ActorCtrl *ctrl);
void collision_w31_f_step_update(ActorCtrl *ctrl);
void collision_w31_f_on_hit(ActorCtrl *ctrl);
void collision_w31_f_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w31_f_reset_motion_timers(ActorCtrl *ctrl);
#endif
