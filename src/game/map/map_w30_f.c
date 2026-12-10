/* Map W30 F guardian patrol, turn-direction, alert dispatch, and attack handlers (0x00145258 - 0x0014575F). */
#include "common.h"
#include "map/map_w30_f.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"

extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern void guardian_entity_step(ActorCtrl *ctrl);
extern s32 map_zone_b_dispatch_enter_a(ActorCtrl *ctrl);
// match: map_zone_b.h omits unused 2nd actor parameter
extern s32 map_zone_b_play_idle_motion(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_zone_b_set_jump_params(ActorCtrl *ctrl, f32 speed, f32 min_dist, s32 use_alt);
extern f32 entity_w31_a_calc_target_yaw_diff(ActorCtrl *ctrl, f32 *pos);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, ActorCtrl *ctrl, f32 *pos);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 dist);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_w35_j_leap_attack(void *ctrl, void *actor);

void map_w30_f_idle_nop(void) {}

void map_w30_f_patrol_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 turn_dir;
    s32 use_alt;
    s32 next_timer;

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = entity_rand_range(0xA, 0x3C);
        ctrl->step_state = 1;
    /* fallthrough */
    case 1:
        turn_dir = map_w30_f_choose_turn_dir(ctrl, actor);
        use_alt = (u32)ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer >> 31;
        if (use_alt != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = entity_rand_range(0x78, 0x12C);
        }

        map_zone_b_set_jump_params(ctrl, turn_dir, ctrl->target_range.thresholds[3], use_alt);
        ctrl->step_state = 2;
    /* fallthrough */
    case 2:
        if (func_00145FE8(ctrl, actor) != 0) {
            ctrl->step_timer = 0;
            ctrl->wait_timer = entity_rand_range(2, 0x1E);
            ctrl->step_state = 3;
        }

        break;
    case 3:
        map_zone_b_play_idle_motion(ctrl, actor);
        if (map_zone_b_dispatch_enter_a(ctrl) != 0) {
            return;
        }

        if (entity_ctrl_get_target_band(ctrl) == 4) {
            next_timer = ACTOR_WORK(ctrl, ActorWorkAim)->action_timer + 1;
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = next_timer;
            if (next_timer >= 0x3D) {
                entity_w31_d_queue_step_handler(ctrl, guardian_entity_step);

                return;
            }

            break;
        }

        if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w30_f_attack_step);

            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        if (ctrl->step_timer > ctrl->wait_timer) {
            ctrl->step_state = 1;
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer -= 1;
}

f32 map_w30_f_choose_turn_dir(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 delta[4];
    f32 base_dir;

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        Vector_Subtract(delta, ctrl->anchor_pos, actor->pos);

        return (((delta[0] * actor->world_mat[0][0]) + (delta[2] * actor->world_mat[0][2])) >= 0.0f)
                       ? -1.0f
                       : 1.0f;
    }

    base_dir = -1.0f;
    if (entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos) < 0.0) {
        base_dir = 1.0f;
    }

    return (entity_act_d_rand_percent() < 0x1F) ? base_dir : -base_dir;
}

void map_w30_f_alert_dispatch(ActorCtrl *ctrl) {
    if (entity_ctrl_get_target_band(ctrl) == 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w35_j_leap_attack);

        return;
    }

    entity_w31_d_queue_step_handler(ctrl, map_w35_j_leap_attack);
}

void map_w30_f_attack_step(ActorCtrl *ctrl, ModelInstance *actor) {
    u16 bone_state;

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(2, 4);
        ctrl->step_state = 1;
    /* fallthrough */
    case 1:
        func_0012F9C0(ctrl, 3);
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BCE0;
        ctrl->step_state = 2;
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = 1;
        map_zone_b_play_idle_motion(ctrl, actor);
    /* fallthrough */
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 0xF, ctrl->step_timer, 4, 0, 0.3f) != 0) {
            bone_state = actor->bones[0].frame_timer;
            if (bone_state == 0) {
                entity_w44_e_set_forward_velocity(ctrl, -D_0035BCDC);
            }

            if (bone_state == 0x19) {
                func_0012F9C0(ctrl, 4);
                entity_w44_e_set_forward_velocity(ctrl, -D_0035BCE4);
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BCE8;
            }

            if (entity_motion_op_ba30(actor, 0xF) != 0) {
                func_0012F9C0(ctrl, 4);
                ACTOR_WORK(ctrl, ActorWorkAim)->action_timer -= 1;
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BCEC;
                ctrl->wait_timer = 0xA;
                ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 1;
                ctrl->step_state = 3;
                ctrl->step_timer = 0;
                ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
            }
        }

        break;
    case 3:
        if ((ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) &&
                (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer != 0)) {
            ctrl->step_state = 1;
            ctrl->step_timer = 0;
        } else if (ctrl->step_timer > ctrl->wait_timer) {
            map_zone_b_play_idle_motion(ctrl, actor);
            entity_w31_d_queue_step_handler(ctrl, map_w30_f_patrol_step);
        }

        break;
    }

    entity_w31_d_scale_xz_velocity_and_move(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
}
