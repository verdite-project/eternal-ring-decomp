/* Entity caster AI hit/death callbacks, update, and bone aiming helpers. */
#include "common.h"
#include "entity/entity_ai.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 slot);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 effect_burst_run(ActorCtrl *ctrl, void *target);
extern s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
extern void enemy_w48_f_caster_decide(ActorCtrl *ctrl, ModelInstance *actor);

void entity_caster_on_hit(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    }

    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 1;
        entity_w31_d_queue_step_handler(ctrl, enemy_w48_f_caster_decide);
    }
}

void entity_caster_on_die(ActorCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    }

    effect_burst_run(ctrl, target);
}

void entity_caster_update(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ACTOR_WORK(ctrl, ActorWorkLinked)->track_target != 0) {
        Bone *model;

        entity_caster_aim_bones(ctrl, actor);
        model = actor->bones;
        model[9].skip_anim = 1;
        model[11].skip_anim = 1;
    } else {
        Bone *model = actor->bones;

        model[9].skip_anim = 0;
        model[11].skip_anim = 0;
    }

    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
}

void entity_caster_aim_bones(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_a_update_actor_matrices(actor);
    func_0012DDA0(actor, 9, 2, ctrl->target_pos, D_00330310, D_0035C074);
    entity_w31_a_update_actor_matrices(actor);
    func_0012DDA0(actor, 0xB, 0xA, ctrl->target_pos, D_00330320, D_0035C070);
    entity_w31_a_update_actor_matrices(actor);
}
