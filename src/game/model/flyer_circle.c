#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/model.h"
#include "game/script.h"
#include "sdk/math.h"

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (hi) < (x) ? (hi) : (x))

void Flyer_Circle(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 delta;
    f32 limit;
    f32 rate;
    f32 cur;
    s32 band;
    s32 count;

    if (ctrl->step_state == 0) {
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10 = 0;
        ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = D_0035BA68 * 0.5f;
    }

    Vector_Copy(D_01ADE4C0, ctrl->target_pos);
    D_01ADE4C0[0] -= cosf(PI / 2.0f - ctrl->target_rot[1]) * 500.0f;
    D_01ADE4C0[1] = ctrl->anchor_pos[1];
    D_01ADE4C0[2] -= sinf(PI / 2.0f - ctrl->target_rot[1]) * 500.0f;
    script_behav_set_anchor_range(ctrl, D_01ADE4C0, 100.0f);
    if (collision_w47_g_steer_from_front_peer(ctrl, actor) == 0) {
        if (script_behav_is_within_anchor(ctrl) == 0) {
            delta = entity_calc_xz_yaw(actor->pos, ACTOR_WORK(ctrl, ActorWorkAnchor)->anchor_pos) +
                    TWO_PI;
            delta = delta - (s32)(delta / TWO_PI) * TWO_PI;
            delta = entity_act_h_wrap_angle_diff(delta - PI, actor->rot[1]);
            cur = ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
            ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate = (delta >= 0.0f)
                                                                   ? cur + D_0035BA84 * PI / 180.0f
                                                                   : cur - D_0035BA84 * PI / 180.0f;
            rate = ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
            rate = CLAMP(rate, -(D_0035BA7C * PI / 180.0f), D_0035BA7C * PI / 180.0f);
        } else {
            limit = D_0035BA80 * PI / 180.0f;
            cur = ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate * D_0035BA88;
            ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate = cur;
            rate = (limit <= cur) ? cur : (cur <= -limit) ? cur : (cur < 0.0f) ? -limit : limit;
        }

        ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate = rate;
    }

    if (ctrl->anchor_pos[1] < actor->pos[1]) {
        entity_act_h_ease_angle_toward(&actor->rot[0], -0.69813174f, 50.0f);
    } else {
        entity_act_h_ease_angle_toward(&actor->rot[0], 0.0f, 30.0f);
    }

    actor->rot[1] += ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
    while (actor->rot[1] > PI) {
        actor->rot[1] -= TWO_PI;
    }

    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }

    model_act_a_flyer_move(ctrl);
    band = entity_ctrl_get_target_band(ctrl);
    if (band != 4) {
        count = ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10 + 1;
        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10 = count;
        if (band == 3 && count >= 0x3D && ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase != 0 &&
                entity_ctrl_abs_target_angle(ctrl, actor->pos) <= 0.7853982f) {
            entity_w31_d_queue_step_handler(ctrl, Flyer_Descend);

            return;
        }

        script_behav_init_action_timer(ctrl);

        return;
    } else {
        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10 = 0;
    }
}
