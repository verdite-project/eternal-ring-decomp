/* Winged flyer per-frame banking update (0x0013B170 - 0x0013B214). */
#include "common.h"
#include "collision/collision_w39_h.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_act_c_step_ctrl(ActorCtrl *ctrl, ModelInstance *actor);

void collision_w39_h_flyer_update(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24--;
    }

    entity_act_c_step_ctrl(ctrl, actor);
    entity_act_h_ease_angle_toward(&actor->bones[0].rot[2],
            (-((D_0035BA8C * PI) / 180.0f) * ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2]) /
                    ((D_0035BA7C * PI) / 180.0f),
            2.0f);
}
