/* Map zone C guardian aiming, initialization, attack A, and splash FX helpers. */
#ifndef ER_MAP_MAP_W47_A_H
#define ER_MAP_MAP_W47_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min; /* 0x08 */
    f32 yaw_max; /* 0x0C */
} MapW47AAimLimits;

void map_w47_a_guardian_aim_update(ActorCtrl *ctrl, ModelInstance *actor);
void map_w47_a_guardian_init(ActorCtrl *ctrl);
void map_w47_a_guardian_attack_a(ActorCtrl *ctrl, ModelInstance *actor);
s32 map_w47_a_is_target_in_aim_cone(ActorCtrl *ctrl);
void map_w47_a_spawn_splash_fx(ActorCtrl *ctrl, ModelInstance *actor);

extern MapW47AAimLimits D_00330190[];
extern f32 D_003301F0[];
extern f32 D_0035BF28;
extern f32 D_0035BF34;
extern f32 D_0035BF68;
extern f32 D_0035BF6C;
extern f32 D_0035BF70;
#endif
