/* Aerial flyer AI states, projectile spawn, and goal steering (0x0014E740 - 0x0014EC58). */
#include "common.h"
#include "map_object/mapobj_behav.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

extern f32 entity_ctrl_add_local_velocity(ActorCtrl *ctrl, f32 *local_delta, f32 max_speed);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern ActorCtrl *entity_w31_a_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 param1, s32 param2, void *cfg);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void entity_actor_world_to_local_delta(f32 *out_vec, ModelInstance *actor, f32 *origin);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern f32 entity_w31_d_move_strafe_xz_velocity(ActorCtrl *ctrl, f32 dir_x, f32 dir_z, f32 speed);
extern f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 dist);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_w41_h_flyer_hover(void *ctrl);

void mapobj_flyer_land_or_recover(ActorCtrl *ctrl) {
    mapobj_flyer_play_anim_a(ctrl, 0xB, 0xF, 0, 0.1f);
    mapobj_flyer_steer_to_goal(ctrl, 1);
    if (ctrl->step_timer >= 0x3D) {
        entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
    }
}

void mapobj_flyer_swoop_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 steer_result;

    mapobj_flyer_set_orbit_goal(ctrl, 0.0f, 0.0f, 50.0f);
    steer_result = mapobj_flyer_steer_to_goal(ctrl, 0);
    switch (ctrl->step_state) {
    case 0:
        if (steer_result == 0) {
            ctrl->step_state += 1;
        } else if (steer_result >= 2) {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
        }

        break;
    case 1:
        if (mapobj_flyer_play_anim_a(ctrl, 0xA, 0xF, 0, 0.2f) != 0) {
            if (steer_result != 0) {
                entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
            } else {
                ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
                ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag_b = 0;
                ctrl->step_state += 1;
            }
        }

        break;
    case 2: {
        u16 state_id = actor->bones[9].frame_timer;
        s8 flag_b;

        if ((state_id == 4) || (state_id == 0x11)) {
            func_0012F9C0(ctrl, 4);
        }

        flag_b = ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag_b;
        if (flag_b == 0) {
            if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
                if (func_0012FC38(ctrl, 0, 5, 0xE) != 0) {
                    ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
                }
            }

            if (func_0012FC38(ctrl, 0, 0x12, 0x1C) != 0) {
                ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag_b = 1;
            }
        }

        if (entity_act_c_is_anim_finished(actor, 0, 0xA) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
        }

        break;
    }
    }

    mapobj_flyer_steer_to_goal(ctrl, 1);
}

void mapobj_flyer_roost_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    mapobj_flyer_steer_to_goal(ctrl, 1);
    switch (ctrl->step_state) {
    case 0:
        if (mapobj_flyer_get_variant_idx(ctrl) == 6) {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);

            return;
        }

        if (mapobj_flyer_play_anim_a(ctrl, 0xC, 0x23, 0, 0.2f) != 0) {
            if (actor->bones[9].frame_timer == 0xE) {
                mapobj_flyer_spawn_proj(ctrl);
            }

            if (entity_act_c_is_anim_finished(actor, 0, 0xC) != 0) {
                ctrl->step_timer = 0;
                ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = entity_rand_range(0x1E, 0xB4);
                ctrl->step_state += 1;
            }
        }

        break;
    case 1:
        if (ctrl->step_timer >= 0x15) {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
        }

        break;
    }
}

void mapobj_flyer_spawn_proj(ActorCtrl *ctrl) {
    s32 variant = mapobj_flyer_get_variant_idx(ctrl);

    if (variant != 6) {
        ActorCtrl *proj = entity_w31_a_spawn_aimed_bone_spell(
                ctrl, (u16)(variant + 0x9B), 1, 0x14, D_0032FFF0);

        if (proj != NULL) {
            ACTOR_WORK(proj, ActorWorkAim)->action_timer_24 = variant;
        }
    }
}

s32 mapobj_flyer_steer_to_goal(ActorCtrl *ctrl, s32 check_anim) {
    ModelInstance *actor = ctrl->actor;
    f32 delta[4];
    f32 local_vel[4];
    f32 dir[4];
    s32 status;

    entity_w31_d_turn_toward_target(ctrl, 40.0f);
    ACTOR_WORK(ctrl, ActorWorkAim)->attack_active = 0;
    status = mapobj_flyer_play_anim_b(ctrl, 1, 0xF, 1, 0.2f);
    if (status != 0) {
        f32 progress = func_0014F550(ctrl, check_anim);

        delta[0] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] - actor->pos[0];
        delta[1] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] - actor->pos[1];
        delta[2] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] - actor->pos[2];
        delta[3] = 0.0f;
        entity_actor_world_to_local_delta(delta, actor, delta);
        if (progress < 0.0f) {
            Vector_Normalize(dir, delta);
            dir[1] = 0.0f;
            Vector_Scale(dir, dir, -progress * D_0035BEDC);
            entity_w31_d_move_strafe_xz_velocity(ctrl, dir[0], dir[2], D_0035BEE4);
        } else {
            entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035BEE0);
        }

        local_vel[0] = 0.0f;
        local_vel[1] = 0.0f;
        local_vel[2] = 0.0f;
        local_vel[3] = 0.0f;
        if ((delta[1] < 0.0f) && (progress < 0.0f)) {
            ACTOR_WORK(ctrl, ActorWorkAim)->attack_active = 1;
            local_vel[1] = -D_0035BED4;
        }

        entity_ctrl_add_local_velocity(ctrl, local_vel, D_0035BED8);
        status = entity_ctrl_get_target_band(ctrl);
    }

    return status;
}
