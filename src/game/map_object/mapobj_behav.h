/* Aerial flyer and drake map object AI behaviors, aiming, and movement helpers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_BEHAV_H
#define ER_MAP_OBJECT_MAPOBJ_BEHAV_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*MapObjBehavUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);

typedef struct {
    f32 vel[4]; /* 0x00 */
    f32 rise_accel; /* 0x10 */
    u8 rise_anim; /* 0x14 */
    u8 fall_anim; /* 0x15 */
    u8 pad_16[2]; /* 0x16 */
    f32 dist_xz; /* 0x18 */
} MapObjBehavMoveCfg;

s32 mapobj_flyer_play_anim_b(ActorCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
s32 mapobj_leap_move_step(ActorCtrl *ctrl, ModelInstance *actor, MapObjBehavMoveCfg *move_cfg);

extern u8 D_0032FFF0[];
extern f32 D_0035BED4;
extern f32 D_0035BED8;
extern f32 D_0035BEDC;
extern f32 D_0035BEE0;
extern f32 D_0035BEE4;
extern sceVu0FMATRIX identity_matrix;
extern f32 D_0035BECC;
extern f32 D_0035BF0C;
extern f32 D_0035BF14;
extern f32 D_0035BF18;
#endif
