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
void guardian_entity_step(GuardianEntityCtrl *ctrl);

extern f32 D_0035BC50;
#endif
