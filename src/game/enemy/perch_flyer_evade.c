#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/player.h"

void PerchFlyer_EvadeSpell(ActorCtrl *ctrl, Spell *collider, SpellHitInfo *hit_info) {
    f32 local_pos[4];
    f32 delta[4];
    ActorStepFn handler;
    f64 abs_x;
    f32 roll_angle;

    handler = entity_w31_d_get_step_handler(ctrl);
    if (handler != player_flyer_perch_wait && handler != collision_w46_c_flyer_chase) {
        return;
    }

    Actor_WorldToLocalPos(local_pos, ctrl->actor, collider->pos);
    abs_x = (f64)local_pos[0];
    if (abs_x < 0.0) {
        abs_x = -abs_x;
    }

    if (abs_x > 200.0) {
        return;
    }

    if ((local_pos[1] > 100.0f) || (local_pos[1] < -100.0f)) {
        return;
    }

    if ((local_pos[2] > 800.0f) || (local_pos[2] <= 0.0f)) {
        return;
    }

    if (entity_ctrl_dist_xz_to_target(ctrl) <= 400.0f) {
        return;
    }

    ctrl->velocity[1] -= 4.0f;
    Vector_Subtract(delta, hit_info, hit_info->pos);
    entity_actor_world_to_local_delta(delta, ctrl->actor, delta);
    if (local_pos[0] >= 0.0f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = -10.0f;
        roll_angle = 0.69813174f;
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = 10.0f;
        roll_angle = -0.69813174f;
    }

    entity_act_h_ease_angle_toward(&ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0], roll_angle, 15.0f);
}
