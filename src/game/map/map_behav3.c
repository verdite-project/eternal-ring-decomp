/* Map beholder hover parameter setter. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/map.h"

void map_beholder_set_hover_params(
        ActorCtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit) {
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = accel_x;
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = lift;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = accel_y;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = turn_limit;
}
