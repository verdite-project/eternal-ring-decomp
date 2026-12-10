/* Model sentinel death callback and beam position/alpha accessors. */
#include "common.h"
#include "model/model_behav.h"
#include "actor.h"
#include "game/model.h"
#include "game/math.h"

extern s32 effect_burst_run(void *ctrl, void *target);
// match: arg1 is s32 bone index (0x1D, 0x1A) in retail call sites
extern void func_00113C30(ModelInstance *actor, s32 bone_idx, f32 *out_pos);
extern s32 model_w46_i_sentinel_set_beam_alpha(ActorCtrl *ctrl, f32 alpha);

void model_behav_sentinel_on_death(ActorCtrl *ctrl, ModelInstance *target) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkBeam)->sub_phase = 0;
        model_w46_i_sentinel_set_beam_alpha(ctrl, 0.0f);
    }

    effect_burst_run(ctrl, target);
}

void model_behav_calc_beam_origin(f32 *out_pos, ModelInstance *actor) {
    f32 bone_a[4];
    f32 bone_b[4];

    func_00113C30(actor, 0x1D, bone_a);
    func_00113C30(actor, 0x1A, bone_b);
    Vector_Add(out_pos, bone_a, bone_b);
    out_pos[0] *= 0.5f;
    out_pos[1] *= 0.5f;
    out_pos[2] *= 0.5f;
}

void model_behav_update_beam_pos(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkBeam)->work48.beam != NULL) {
        model_behav_calc_beam_origin(
                ACTOR_WORK(ctrl, ActorWorkBeam)->work48.beam->pos, ctrl->actor);
    }
}

f32 model_behav_get_beam_alpha(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkBeam)->work48.beam != NULL) {
        return ACTOR_WORK(ctrl, ActorWorkBeam)->work48.beam->alpha;
    }

    return 1.0f;
}
