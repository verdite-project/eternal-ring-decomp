/* Map object flyer idle animation setup (0x0014E3E8 - 0x0014E450). */
#include "common.h"
#include "map/map_w30_c.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"

void map_w30_c_flyer_idle_setup(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        Actor_PlayAnim(actor, 0, 0, 1);
        Actor_PlayAnim(actor, 1, 0, 1);
        ctrl->step_state++;
    }
}
