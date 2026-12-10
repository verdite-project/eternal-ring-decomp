#include "common.h"
#include "actor.h"
#include "entity/entity_util.h"
#include "map_object/mapobj_behav.h"
#include "game/entity.h"
#include "game/map_object.h"

void Flyer_Update(ActorCtrl *ctrl, ModelInstance *actor) {
    ctrl->velocity[1] += D_0035BECC;
    if (ctrl->velocity[1] > D_0035BED0) {
        ctrl->velocity[1] = D_0035BED0;
    }

    if (ctrl->velocity[1] < -D_0035BED8) {
        ctrl->velocity[1] = -D_0035BED8;
    }

    actor->pos[1] += ctrl->velocity[1];
    entity_act_h_ease_f32_clamped(
            &actor->pos[0], ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0], D_0035BEE8, D_0035BEEC);
    entity_act_h_ease_f32_clamped(
            &actor->pos[1], ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1], D_0035BEE8, D_0035BEEC);
    entity_act_h_ease_f32_clamped(
            &actor->pos[2], ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2], D_0035BEE8, D_0035BEEC);
    actor->bones[20].skip_anim = ACTOR_WORK(ctrl, ActorWorkAim)->active_flag;
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_advance_ctrl_masked(ctrl, 2, D_0035BEF0);
    actor->bones[1].rot[2] = ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset;
    if (ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset != 0.0f) {
        entity_act_h_ease_angle_toward(&ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset, 0.0f, 20.0f);
    }

    if (ACTOR_WORK(ctrl, ActorWorkAim)->active_flag != 0) {
        entity_w31_a_update_actor_matrices(actor);
        entity_aim_bone_clamped_deg(actor, 0x14, 9, ctrl->target_pos, D_0032FFE0, 10.0f);
    }

    mapobj_flyer_tilt_wings(actor, D_0035BEF4 * PI / 180.0f);
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer++;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer++;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24--;
}
