/* Effect guardian spawn state callback. */
#include "effect/effect_ops.h"
#include "actor.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *user_data);
extern void map_zone_c_guardian_wake(ActorCtrl *ctrl, void *target);
// match: caller passes s32 args and ignores s32 return matching retail callsite
extern s32 map_w35_i_set_anim_mode(ActorCtrl *ctrl, s32 param_a, s32 param_b, f32 scale);
// match: caller passes s32 arg and ignores s32 return matching retail callsite
extern s32 map_w35_i_set_track_mode(ActorCtrl *ctrl, s32 param);

void effect_guardian_spawn(ActorCtrl *ctrl) {
    f32 speed = 0.15f;

    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x14, speed, 0);
    entity_act_c_blend_or_play(ctrl, 3, 0, ctrl->step_timer, 0x14, speed, 0);
    map_w35_i_set_track_mode(ctrl, 0);
    map_w35_i_set_anim_mode(ctrl, 0, 1, 1.0f);
    entity_w41_b_set_band_step_handler(ctrl, map_zone_c_guardian_wake, map_zone_c_guardian_wake,
            map_zone_c_guardian_wake, map_zone_c_guardian_wake, NULL);
}
