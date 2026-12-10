/* Model combat AI states, attack chaining, evasion, and arena boundary helpers. */
#ifndef ER_MODEL_MODEL_OPS_H
#define ER_MODEL_MODEL_OPS_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 hit_pos[4]; /* 0x00 */
    f32 attacker_pos[4]; /* 0x10 */
} ModelDamageInfo;

typedef struct {
    u8 pad00[0x50]; /* 0x00 */
    f32 hit_pos[4]; /* 0x50 */
} ModelHitPayload;

typedef struct {
    s32 part_id; /* 0x00 */
    f32 offset_x; /* 0x04 */
    f32 offset_z; /* 0x08 */
} ModelHitEffectEntry;

s32 model_combat_on_damage(ActorCtrl *ctrl, ModelDamageInfo *damage);
s32 model_combat_can_attack(ActorCtrl *ctrl, ModelInstance *target);
f32 model_combat_apply_push(ActorCtrl *ctrl, ModelInstance *target, f32 scale);
f32 model_combat_step_push(ActorCtrl *ctrl, f32 scale);
void model_combat_idle(ActorCtrl *ctrl);
void model_combat_turn_to_attack(ActorCtrl *ctrl);
void model_combat_wait_attack(ActorCtrl *ctrl);
void model_combat_decide_near(ActorCtrl *ctrl);
void model_combat_decide_mid(ActorCtrl *ctrl);
void model_combat_decide_far(ActorCtrl *ctrl);
void model_combat_approach(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_dodge_back(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_dodge_right(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_dodge_left(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_lunge(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_slash(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_combo_slash(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_pause(ActorCtrl *ctrl);
void model_combat_update_a(ActorCtrl *ctrl);
void model_combat_update_b(ActorCtrl *ctrl);
void model_combat_on_hit(ActorCtrl *ctrl, ModelInstance *target);
void model_combat_evade_check(ActorCtrl *ctrl, ModelHitPayload *hit);
void model_combat_play_idle(ActorCtrl *ctrl, s16 blend);
void model_combat_arena_push(ActorCtrl *ctrl, s32 bone_idx, f32 *offset);

extern u8 player_combat_flag[];
extern f32 D_0032FD20[];
extern f32 D_0032FD40[];
extern f32 D_0032FD60[];
extern ModelHitEffectEntry D_0032FD90[];
extern f32 D_0035B9F0;
extern f32 arena_center_pos[];

void func_00136760(ActorCtrl *ctrl, ModelInstance *target);
s32 func_00137028(ActorCtrl *ctrl, ModelInstance *target, f32 *params);
void func_00136D88(ActorCtrl *ctrl);
#endif
