#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/input.h"
#include "game/math.h"

void WindZone_PushCamera(ActorCtrl *wind) {
    f32 push[4];

    if (wind->step_state == 0) {
        ACTOR_WORK(wind, ActorWorkWind)->unk_2C = D_0035C14C;
        ACTOR_WORK(wind, ActorWorkWind)->strength = wind_zone_strength;
        ACTOR_WORK(wind, ActorWorkWind)->half_width = wind_zone_half_width;
        ACTOR_WORK(wind, ActorWorkWind)->unk_40 = D_0035C144;
        ACTOR_WORK(wind, ActorWorkWind)->depth = wind_zone_depth;
        wind->step_state++;
        ACTOR_WORK(wind, ActorWorkWind)->drift_x = 0.0f;
        ACTOR_WORK(wind, ActorWorkWind)->drift_z = 0.0f;
    }

    if (wind->step_timer < ACTOR_WORK(wind, ActorWorkWind)->drift_z) {
        WindZone_CalcPush(push, wind);
        ACTOR_WORK(wind, ActorWorkWind)->drift_x += push[0];
        ACTOR_WORK(wind, ActorWorkWind)->drift_z += push[2];
    }

    game_camera.pos[0] += push[0];
    game_camera.pos[2] += push[2];
    ACTOR_WORK(wind, ActorWorkWind)->drift_x *= wind_zone_drift_damping;
    ACTOR_WORK(wind, ActorWorkWind)->drift_z *= wind_zone_drift_damping;
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x4000) {
        entity_w31_d_queue_step_handler(wind, wind_zone_setup);
    }
}

s32 WindZone_CalcPush(f32 *push, ActorCtrl *wind) {
    f32 local[4];
    f32 half_width;
    f32 depth_t;
    f32 side_t;

    push[0] = 0.0f;
    push[1] = 0.0f;
    push[2] = 0.0f;
    push[3] = 0.0f;
    entity_actor_world_to_local_delta(local, wind->actor, game_camera.pos);
    half_width = ACTOR_WORK(wind, ActorWorkWind)->half_width;
    if (local[2] < -half_width) {
        return 0;
    }

    if (ACTOR_WORK(wind, ActorWorkWind)->depth + ACTOR_WORK(wind, ActorWorkWind)->unk_40 <
            local[2]) {
        return 0;
    }

    depth_t = local[2] / ACTOR_WORK(wind, ActorWorkWind)->depth;
    if (fabs(local[0]) >= half_width) {
        return 0;
    }

    side_t = fabs(local[0]) / half_width;
    Vector_Scale(push, wind->actor->world_mat[2],
            ACTOR_WORK(wind, ActorWorkWind)->strength * (1.0f - depth_t) * (1.0f - side_t));

    return 1;
}
