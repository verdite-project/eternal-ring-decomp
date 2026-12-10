/* Effect burst, motion, and controller helper operations. */
#ifndef ER_EFFECT_EFFECT_OPS_H
#define ER_EFFECT_EFFECT_OPS_H

#include "common.h"
#include "actor.h"

void effect_burst_trigger(ActorCtrl *ctrl, void *target);
s32 effect_burst_run(ActorCtrl *ctrl, void *target);
s32 effect_burst_step(ActorCtrl *ctrl, void *target, s32 anim_id);
s32 effect_push_step_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_sfx_motion_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_motion_mask_primary(ActorCtrl *ctrl, s32 anim_base);
s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
s32 effect_sfx_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
void effect_free_voice_cb(ActorCtrl *ctrl);
void effect_set_origin(ActorCtrl *ctrl, f32 *vec);
s32 effect_beam_on_trigger_a(ActorCtrl *ctrl);
s32 effect_beam_on_trigger_b(ActorCtrl *ctrl);
void effect_beam_recover(ActorCtrl *ctrl);
void effect_beam_start_attack(ActorCtrl *ctrl);
void effect_beam_set_mode(ActorCtrl *ctrl, s32 mode);
void effect_beam_play_voice(ActorCtrl *ctrl, s32 index, s32 param_a);
void effect_guardian_spawn(ActorCtrl *ctrl);

extern f32 arena_center_pos[];
extern f32 D_0035BF20;

s32 func_001500C8(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
#endif
