#include "common.h"
#include "actor.h"
#include "entity/entity_act_c.h"
#include "entity/entity_w31_d.h"
#include "game/entity.h"
#include "game/map_object.h"

void func_0014C110(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x28, 0.2f, 0) != 0) {
            if (actor->bones[17].frame_timer == 1) {
                func_0012F9C0(ctrl, 3);
                mapobj_spawn_bone17_fx(ctrl);
            } else if (entity_act_c_is_anim_finished(actor, 0, 0xA) != 0) {
                ctrl->step_timer = 0;
                ctrl->wait_timer = entity_rand_range(0x3C, 0xB4);
                ctrl->step_state += 1;
            }
        }

        break;
    case 1:
        mapobj_blend_idle_anim(ctrl, ctrl->step_timer);
        if (mapobj_register_callbacks(ctrl) != 0) {
            return;
        }

        if (ctrl->wait_timer < ctrl->step_timer) {
            entity_w31_d_queue_step_handler(ctrl, func_0014C110);
        }

        break;
    }
}
