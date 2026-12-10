/* Colossus slam/bone FX, hover knockback/pitch, and sentry attack step handlers. */
#ifndef ER_MAP_MAP_W47_J_H
#define ER_MAP_MAP_W47_J_H

#include "common.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4]; /* 0x10 */
} MapW47JFxPos;

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    MapW47JFxPos *pos_ref; /* 0x18 */
} MapW47JFxHandle;

void map_w47_j_colossus_slam_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_w47_j_colossus_update_bone_fx(
        ModelInstance *actor, MapW47JFxHandle **fx_slot, s32 bone_index, f32 *offset);
f32 map_w47_j_hover_knockback_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w47_j_hover_ease_pitch(ActorCtrl *ctrl, f32 target_y, f32 rate);
void map_w47_j_sentry_action_attack(ActorCtrl *ctrl, ModelInstance *actor);

extern ParticleParams effect_particle_params;
extern f32 D_0035BC54;
extern f32 D_0035BC58;
extern f32 D_0035BDC4;
extern f32 D_0035BDC8;
extern f32 D_0035BDCC;
#endif
