/* Model sentinel dash launch and bipedal creature initialization and patrol states (0x00138860 - 0x00138BE0). */
#include "common.h"
#include "model/model_w41_d.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void func_00137CE0(ActorCtrl *ctrl, ModelInstance *target);
extern void *model_w43_h_queue_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void model_w28_f_walk_approach(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w28_f_turn_to_target(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w28_f_melee_attack(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w28_f_on_damage(ActorCtrl *ctrl);
extern void model_w28_f_on_alert(ActorCtrl *ctrl);
extern void model_w28_f_on_death(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w28_f_sub_watch_target(ActorCtrl *ctrl, ModelInstance *target);
extern void model_w28_f_on_update(ActorCtrl *ctrl, ModelInstance *target);
extern s32 model_w28_f_step_idle_anim(ActorCtrl *ctrl, s32 timer);
extern void model_w28_f_reset_walk(ActorCtrl *ctrl);
extern s32 model_w28_f_step_walk_cycle(ActorCtrl *ctrl, ModelInstance *target);
extern s32 model_w32_a_get_target_band_and_aim(ActorCtrl *ctrl);
extern void model_w32_a_set_sub_handler(ActorCtrl *ctrl, void *sub_handler);

void model_w41_d_sentinel_start_dash(ActorCtrl *ctrl, s32 band) {
    f32 raw_angle = entity_calc_xz_yaw(ctrl->actor->pos, ctrl->target_pos) + TWO_PI;

    ACTOR_WORK(ctrl, ActorWorkSpawn)->dash_count = band;
    raw_angle -= (f32)(s32)(raw_angle / TWO_PI) * TWO_PI;
    ACTOR_WORK(ctrl, ActorWorkSpawn)->offset_y = raw_angle - PI;
    entity_w31_d_queue_step_handler(ctrl, func_00137CE0);
}

void model_w41_d_init_biped(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkSpawn)->stance_flag = 1;
    ACTOR_WORK(ctrl, ActorWorkSpawn)->active_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkSpawn)->aim_head_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkSpawn)->phase = 0;
    ACTOR_WORK(ctrl, ActorWorkSpawn)->aggro_flag = 0;
    ctrl->on_hit_a = model_w28_f_on_damage;
    ctrl->on_hit_b = model_w28_f_on_damage;
    ctrl->unk_F8 = model_w28_f_on_alert;
    ctrl->on_update = model_w28_f_on_update;
    ctrl->on_damage = model_w28_f_on_death;
    entity_set_part_flag(ctrl->actor, 0x11, 2);
    entity_set_part_flag(ctrl->actor, 0x10, 2);
    entity_set_part_flag(ctrl->actor, 0x12, 2);
    ctrl->actor->bones[16].skip_anim = 1;
    entity_w31_d_queue_step_handler(ctrl, model_w41_d_idle_or_approach);
    model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_watch_target);
}

void model_w41_d_idle_or_approach(ActorCtrl *ctrl) {
    if (model_w43_h_queue_band_step_handler(ctrl, model_w28_f_melee_attack,
                model_w28_f_walk_approach, model_w28_f_walk_approach, model_w28_f_walk_approach,
                NULL) == 0) {
        entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    }
}

void model_w41_d_patrol(ActorCtrl *ctrl, ModelInstance *target) {
    ACTOR_WORK(ctrl, ActorWorkSpawn)->active_flag = 1;
    ACTOR_WORK(ctrl, ActorWorkSpawn)->patrol_timer -= 1;
    switch (ctrl->step_state) {
    case 0:
        if (model_w28_f_step_idle_anim(ctrl, ctrl->step_timer) != 0) {
            ACTOR_WORK(ctrl, ActorWorkSpawn)->patrol_timer = entity_rand_range(0x4B0, 0x708);
            ctrl->step_state = 1;
        }

        break;
    case 1:
        ACTOR_WORK(ctrl, ActorWorkSpawn)->action_timer = entity_rand_range(0x1E, 0x78);
        ctrl->step_state = 2;
    /* fall through */
    case 2:
        ACTOR_WORK(ctrl, ActorWorkSpawn)->action_timer -= 1;
        switch (model_w32_a_get_target_band_and_aim(ctrl)) {
        case 0:
            entity_w31_d_queue_step_handler(ctrl, model_w28_f_melee_attack);
            break;
        case 1:
            if (ctrl->step_timer < 0x79) {
                ctrl->step_state = 3;
            } else {
                entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);
            }

            break;
        case 2:
            if (ACTOR_WORK(ctrl, ActorWorkSpawn)->patrol_timer < 0) {
                entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);
            } else if (ACTOR_WORK(ctrl, ActorWorkSpawn)->action_timer < 0) {
                ctrl->step_state = 3;
            }

            break;
        case 3:
            ctrl->step_state = 3;
            break;
        case 4:
            entity_w31_d_queue_step_handler(ctrl, model_w41_d_idle_or_approach);
            break;
        }

        break;
    case 3:
        if (ACTOR_WORK(ctrl, ActorWorkSpawn)->aggro_flag != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);

            return;
        }

        model_w28_f_reset_walk(ctrl);
        ctrl->step_state = 4;
    /* fall through */
    case 4:
        if (model_w28_f_step_walk_cycle(ctrl, target) != 0) {
            ctrl->step_state = 1;
        }

        break;
    }
}
