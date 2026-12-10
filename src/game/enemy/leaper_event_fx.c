#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void func_00146350(ActorCtrl *ctrl, ModelInstance *actor, s32 event) {
    u32 i;

    if (event == 1) {
        func_0012F9C0(ctrl, 5);
    }

    for (i = 0; i < 3; i++) {
        if (event == D_0032FF40[i]) {
            entity_ctrl_spawn_local_effect(ctrl, 0x90, 3, 0x17, actor->rot);
        }
    }
}
