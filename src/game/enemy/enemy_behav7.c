/* Enemy hover boss orbit state (0x00148FF8 - 0x001490AF). */
#include "common.h"
#include "enemy/enemy_behav.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void enemy_hover_orbit(ActorCtrl *ctrl, ModelInstance *target) {
    if (entity_w41_b_set_band_step_handler(ctrl, map_w46_a_beholder_beam_step,
                map_w46_a_beholder_hover_step, map_w46_a_beholder_hover_step,
                map_w46_a_beholder_hover_step, NULL) != 0) {
        return;
    }

    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x78, 1, 0.05f);
    entity_w31_d_scale_velocity_and_move(ctrl, 0.98f);
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] *= 0.995f;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed *= 0.995f;
    if ((ctrl->step_timer & 0x7F) == 0) {
        map_beholder_spawn_beam(ctrl, target, 1);
    }
}
