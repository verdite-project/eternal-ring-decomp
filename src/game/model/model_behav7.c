/* Model sentinel wing flap animation step helper. */
#include "common.h"
#include "model/model_behav.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

s32 model_behav_step_wing_flap(ActorCtrl *ctrl) {
    s32 done =
            entity_motion_op_b890(ctrl, (ACTOR_WORK(ctrl, ActorWorkBeam)->turn_side != 0) ? 8 : 9,
                    ctrl->step_timer, 0x3C, 0, 0.05f);

    if (done != 0) {
        ctrl->actor->anim_flags &= ~1;
    }

    return done;
}
