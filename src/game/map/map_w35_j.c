/* Map W35 J guardian leap attack and leap velocity setup. */
#include "common.h"
#include "map/map_w35_j.h"
#include "include_asm.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void map_w35_j_leap_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 step_state;

    step_state = ctrl->step_state;
    ctrl->flags |= 8;
    switch (step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 1.0f);
        map_w35_j_calc_leap_vel(ctrl);
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        break;
    case 1:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 6, 0, 0.3f) != 0) {
            if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
                if (func_0012FC38(ctrl, 0, 1, 0x3E7) != 0) {
                    ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = step_state;
                }
            }
        }

        actor->pos[0] += ctrl->velocity[0];
        actor->pos[2] += ctrl->velocity[2];
        ctrl->velocity[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (entity_motion_op_b890(ctrl, 0xE, ctrl->step_timer, 0x1E, 0, 0.3f) != 0) {
            if (entity_motion_op_ba30(actor, 0xE) != 0) {
                entity_w41_b_set_band_step_handler(ctrl, map_w30_f_attack_step,
                        map_w30_f_attack_step, map_w30_f_patrol_step, map_w30_f_patrol_step,
                        map_w30_f_patrol_step);
            }
        }

        break;
    }
}

void map_w35_j_calc_leap_vel(ActorCtrl *ctrl) {
    f32 init_vel_y;
    f32 flight_frames;
    f32 *target_pos;
    ModelInstance *actor;

    init_vel_y = -D_0035BCF4;
    ctrl->gravity = D_0035BCF0;
    ctrl->velocity[1] = init_vel_y;
    flight_frames =
            (f32)(entity_w48_a_calc_jump_frames(ctrl->actor->pos[1],
                          ACTOR_WORK(ctrl, ActorWorkAim)->max_height, init_vel_y, D_0035BCF0) -
                    4);
    target_pos = ctrl->target_pos;
    actor = ctrl->actor;
    ctrl->velocity[0] = (target_pos[0] - actor->pos[0]) / flight_frames;
    ctrl->velocity[2] = (target_pos[2] - actor->pos[2]) / flight_frames;
}

INCLUDE_ASM(func_001459A8);

void GuardianLeaper_Update(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ACTOR_WORK(ctrl, ActorWorkAim)->active_flag != 0) {
        map_zone_b_aim_head_bones(ctrl, actor);
        actor->bones[11].skip_anim = 1;
    } else {
        actor->bones[11].skip_anim = 0;
    }

    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    if (entity_w31_d_get_step_handler(ctrl) == map_w30_f_attack_step) {
        while (actor->bones[2].rot[0] > PI) {
            actor->bones[2].rot[0] -= TWO_PI;
        }

        while (actor->bones[2].rot[0] < -PI) {
            actor->bones[2].rot[0] += TWO_PI;
        }
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
}

void map_w35_j_check_target_in_sight(ActorCtrl *ctrl, MapW35JHit *hit) {
    f32 local_pos[4];
    f32 aim_angles[4];

    if (hit->owner == ctrl) {
        return;
    }

    func_0012CB70(local_pos, ctrl->actor, hit->hit_pos);
    if (local_pos[2] < 0.0f) {
        return;
    }

    if ((local_pos[1] > 80.0f) || (local_pos[1] < -150.0f)) {
        return;
    }

    entity_w45_e_dir_to_angles(aim_angles, local_pos);
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
}

s32 map_w35_j_can_react_a(ActorCtrl *ctrl) {
    return map_w35_j_is_idle_anim(ctrl);
}

s32 map_w35_j_can_react_b(ActorCtrl *ctrl) {
    return map_w35_j_is_idle_anim(ctrl);
}

s32 map_w35_j_is_idle_anim(ActorCtrl *ctrl) {
    return ACTOR_WORK(ctrl, ActorWorkAim)->phase == 0;
}
