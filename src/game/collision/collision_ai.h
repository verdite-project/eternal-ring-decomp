/* Bone FX release, hover entity callbacks, sentinel beacon, and guardian steps. */
#ifndef ER_COLLISION_COLLISION_AI_H
#define ER_COLLISION_COLLISION_AI_H

#include "common.h"
#include "actor.h"

typedef struct {
    ModelInstance *actor;
    u8 pad04[0x20];
    BoneFxHandle *primary_fx[3];
    u8 pad30[0x18];
    BoneFxHandle *aux_fx[2];
} BoneFxSetCtrl;

typedef void (*HoverEntityActionFn)(ActorCtrl *ctrl, ModelInstance *actor);

typedef struct {
    ModelInstance *actor;
    u8 pad04[0x09];
    u8 mode_flag;
} GuardianEntityCtrl;

void bone_fx_release_all(BoneFxSetCtrl *ctrl);
void hover_entity_update(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_free_voice(ActorCtrl *ctrl);
void hover_entity_on_hit(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_on_alert_rise(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_on_death(ActorCtrl *ctrl, ModelInstance *actor);
s32 hover_entity_beacon_alerted(ActorCtrl *ctrl);
f32 hover_entity_apply_velocity(ActorCtrl *ctrl, ModelInstance *actor);
void hover_entity_release_trail_fx(ActorCtrl *ctrl);
void sentinel_beacon_update(ActorCtrl *ctrl, ModelInstance *actor);
s32 sentinel_beacon_linked_active(ActorCtrl *ctrl);
void guardian_entity_step(GuardianEntityCtrl *ctrl);

extern f32 D_0035BC50;

void func_00144DE0(ActorCtrl *ctrl, ModelInstance *actor);
#endif
