#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/model.h"

s32 ModelCombat_DodgeJump(ActorCtrl *ctrl, ModelInstance *target, CombatDodge *dodge) {
    ctrl->motion.fields.reset_flag = 0;
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkDodge)->start_pos[0] = target->pos[0];
        ACTOR_WORK(ctrl, ActorWorkDodge)->start_pos[1] = target->pos[1];
        ACTOR_WORK(ctrl, ActorWorkDodge)->start_pos[2] = target->pos[2];
        Vector_Copy(ctrl->velocity, dodge->velocity);
        ctrl->gravity = dodge->gravity;
        ctrl->step_state++;
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, dodge->jump_anim, ctrl->step_timer, 10, 0.2f, 0);
        entity_act_c_blend_or_play(ctrl, 1, dodge->jump_anim, ctrl->step_timer, 10, 0.2f, 0);
        entity_actor_move_strafe(target, ctrl->velocity[0], ctrl->velocity[2]);
        ctrl->velocity[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            model_behav_arena_effect(ctrl, target->pos);
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        entity_act_c_blend_or_play(ctrl, 0, dodge->land_anim, ctrl->step_timer, 10, 0.2f, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, dodge->land_anim, ctrl->step_timer, 10, 0.2f, 0) !=
                0) {
            return 1;
        }

        break;
    }

    return 0;
}
