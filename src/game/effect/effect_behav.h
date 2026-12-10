/* Effect-driven creature behavior state machines, kinematics, and orb helpers. */
#ifndef ER_EFFECT_EFFECT_BEHAV_H
#define ER_EFFECT_EFFECT_BEHAV_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x1A4];
    s16 sfx_ids[32];
} EffectBehavActorData;

typedef struct {
    u8 pad_00[8];
    ActorCtrl *owner;
} EffectBehavHitInfo;

typedef void (*EffectBehavUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*EffectBehavHitFn)(ActorCtrl *ctrl);
typedef void (*EffectBehavDamageFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef s32 (*EffectBehavHitCheckFn)(ActorCtrl *ctrl, EffectBehavHitInfo *hit);

s32 effect_orb_check_child_hit(ActorCtrl *ctrl, EffectBehavHitInfo *hit);

extern f32 D_0035BF64;
extern f32 D_0035BF88;
extern f32 D_0035BF98;
extern f32 D_0035BF9C;
extern f32 D_0035BFA0;
extern f32 D_0035BFA4;
extern f32 D_0035BFA8;
extern f32 D_0035BFAC;
extern f32 D_0035BFB0;
extern f32 D_0035BFB4;
extern f32 D_0035BFD4;
extern f32 player_tilt_angle[];
extern f32 D_0035BF74;
extern f32 D_0035BF78;
extern f32 D_0035BF7C;
extern f32 D_0035BF80;
extern f32 D_0035BF84;
extern f32 D_0035BFBC;
extern f32 D_0035BFCC;
extern f32 D_0035BFD0;
extern sceVu0FMATRIX identity_matrix;
extern u8 D_00330208[];
extern u8 D_00330218[];
extern u8 D_00330228[];
extern f32 D_00330240[][4];
extern f32 D_0035BFC0;
extern f32 D_0035BFC4;
extern f32 D_0035BFC8;
extern u8 D_003302B0[];
extern f32 D_0035BFDC;
extern f32 D_0035C014;
extern f32 D_0035C018;
extern f32 D_0035C01C;
extern f32 D_0035C020;
extern f32 D_0035C024;
extern f32 D_0035C028;
extern f32 D_0035C02C;
extern f32 D_0035C030;
extern f32 D_0035C034;
extern f32 D_0035C038;
extern f32 D_003302C0[];
extern f32 D_0035BFE0;
#endif
