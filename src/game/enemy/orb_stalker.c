#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/player.h"

void OrbStalker_Alert(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state++;
    }

    entity_motion_op_b890(ctrl, 0xF, ctrl->step_timer, 0xA, 1, 0.2f);
    if (entity_w41_b_set_band_step_handler(
                ctrl, func_001418B8, func_001418B8, NULL, NULL, player_stalker_idle) != NULL) {
        return;
    }

    if (ctrl->step_timer >= 31) {
        entity_w41_b_set_band_step_handler(ctrl, func_001418B8, func_001418B8, func_001418B8,
                player_stalker_idle, player_stalker_idle);
    }
}

INCLUDE_ASM(func_001418B8);
