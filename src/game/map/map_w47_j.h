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

typedef struct {
    ModelInstance *actor; /* 0x000 */
    u8 pad_04[0x3C]; /* 0x004 */
    f32 pitch; /* 0x040 */
    u8 pad_44[0x08]; /* 0x044 */
    f32 move_speed; /* 0x04C */
    u8 pad_50[0x1C]; /* 0x050 */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad_70[0x04]; /* 0x070 */
    u16 wait_timer; /* 0x074 */
} MapW47JCtrl;

void map_w47_j_colossus_slam_attack(MapW47JCtrl *ctrl, ModelInstance *actor);
void map_w47_j_colossus_update_bone_fx(
        ModelInstance *actor, MapW47JFxHandle **fx_slot, s32 bone_index, f32 *offset);
f32 map_w47_j_hover_knockback_step(MapW47JCtrl *ctrl, ModelInstance *actor);
void map_w47_j_hover_ease_pitch(MapW47JCtrl *ctrl, f32 target_y, f32 rate);
void map_w47_j_sentry_action_attack(MapW47JCtrl *ctrl, ModelInstance *actor);

extern ParticleParams effect_particle_params;
extern f32 D_0035BC54;
extern f32 D_0035BC58;
extern f32 D_0035BDC4;
extern f32 D_0035BDC8;
extern f32 D_0035BDCC;
#endif
