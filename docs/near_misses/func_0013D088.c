/* Comparison only. See func_0013D088.md for the two differing words. */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

void func_0013D088(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorWorkPatrolBoss *work = ACTOR_WORK(ctrl, ActorWorkPatrolBoss);
    s8 requested_mode;
    s32 band;
    s32 restart;
    s32 next_phase;
    f32 angle;
    f32 delta;
    f32 limit;
    f32 abs_delta;

    switch (work->move_phase) {
    case 0:
        requested_mode = work->requested_mode;
        if (requested_mode != PATROL_BOSS_CHARGE) {
            PatrolBoss_SetMode(ctrl, requested_mode);

            return;
        }

        band = entity_ctrl_get_target_band(ctrl);
        if (band == 0) {
            restart = 0;
            break;
        }

        if (band == 4 && entity_w31_d_get_step_handler(ctrl) != PatrolBoss_Patrol) {
            return;
        }

        angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        angle = angle - (s32)(angle / TWO_PI) * TWO_PI;
        delta = entity_act_h_wrap_angle_diff(angle - PI, actor->rot[1]);
        abs_delta = (f32)fabs(delta);
        next_phase = 3;
        if (!(abs_delta <= DEG_TO_RAD(30.0f))) {
            limit = patrol_boss_max_turn_deg * PI / 180.0f;
            if (limit <= abs_delta) {
                if (!(delta > 0.0f)) {
                    limit = -limit;
                }

                delta = limit;
            }

            work->turn_frames = 46;
            work->start_yaw = actor->rot[1];
            work->turn_delta = delta;
            PatrolBoss_PlayChargeAnimation(ctrl);
            entity_w44_e_set_forward_velocity(ctrl, patrol_boss_charge_start_speed);
            next_phase = work->move_phase + 1;
        }

        work->move_phase = next_phase;
        work->move_timer = 0;

        return;
    case 1:
        actor->rot[1] = work->start_yaw;
        actor->rot[1] += work->turn_delta *
                         entity_act_d_sin_quarter_turn(work->move_timer, work->turn_frames);
        entity_w31_d_move_forward_xz_velocity(
                ctrl, patrol_boss_charge_accel, patrol_boss_charge_max_speed);
        if (work->move_timer >= work->turn_frames) {
            actor->rot[1] = work->start_yaw + work->turn_delta;
            work->move_phase = 5;
        }

        return;
    case 3:
        entity_w44_e_set_forward_velocity(ctrl, patrol_boss_charge_start_speed);
        PatrolBoss_PlayChargeAnimation(ctrl);
        work->move_timer = 0;
        work->move_phase++;

        return;
    case 4:
        entity_w31_d_turn_toward_target(ctrl, patrol_boss_tracking_rate);
        entity_w31_d_move_forward_xz_velocity(
                ctrl, patrol_boss_charge_accel, patrol_boss_charge_max_speed);
        if (work->move_timer >= 46) {
            work->move_phase++;
        }

        return;
    case 5:
        Actor_PlaySfx(ctrl, 2);
        work->move_phase++;
    /* fall through */
    case 6:
        restart = PatrolBoss_IsMovementAnimationFinished(ctrl);
        break;
    default:
        return;
    }

    if (restart) {
        work->move_phase = 0;
    }
}
