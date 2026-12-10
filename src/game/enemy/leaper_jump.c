#include "common.h"
#include "actor.h"
#include "entity/entity_act_c.h"
#include "entity/entity_w31_d.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

s32 Leaper_HopAside(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 landed = 0;
    s32 timer = ACTOR_WORK(ctrl, ActorWorkAim)->move_timer + 1;
    u16 frame;
    s32 phase;
    f32 yaw;
    f32 angle;
    f32 dist;
    f32 side_speed;
    f32 forward_speed;

    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = timer;
    frame = actor->bones[0].frame_timer;
    phase = ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer;
    angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
    yaw = angle - (f32)(s32)(angle / TWO_PI) * TWO_PI - PI;
    dist = entity_ctrl_dist_xz_to_target(ctrl);
    switch (phase) {
    case 0:
        ctrl->velocity[0] = 0.0f;
        phase = 1;
        ctrl->velocity[1] = 0.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
    /* fallthrough */
    case 1:
        entity_act_h_ease_angle_toward(&actor->rot[1], yaw, 10.0f);
        entity_w31_d_move_strafe_xz_velocity(
                ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->move_speed * D_0035BC98, 0.0f, D_0035BC9C);
        entity_act_c_blend_or_play(
                ctrl, 0, (u8)ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a, timer, 6, 0.3f, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, (u8)ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24,
                    timer, 6, 0.3f, 0) != 0) {
            side_speed = D_0035BCA0;
            forward_speed = ACTOR_WORK(ctrl, ActorWorkAim)->move_speed * D_0035BC9C;
            if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
                if (dist < ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2]) {
                    side_speed = -side_speed;
                }
            } else if (entity_w30_e_is_point_in_front(actor, ctrl->anchor_pos) == 0) {
                side_speed = -side_speed;
            }

            phase = 2;
            entity_w44_e_set_strafe_velocity(ctrl, forward_speed, side_speed);
            ctrl->gravity = D_0035BCF0;
            ctrl->velocity[1] = -D_0035BCA4;
        }

        break;
    case 2:
        switch (ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a) {
        case 10:
            map_zone_b_spawn_jump_fx_a(ctrl, actor, frame);
            break;
        case 11:
            func_00146350(ctrl, actor, frame);
            break;
        }

        entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BCA8);
        ctrl->velocity[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            Actor_PlaySfx(ctrl, 4);
            phase = 3;
        }

        break;
    case 3:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BCAC);
        if (entity_act_c_is_anim_finished(
                    actor, 1, ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24) != 0) {
            Actor_PlaySfx(ctrl, 4);
            landed = 1;
        }

        break;
    }

    if (phase != 2) {
        entity_w31_d_turn_toward_target(ctrl, 25.0f);
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = phase;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = timer;

    return landed;
}
