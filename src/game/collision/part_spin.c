#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/enemy.h"
#include "game/ring.h"
#include "sdk/math.h"

s32 PartSpin_Step(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 done;
    s32 state;
    s32 count;

    done = 0;
    state = ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer;
    count = ACTOR_WORK(ctrl, ActorWorkAim)->move_timer + 1;
    switch (state) {
    case 0:
        ctrl->velocity[2] = D_0035BAF0;
        PatrolBoss_PlayChargeAnimation(ctrl);
        state = 1;
    /* fallthrough */
    case 1:
        ctrl->velocity[2] = MAX(ctrl->velocity[2] + D_0035BAF4, D_0035BAF8);
        if (count >= (s32)D_0035BB00) {
            state++;
        }

        break;
    case 2:
        if (PatrolBoss_IsMovementAnimationFinished(ctrl) != 0) {
            state = 0;
            count = 0;
            done = 1;
        } else {
            if (actor->bones[2].frame_timer == 0x2E) {
                Actor_PlaySfx(ctrl, 2);
            }

            ctrl->velocity[2] *= D_0035BAFC;
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] += ctrl->velocity[2];
    PartSpin_PlaceOnCircle(ctrl, actor);
    if (ctrl->voice_id[0] != 0x50) {
        ring_update_prompt_param(
                ctrl->voice_id[0], (s32)(ctrl->velocity[2] * 127.0f / D_0035BAF8), -1.0f);
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = state;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = count;

    return done;
}

void PartSpin_PlaceOnCircle(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 angle;
    f32 arc;

    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] -=
            (f32)(s32)(ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] /
                       ACTOR_WORK(ctrl, ActorWorkAim)->move_speed) *
            ACTOR_WORK(ctrl, ActorWorkAim)->move_speed;
    angle = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] /
                    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed * TWO_PI +
            -PI;
    arc = PI / 2.0f - angle;
    actor->pos[0] = ctrl->anchor_pos[0] - ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] * cosf(arc);
    actor->pos[2] = ctrl->anchor_pos[2] - ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] * sinf(arc);
    actor->rot[1] = angle + DEG_TO_RAD(100.0f);
    while (actor->rot[1] > PI) {
        actor->rot[1] -= TWO_PI;
    }

    while (actor->rot[1] < -PI) {
        actor->rot[1] += TWO_PI;
    }

    stage_prop_model_slots[46].rot[1] = angle + D_0035BB04 * PI / 180.0f;
    while (stage_prop_model_slots[46].rot[1] > PI) {
        stage_prop_model_slots[46].rot[1] -= TWO_PI;
    }

    while (stage_prop_model_slots[46].rot[1] < -PI) {
        stage_prop_model_slots[46].rot[1] += TWO_PI;
    }
}
