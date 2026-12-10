/* Sentinel beam alpha update helper (0x001387C0). */
#include "common.h"
#include "model/model_w46_i.h"
#include "actor.h"
#include "game/model.h"

s32 model_w46_i_sentinel_set_beam_alpha(ActorCtrl *ctrl, f32 alpha) {
    ModelW46IBeam *beam = ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx;

    if (beam != NULL) {
        beam->yaw = ctrl->actor->rot[1];
        beam->alpha = alpha;
        if (alpha >= 1.0f) {
            ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx = NULL;
        }

        return 1;
    }

    return 0;
}
