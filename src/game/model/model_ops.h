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
void model_combat_evade_check(ActorCtrl *ctrl, ModelHitPayload *hit);

extern u8 player_combat_flag[];
extern f32 D_0032FD20[];
extern f32 D_0032FD40[];
extern f32 D_0032FD60[];
extern ModelHitEffectEntry D_0032FD90[];
extern f32 D_0035B9F0;
extern f32 arena_center_pos[];
#endif
