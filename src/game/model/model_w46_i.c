/* Sentinel beam attack state handler (0x00138370 - 0x00138540). */
#include "common.h"
#include "model/model_w46_i.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

extern s32 entity_motion_op_b540(ModelInstance *actor, s32 anim_id, s32 flags);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern void model_behav_sentinel_idle(ActorCtrl *ctrl, ModelInstance *target);
extern f32 model_behav_get_beam_alpha(ActorCtrl *ctrl);

void model_w46_i_sentinel_beam(ActorCtrl *ctrl, ModelInstance *target) {
    f32 beam_pos[4];
    f32 beam_rot[4];
    f32 alpha;

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkOrb)->sub_phase = 1;
        func_0012F9C0(ctrl, 1);
        ctrl->step_state += 1;
    /* fall through */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 0x11, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
            model_behav_calc_beam_origin(beam_pos, target);
            beam_rot[0] = 0.0f;
            beam_rot[1] = target->rot[1];
            beam_rot[2] = 0.0f;
            ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx =
                    func_0012C360(ctrl, 0x82, 1, beam_pos, beam_rot);
            ctrl->step_state += 1;
        }

        return;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        alpha = model_behav_get_beam_alpha(ctrl) + 0.016666668f;
        if (alpha >= 0.99f) {
            alpha = 0.99f;
            entity_motion_op_b540(target, 0x12, 0);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        model_w46_i_sentinel_set_beam_alpha(ctrl, alpha);
        ctrl->wait_timer = entity_rand_range(0xA, 0x1E);
        break;
    case 3:
        if (ctrl->step_timer == 0x1E) {
            model_w46_i_sentinel_set_beam_alpha(ctrl, 1.0f);
            func_0012F9C0(ctrl, 0);
        }

        if (entity_motion_op_ba30(ctrl->actor, 0x12) != 0) {
            ACTOR_WORK(ctrl, ActorWorkOrb)->sub_phase = 0;
            ACTOR_WORK(ctrl, ActorWorkOrb)->turn_side = 0;
            entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        }

        break;
    }
}
