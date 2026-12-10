#include "common.h"
#include "actor.h"
#include "entity/entity_act_c.h"
#include "game/effect.h"
#include "game/map.h"
#include "game/entity.h"

void func_00150350(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0 && ctrl->step_timer >= 0x79) {
        effect_beam_play_voice(ctrl, 0, 0x7F);
        ctrl->step_state++;
    }

    entity_act_c_blend_channels(ctrl, 7, 0, ctrl->step_timer, 10, 1, 0.3f);
}
