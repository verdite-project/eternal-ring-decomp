/* Script-driven guard and boss entity behavior state machines. */
#ifndef ER_SCRIPT_SCRIPT_BEHAV_H
#define ER_SCRIPT_SCRIPT_BEHAV_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x30];
    f32 param_30;
} ScriptBehavEffect;

typedef void (*ScriptBehavUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*ScriptBehavHitFn)(ActorCtrl *ctrl);
typedef void (*ScriptBehavDamageFn)(ActorCtrl *ctrl, ModelInstance *actor);

ScriptBehavEffect *script_behav_drop_shield(ActorCtrl *ctrl, f32 y_offset);

extern f32 D_0035BABC;
extern f32 D_0035BAB0;
extern f32 D_0035BAB4;
extern f32 D_0035BAB8;
#endif
