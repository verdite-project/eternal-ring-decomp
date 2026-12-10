/* Colossus slam/bone FX, hover knockback/pitch, and sentry attack step handlers. */
#ifndef ER_MAP_MAP_W47_J_H
#define ER_MAP_MAP_W47_J_H

#include "common.h"
#include "particle.h"
#include "actor.h"

void map_w47_j_colossus_update_bone_fx(
        ModelInstance *actor, Spell **fx_slot, s32 bone_index, f32 *offset);

extern f32 D_0035BC54;
extern f32 D_0035BC58;
extern f32 D_0035BDC4;
extern f32 D_0035BDC8;
extern f32 D_0035BDCC;
#endif
