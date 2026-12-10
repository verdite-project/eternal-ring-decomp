#include "common.h"
#include "actor.h"
#include "entity/entity_ctrl.h"
#include "entity/entity_w31_d.h"
#include "entity/entity_w41_b.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/input.h"
#include "game/map.h"

void Ambusher_OrbitTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 screen[4];
    f32 dir;

    ACTOR_WORK(ctrl, ActorWorkAim)->orbit_frames++;
    ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a--;
    switch (ctrl->step_state) {
    case 0:
        if (ctrl->entity_id != 0x1F) {
            entity_w31_d_call_step_handler(ctrl, map_w31_c_state_ambush);

            return;
        }

        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->strafe_count = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->orbit_frames = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = entity_rand_range(0xF0, 0x168);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BD38;
        if (entity_act_d_rand_percent() >= 0x33) {
            enemy_set_orbit_dir(ctrl, 1.0f);
        } else {
            enemy_set_orbit_dir(ctrl, -1.0f);
        }

        ctrl->step_state = 1;
    /* fallthrough */
    case 1:
        ctrl->step_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(0x1E, 0x78);
        ctrl->step_state = 2;
    /* fallthrough */
    case 2:
        map_w46_a_strafe_orbit_step(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->orbit_frames > 0x78 &&
                (entity_ctrl_get_target_band(ctrl) == 0 ||
                        entity_ctrl_get_target_band(ctrl) == 2)) {
            ctrl->step_state = 3;
            break;
        }

        if ((ctrl->unk_78 & 1) && ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer > 0x3C) {
            if (++ACTOR_WORK(ctrl, ActorWorkAim)->strafe_count >= 0x1E) {
                ctrl->step_state = 3;
                break;
            }
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer++;
        ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a--;
        if (entity_w47_d_project_check_bounds(actor->pos, 0x12C, 0x64) != 0) {
            if (enemy_check_strafe_input(ctrl) != 0) {
                if ((s32)D_0035BD44 == ctrl->step_timer || (s32)D_0035BD48 == ctrl->step_timer) {
                    if (!(pad_buttons_held & 0x20)) {
                        dir = (pad_buttons_held & 0x80) ? -1.0f : 0.0f;
                    } else {
                        dir = 1.0f;
                    }

                    if (ACTOR_WORK(ctrl, ActorWorkAim)->move_speed * dir > 0.0f &&
                            entity_act_d_rand_percent() <= (s32)D_0035BD4C) {
                        ctrl->step_state = 3;
                        break;
                    }
                }
            }

            if (--ACTOR_WORK(ctrl, ActorWorkAim)->action_timer < 0) {
                ctrl->step_state = 3;
            }
        } else if (ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer > 0x1E) {
            ctrl->step_state = 3;
        }

        break;
    case 3:
        if (ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a < 0) {
            if (ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] == 0.0f) {
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = D_0035BD38;
            } else {
                ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 0.0f;
            }

            ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = entity_rand_range(0x12C, 0x1A4);
        }

        if (enemy_update_strafe_approach(ctrl) != 0) {
            if (entity_w41_b_set_band_step_handler(
                        ctrl, enemy_leap_pursue, NULL, map_w46_f_leap_approach, NULL, NULL) != 0) {
                return;
            }

            entity_act_h_project_fixed4_check_z(screen, actor->pos);
            if (screen[2] > 0 && ACTOR_WORK(ctrl, ActorWorkAim)->strafe_count < 0x1E &&
                    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed * (f32)screen[0] > 0.0f &&
                    entity_act_d_rand_percent() < 0x14) {
                enemy_set_orbit_dir(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
                ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
            } else {
                enemy_flip_orbit_dir(ctrl);
                ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
            }

            ctrl->step_state = 1;
        }

        break;
    }
}
