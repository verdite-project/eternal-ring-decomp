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

void effect_behav_emerge_step(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_raise_head(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_hover_cycle(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_dive_finish(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_primary_update(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_retract_step(ActorCtrl *ctrl, ModelInstance *actor);
void effect_behav_init_slot(ActorCtrl *ctrl, ModelInstance *actor, s32 slot_idx);
void effect_behav_copy_spawn_pos(f32 *out_pos, ActorCtrl *ctrl, s32 slot_idx);
void effect_behav_aim_neck_bones(ActorCtrl *ctrl, ModelInstance *actor);
f32 effect_behav_calc_flap_wave(ActorCtrl *ctrl);
void effect_orb_enter(ActorCtrl *ctrl);
void effect_orb_idle_wait(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_update(ActorCtrl *ctrl, ModelInstance *actor);
s32 effect_orb_check_child_hit(ActorCtrl *ctrl, EffectBehavHitInfo *hit);
void effect_orb_on_hit(ActorCtrl *ctrl);
void effect_orb_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_steer_hover(ActorCtrl *ctrl, ModelInstance *actor);
void effect_orb_choose_mode(ActorCtrl *ctrl);
void effect_orb_set_linked_param(ActorCtrl *ctrl, f32 value);
void effect_orb_update_child_rings(ActorCtrl *ctrl);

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

void func_001527B0(ActorCtrl *ctrl, ModelInstance *actor);
void func_00152980(ActorCtrl *ctrl, ModelInstance *actor);
void func_00152B88(ActorCtrl *ctrl, ModelInstance *actor);
void func_00152D58(ActorCtrl *ctrl, ModelInstance *actor);
#endif
