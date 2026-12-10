/* Model creature turning, head/jaw bone aiming, and sub-handler helpers. */
#ifndef ER_MODEL_MODEL_W32_A_H
#define ER_MODEL_MODEL_W32_A_H

#include "common.h"
#include "actor.h"

void model_w32_a_reset_turn(ActorCtrl *ctrl);
s32 model_w32_a_step_turn_cycle(ActorCtrl *ctrl, ModelInstance *target);
f32 model_w32_a_calc_clamped_turn_yaw(ActorCtrl *ctrl, ModelInstance *target, f32 step_rad);
void model_w32_a_aim_head(ActorCtrl *ctrl, ModelInstance *target);
void model_w32_a_aim_jaw(ActorCtrl *ctrl, ModelInstance *target);
s32 model_w32_a_get_target_band_and_aim(ActorCtrl *ctrl);
void model_w32_a_play_step_sfx_on_frames(ActorCtrl *ctrl, s32 frame_a, s32 frame_b);
void model_w32_a_set_sub_handler(ActorCtrl *ctrl, void *sub_handler);

extern f32 D_0032FE68[];
extern f32 D_0032FE78[];
extern f32 D_0035BA08;
extern f32 D_0035BA0C;
extern f32 D_0035BA14;
extern f32 D_0035BA38;
extern f32 D_0035BA3C;
extern f32 D_0035BA40;
extern f32 D_0035BA44;
extern f32 D_0035BA48;
#endif
