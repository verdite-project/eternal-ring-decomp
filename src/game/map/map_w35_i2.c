/* Map zone C guardian eye visibility helpers (0x00151640 - 0x0015166C). */
#include "common.h"
#include "map/map_w35_i.h"
#include "actor.h"
#include "game/map.h"

void map_w35_i_set_eye_visible(ActorCtrl *ctrl, s32 visible) {
    ctrl->actor->bones[19].hidden = (visible == 0);
}

s32 map_w35_i_is_eye_visible(ActorCtrl *ctrl) {
    return ctrl->actor->bones[19].hidden == 0;
}
