#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/entity.h"

INCLUDE_ASM(func_00132A08);

ActorStepFn DebugMode_Update(ActorCtrl *ctrl) {
    ctrl->health = 30000;

    return entity_w31_d_get_step_handler(ctrl);
}
