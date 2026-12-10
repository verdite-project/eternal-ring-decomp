/* Map lurker spit attack behavior (0x0014A708 - 0x0014A87C). */
#include "common.h"
#include "map/map_w49_d.h"
#include "actor.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern void entity_free_voice(ActorCtrl *ctrl, s32 stop_flag);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void func_00149EE8(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_0014A238(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_lurker_action_attack(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_lurker_action_step(ActorCtrl *ctrl, ModelInstance *actor);

void map_w49_d_lurker_spit(ActorCtrl *ctrl, ModelInstance *actor) {
    Bone *model;

    switch (ctrl->step_state) {
    case 0:
        entity_free_voice(ctrl, 1);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1: {
        f32 blend_speed = 0.15f;

        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0xF, blend_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0xF, blend_speed, 0) != 0) {
            model = actor->bones;
            if (model[10].frame_timer >= 0xBU) {
                func_0012C360(ctrl, 0x92, 1, model[13].mat[3], actor->rot);
                ctrl->step_timer = 0;
                ctrl->step_state += 1;
            }
        }
    } break;
    case 2:
        if (entity_act_c_is_anim_finished(actor, 1, 9) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, func_0014A238,
                    func_00149EE8, func_00149EE8, map_lurker_action_step);
        }

        break;
    }
}
