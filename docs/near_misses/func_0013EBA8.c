/*
 * func_0013EBA8 (0x13EBA8): near (one constant).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/player.h"
#include "game/enemy.h"
#include "sdk/stdlib.h"

void func_0013EB28(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 1;
    ctrl->flags = (ctrl->flags & 0xFC) | 0xC;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ctrl->velocity[0] = 0.0f;
    ctrl->velocity[1] = 0.0f;
    ctrl->velocity[2] = 0.0f;
    ctrl->velocity[3] = 0.0f;
    ctrl->active = 0;
    ctrl->on_hit_a = collision_act_a_push_recover;
    ctrl->on_hit_b = collision_act_a_push_recover;
    ctrl->on_update = collision_w37_a_wing_flap_update;
    ctrl->unk_E0 = collision_w37_a_free_voice;
    ctrl->on_damage = collision_w37_a_fall_step;
    entity_w31_d_queue_step_handler(ctrl, func_0013EBA8);
}

void func_0013EBA8(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 unused[4];
    f32 local_vel[4];
    f32 target_y;
    f32 rise;
    f32 vel_y;
    f32 next_y;
    f32 yaw_diff;
    f32 step;
    f64 height_diff;
    s32 band;
    s32 anim;

    if (ctrl->step_state == 0) {
        collision_w37_a_set_wings_active(ctrl, 1);
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = -1;
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state++;
    }

    band = entity_ctrl_get_target_band(ctrl);
    switch (band) {
    case 0:
        height_diff = (f64)(ctrl->target_pos[1] - actor->pos[1]);
        if (height_diff < 0.0) {
            height_diff = -height_diff;
        }

        if (height_diff <= 100.0) {
            entity_w31_d_queue_step_handler(ctrl, collision_act_a_attack);
        }

    /* fallthrough */
    case 1:
        anim = 9;
        break;
    case 2:
    case 3:
    case 4:
        anim = 1;
        break;
    }

    if (anim != ACTOR_WORK(ctrl, ActorWorkAim)->action_timer) {
        ctrl->step_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = anim;
    }

    if (anim == 1) {
        entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x14, 1, 0.1f);
    } else if (entity_motion_op_b890(ctrl, anim, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
        actor->anim_flags &= 0xFE;
    }

    entity_w31_d_turn_toward_target(ctrl, 4.0f);
    local_vel[0] = 0.0f;
    local_vel[1] = 0.0f;
    local_vel[2] = 0.0f;
    local_vel[3] = 0.0f;
    if (band == 0 && player_combat_flag[0] != 0 && rand() % 100 < 71) {
        yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
        step = 7.0f;
        if (yaw_diff <= 0.17453294f) {
            local_vel[0] -= step;
        } else if (0.17453294f <= yaw_diff) {
            local_vel[0] += step;
        } else {
            ctrl->velocity[1] -= step;
        }
    }

    local_vel[2] = 0.2f;
    target_y = ctrl->target_pos[1];
    rise = entity_rand_range_f32(D_0035BB14, D_0035BB18);
    vel_y = ctrl->velocity[1];
    if (target_y <= actor->pos[1] + vel_y + D_0035BB1C) {
        next_y = vel_y - rise;
    } else {
        next_y = vel_y + rise * 0.2f;
    }

    ctrl->velocity[1] = next_y + D_0035BB1C;

    entity_w31_d_move_local_velocity(ctrl, local_vel, 8.0f);
}
