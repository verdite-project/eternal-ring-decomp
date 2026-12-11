/*
 * func_0013D088 (0x13D088): exact, blocked by rule.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"

/* Returns s32 but no value: retail keeps the return value live on every exit (a void
   function lets a branch delay slot clobber it). */
s32 PatrolBoss_TurnAndCharge(ActorCtrl *ctrl, ModelInstance *actor) {
    s8 mode;
    s32 band;
    s32 next;
    f32 angle;
    f32 delta;
    f32 limit;
    f32 abs_delta;
    f64 abs_wide;

    switch (ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer) {
    case 0:
        mode = ACTOR_WORK(ctrl, ActorWorkAim)->track_target;
        if (mode != 2) {
            collision_w31_f_set_sub_mode(ctrl, mode);
            break;
        }

        band = entity_ctrl_get_target_band(ctrl);
        if (band != 0 &&
                (band != 4 || entity_w31_d_get_step_handler(ctrl) == collision_w29_d_boss_patrol)) {
            angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
            angle = angle - (s32)(angle / TWO_PI) * TWO_PI;
            delta = entity_act_h_wrap_angle_diff(angle - PI, actor->rot[1]);
            abs_wide = (f64)delta;
            if (abs_wide < 0.0) {
                abs_wide = -abs_wide;
            }

            abs_delta = (f32)abs_wide;
            next = 3;
            if (!(abs_delta <= DEG_TO_RAD(30.0f))) {
                limit = D_0035BAE0 * PI / 180.0f;
                if (limit <= abs_delta) {
                    if (!(delta > 0.0f)) {
                        limit = -limit;
                    }

                    delta = limit;
                }

                ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = 0x2E;
                ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = actor->rot[1];
                ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = delta;
                collision_w42_d_play_channel_anim_a(ctrl);
                entity_w44_e_set_forward_velocity(ctrl, D_0035BAC8);
                next = ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer + 1;
            }

            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = next;
            ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
        }

        break;
    case 1:
        actor->rot[1] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2];
        actor->rot[1] += ACTOR_WORK(ctrl, ActorWorkAim)->move_speed *
                         entity_act_d_sin_quarter_turn(ACTOR_WORK(ctrl, ActorWorkAim)->move_timer,
                                 ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a);
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BACC, D_0035BAD0);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->move_timer >=
                ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a) {
            actor->rot[1] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] +
                            ACTOR_WORK(ctrl, ActorWorkAim)->move_speed;
            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 5;
        }

        break;
    case 3:
        entity_w44_e_set_forward_velocity(ctrl, D_0035BAC8);
        collision_w42_d_play_channel_anim_a(ctrl);
        ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
        break;
    case 4:
        entity_w31_d_turn_toward_target(ctrl, D_0035BAE4);
        entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BACC, D_0035BAD0);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->move_timer >= 0x2E) {
            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
        }

        break;
    case 5:
        Actor_PlaySfx(ctrl, 2);
        ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
    /* fall through */
    case 6:
        if (collision_w31_f_is_channel_anim_finished(ctrl) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
        }

        break;
    }
}
