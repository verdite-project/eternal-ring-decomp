/* Serpent tail pitch easing, bone aim clamping, and boss part callbacks (0x0013FF70 - 0x00140A1F). */
#ifndef ER_COLLISION_COLLISION_ACT_C_H
#define ER_COLLISION_COLLISION_ACT_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

s32 collision_act_c_ease_tail_pitch_zero(ActorCtrl *ctrl, ModelInstance *actor, f32 rate);
void collision_act_c_calc_head_target(f32 *out_pos, ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_c_debug_move_head(f32 *out_pos, ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_c_part_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_c_part_on_hit(ActorCtrl *ctrl);

extern sceVu0FMATRIX identity_matrix;
extern s32 pad_debug_buttons_held;
extern f32 D_0035BB38;
extern f32 D_0035BB40;
extern f32 D_0035BB44;
extern f32 D_0035BB50;
extern const f32 D_0035BB84[];
extern const f32 D_0035BB88[];
#endif
