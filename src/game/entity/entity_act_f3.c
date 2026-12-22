/* Wing-boss jump launch, hit hooks, retreat, jump arc, and wing setup (0x00133648 - 0x00133A5F). */
#include "common.h"
#include "entity/entity_act_f.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "sdk/stdlib.h"
#include "game/effect.h"

void entity_act_f_launch_jump(ActorCtrl *ctrl) {
    f32 gravity;
    f32 init_vel_y;
    f32 flight_frames;

    gravity = -D_0035B9E8;
    init_vel_y = D_0035B9EC;
    ctrl->gravity = init_vel_y;
    ctrl->velocity[1] = gravity;
    flight_frames = (f32)(entity_w48_a_calc_jump_frames(ctrl->actor->pos[1],
                                  ACTOR_WORK(ctrl, ActorWorkAim)->max_height, gravity, init_vel_y) +
                          2);
    ctrl->velocity[0] = (ctrl->target_pos[0] - ctrl->actor->pos[0]) / flight_frames;
    ctrl->velocity[2] = (ctrl->target_pos[2] - ctrl->actor->pos[2]) / flight_frames;
}

void entity_act_f_on_hit_a(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
}

void entity_act_f_on_hit_bc(ActorCtrl *ctrl) {
    ctrl->push_scale = 1.0f;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        ctrl->push_scale = 0.2f;
        entity_w41_b_set_band_step_handler(ctrl, entity_w42_h_select_band_action,
                entity_w42_h_select_band_action, entity_act_f_strafe_circle, entity_act_f_idle_turn,
                entity_w42_h_select_band_action);
    }
}

void entity_act_f_retreat(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_motion_op_b540(actor, 0, 1);
        ctrl->step_state++;
        break;
    case 1:
        if (entity_motion_op_ba30(actor, 0) != 0) {
            s32 duration;

            entity_motion_op_b6b0(ctrl, 1, 1, 0.3f);
            duration = (rand() % 0x1E) + 0xA;
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = -3.0f;
            ctrl->step_state++;
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = duration;
        }

        break;
    case 2:
        if (--ACTOR_WORK(ctrl, ActorWorkAim)->action_timer > 0) {
            entity_actor_move_forward(actor, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
        } else {
            entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
        }

        break;
    }
}

s32 entity_act_f_jump_arc(ActorCtrl *ctrl, ModelInstance *actor, EntityActFAttackParam *param) {
    f32 start_pos[4];

    ctrl->motion.fields.reset_flag = 0;
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->pos[0];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = actor->pos[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2] = actor->pos[2];
        Vector_Copy(ctrl->velocity, param->offset);
        ctrl->gravity = param->vel_y;
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        entity_motion_op_b890(ctrl, param->anim_rise, ctrl->step_timer, 0xA, 0, 0.2f);
        ctrl->velocity[1] += ctrl->gravity;
        actor->pos[1] += ctrl->velocity[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->height_offset += ctrl->velocity[1];
        entity_actor_move_strafe(actor, ctrl->velocity[0], ctrl->velocity[2]);
        if (ACTOR_WORK(ctrl, ActorWorkAim)->max_height <= actor->pos[1]) {
            actor->pos[1] = ACTOR_WORK(ctrl, ActorWorkAim)->max_height;
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_motion_op_b890(ctrl, param->anim_end, ctrl->step_timer, 0xA, 0, 0.2f) != 0) {
            start_pos[0] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0];
            start_pos[1] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1];
            start_pos[2] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[2];
            start_pos[3] = 0.0f;
            param->dist = Vec_DistanceXZ(start_pos, actor->pos);

            return 1;
        }

        break;
    }

    return 0;
}

void entity_act_f_init_wings(ActorCtrl *ctrl) {
    ctrl->actor->bones[0x14].skip_anim = 1;
    ctrl->actor->bones[0x15].skip_anim = 1;
    ctrl->actor->bones[0x17].skip_anim = 1;
    ctrl->actor->bones[0x16].skip_anim = 1;
    ctrl->unk_E0 = effect_free_voice_cb;
    ctrl->on_damage = entity_w44_e_death_fall;
    ctrl->motion.fields.flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, WingFlyer_FlyStep);
}
