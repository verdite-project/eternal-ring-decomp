#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

void Orb_FireVolley(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 pos[4];
    f32 rot[4];
    f32 offset[4];
    f32 mat[4][4];
    f32 yaw;
    f32 dist;

    effect_orb_steer_hover(ctrl, actor);
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkOrb)->shots_left =
                entity_rand_range(orb_volley_shots_min, orb_volley_shots_max);
        ACTOR_WORK(ctrl, ActorWorkOrb)->aim_yaw = 0.0f;
        ctrl->step_state++;
    case 1:
        ctrl->wait_timer = entity_rand_range(orb_volley_delay_min, orb_volley_delay_max);
        ctrl->step_timer = 0;
        ctrl->step_state++;
    case 2:
        if (ctrl->step_timer > ctrl->wait_timer) {
            yaw = entity_act_d_wrap_angle_add(ACTOR_WORK(ctrl, ActorWorkOrb)->aim_yaw,
                    entity_act_h_rand_signed_range_f32(0.017453292f, 0.34906587f));
            dist = entity_act_h_rand_signed_range_f32(orb_volley_dist_min, orb_volley_dist_max);
            sceVu0RotMatrixY(mat, actor->bones, yaw);
            offset[0] = 0.0f;
            offset[1] = 0.0f;
            offset[2] = -dist;
            offset[3] = 0.0f;
            Vector_ApplyMatrix(pos, mat, offset);
            Vector_Add(pos, actor->pos, pos);
            rot[0] = 0.0f;
            rot[1] = yaw;
            rot[2] = 0.0f;
            rot[3] = 0.0f;
            Actor_SpawnSpell(ctrl, 0xAA, 1, pos, rot);
            ACTOR_WORK(ctrl, ActorWorkOrb)->aim_yaw =
                    yaw + entity_act_h_rand_signed_range_f32(0.5235988f, PI);
            if (--ACTOR_WORK(ctrl, ActorWorkOrb)->shots_left > 0) {
                ctrl->step_state = 1;
            } else {
                effect_orb_choose_mode(ctrl);
            }
        }

        break;
    }
}

void Orb_ChargeTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 local[4];
    f32 dir[4];
    f32 vel_x;
    f32 vel_z;
    f32 speed;
    s32 i;

    switch (ctrl->step_state) {
    case 0:
        entity_alloc_voice(ctrl, 2, 0x7F, actor->pos, 2500.0f);
        ctrl->step_state++;
    case 1:
        ctrl->wait_timer = entity_rand_range(orb_charge_delay_min, orb_charge_delay_max);
        ctrl->step_timer = 0;
        ctrl->step_state++;
    case 2:
        effect_orb_steer_hover(ctrl, actor);
        if (ctrl->step_timer > ctrl->wait_timer) {
            entity_set_velocity_toward(ctrl, ctrl->target_pos, orb_charge_speed);
            ACTOR_WORK(ctrl, ActorWorkOrb)->hit_flag = 0;
            ctrl->step_state++;
        }

        break;
    case 3:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        Actor_WorldToLocalPos(local, actor, ctrl->target_pos);
        local[1] += 50.0f;
        for (i = 0; i < 3; i++) {
            dir[i] = (local[i] >= 0.0f) ? orb_charge_steer : -orb_charge_steer;
        }

        entity_w31_d_move_local_velocity(ctrl, dir, orb_charge_max_speed);
        entity_act_h_ease_f32_clamped(
                &actor->pos[1], ctrl->target_pos[1] + 50.0f, orb_height_ease, orb_height_step);
        vel_x = ctrl->velocity[0];
        vel_z = ctrl->velocity[2];
        if (vel_x * actor->world_mat[2][0] + vel_z * actor->world_mat[2][2] >= 0.0f) {
            ctrl->step_state = 1;
        } else {
            speed = sqrtf(vel_x * vel_x + vel_z * vel_z);
            if (speed >= orb_charge_hit_speed && ACTOR_WORK(ctrl, ActorWorkOrb)->hit_flag == 0 &&
                    entity_try_apply(ctrl, 2) != 0) {
                ACTOR_WORK(ctrl, ActorWorkOrb)->hit_flag = 1;
            }
        }

        break;
    }
}
