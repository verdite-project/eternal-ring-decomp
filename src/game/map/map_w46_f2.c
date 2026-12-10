/* Map W46 F flyer swoop arc velocity calculation (0x00146DF8 - 0x00146EEB). */
#include "common.h"
#include "map/map_w46_f.h"
#include "actor.h"
#include "game/entity.h"
#include "sdk/math.h"
#include "game/map.h"

void map_w46_f_calc_swoop_arc(ActorCtrl *ctrl) {
    f32 goal[4];
    f32 init_vel_y;
    f32 flight_frames;
    ModelInstance *actor;

    goal[0] = ctrl->target_pos[0] + (D_0035BD18 * cosf(HALF_PI - ctrl->target_rot[1]));
    goal[1] = ctrl->target_pos[1];
    goal[2] = ctrl->target_pos[2] + (D_0035BD18 * sinf(HALF_PI - ctrl->target_rot[1]));
    init_vel_y = -D_0035BD14;
    ctrl->gravity = D_0035BD1C;
    ctrl->velocity[1] = init_vel_y;
    flight_frames = (f32)entity_w48_a_calc_jump_frames(ctrl->actor->pos[1],
            ACTOR_WORK(ctrl, ActorWorkAim)->max_height, init_vel_y, D_0035BD1C);
    actor = ctrl->actor;
    ctrl->velocity[0] = (goal[0] - actor->pos[0]) / flight_frames;
    ctrl->velocity[2] = (goal[2] - actor->pos[2]) / flight_frames;
}
