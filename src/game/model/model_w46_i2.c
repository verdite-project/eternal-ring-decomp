/* Sentinel alert callback (0x00138690). */
#include "common.h"
#include "model/model_w46_i.h"
#include "actor.h"
#include "game/model.h"

void model_w46_i_sentinel_on_alert(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkOrb)->sub_phase = 1;
}
