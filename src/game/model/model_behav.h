/* Model stalker and sentinel behavior states, dodge checks, and beam helpers. */
#ifndef ER_MODEL_MODEL_BEHAV_H
#define ER_MODEL_MODEL_BEHAV_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad00[0x10]; /* 0x00 */
    f32 step_height; /* 0x10 */
    u8 anim_a; /* 0x14 */
    u8 anim_b; /* 0x15 */
} ModelBehavDodgeCfg;

typedef struct ModelBehavBeam {
    u8 pad00[0x4C]; /* 0x00 */
    f32 alpha; /* 0x4C */
    f32 pos[4]; /* 0x50 */
    f32 pad60; /* 0x60 */
    f32 yaw; /* 0x64 */
} ModelBehavBeam;

void model_behav_arena_effect(ActorCtrl *ctrl, f32 *pos);
s32 model_behav_try_dodge(ActorCtrl *ctrl);
s32 model_behav_can_dodge_dir(ActorCtrl *ctrl, f32 dir_x, f32 dir_z);
void model_behav_stalk_approach(ActorCtrl *ctrl);
void model_behav_stalk_wait(ActorCtrl *ctrl);
void model_behav_stalk_retreat(ActorCtrl *ctrl);
void model_behav_stalk_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_stalk_on_damage(ActorCtrl *ctrl);
void model_behav_stalk_update(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_sentinel_idle(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_sentinel_update(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_sentinel_clear_beam(ActorCtrl *ctrl);
void model_behav_sentinel_on_damage(ActorCtrl *ctrl);
void model_behav_sentinel_on_death(ActorCtrl *ctrl, ModelInstance *target);
void model_behav_update_beam_pos(ActorCtrl *ctrl);
f32 model_behav_get_beam_alpha(ActorCtrl *ctrl);
s32 model_behav_step_wing_flap(ActorCtrl *ctrl);

extern f32 arena_center_pos[];
extern f32 D_0032FE30[];
extern f32 D_0032FE58[];

void func_00137428(ActorCtrl *ctrl);
void func_001374C8(ActorCtrl *ctrl, ModelInstance *target);
void func_001378D8(ActorCtrl *ctrl, f32 target_dist);
void func_001381D0(ActorCtrl *ctrl, ModelInstance *target);
#endif
