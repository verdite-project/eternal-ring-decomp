/* Map object flyer idle animation setup (0x0014E3E8 - 0x0014E450). */
#include "common.h"
#include "map/map_w30_c.h"
#include "actor.h"

extern s32 func_0012B540(ModelInstance *actor, s32 channel, s32 anim_id, s32 loop);

void map_w30_c_flyer_idle_setup(MapW30CCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        func_0012B540(actor, 0, 0, 1);
        func_0012B540(actor, 1, 0, 1);
        ctrl->step_state++;
    }
}
