/* Enemy flyer idle state (0x001483E8 - 0x0014846F). */
#include "common.h"
#include "enemy/enemy_behav.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void enemy_flyer_idle(ActorCtrl *ctrl) {
    f32 speed = 0.15f;

    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_w41_b_set_band_step_handler(ctrl, map_w38_h_flyer_takeoff, map_w38_h_flyer_takeoff,
            map_w38_h_flyer_takeoff, map_w38_h_flyer_takeoff, NULL);
}
