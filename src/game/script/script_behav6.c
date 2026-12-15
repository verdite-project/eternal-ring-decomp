/* Script-driven boss entity idle and alert states (part 6: 0x0013C658 - 0x0013C6D8). */
#include "common.h"
#include "script/script_behav.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/script.h"

void script_behav_boss_idle(ActorCtrl *ctrl) {
    if (entity_w41_b_set_band_step_handler(ctrl, collision_w42_i_boss_strike,
                collision_w42_i_boss_strike, script_behav_boss_alert, script_behav_boss_alert,
                NULL) == 0) {
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_ADVANCE);
        entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x14, 0.1f, 0);
    }
}

void script_behav_boss_alert(ActorCtrl *ctrl) {
    PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
    if (entity_w41_b_set_band_step_handler(ctrl, collision_w42_i_boss_strike,
                collision_w42_i_boss_strike, NULL, NULL, PatrolBoss_Patrol) == 0) {
        entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0x5A, 0.1f, 1);
    }
}
