/* Stalker and sentry scout state handlers and helpers. */
#ifndef ER_MAP_MAP_W48_B_H
#define ER_MAP_MAP_W48_B_H

#include "common.h"
#include "actor.h"

void map_w48_b_stalker_spit_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_w48_b_stalker_leap_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_w48_b_sentry_track(ActorCtrl *ctrl, ModelInstance *actor);
void map_w48_b_sentry_on_hit(ActorCtrl *ctrl);
s32 map_w48_b_sentry_fire_shot(
        ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, s32 min_cd, s32 max_cd);

extern f32 D_0035BC18;
extern f32 D_0035BC1C;
extern f32 D_0035BC38;
extern f32 D_0035BC3C;
extern f32 D_0035BC40;
#endif
