/* Effect beam attack transition, mode, and voice helpers. */
#include "effect/effect_ops.h"

extern s32 func_0012FA18(void *ctrl, s32 mode, f32 scale);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void func_00150350(EffectController *ctrl);
extern void map_zone_c_beam_attack(EffectController *ctrl, void *target);

// match: retail caller passes an extra f32 arg ignored by entity_alloc_voice
extern u8 entity_alloc_voice(EffectController *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(EffectController *ctrl, s32 stop_flag);

void effect_beam_start_attack(EffectController *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == func_00150350) {
        entity_free_voice(ctrl, 0);
        entity_w31_d_queue_step_handler(ctrl, map_zone_c_beam_attack);
    }
}

void effect_beam_set_mode(EffectController *ctrl, s32 mode) {
    func_0012FA18(ctrl, mode, D_0035BF20);
}

void effect_beam_play_voice(EffectController *ctrl, s32 index, s32 param_a) {
    entity_free_voice(ctrl, 0);
    entity_alloc_voice(ctrl, index, param_a, ctrl->actor->model->bones[9].mat[3], D_0035BF20);
}
