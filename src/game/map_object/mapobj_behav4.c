/* Flyer death/variant helpers and drake initialization/idle (0x0014F5F8 - 0x0014F7F8). */
#include "common.h"
#include "map_object/mapobj_behav.h"
#include "effect/effect_ops.h"
#include "actor.h"

extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void func_0012B0D0(void *init_arg);
extern void entity_act_c_set_bone_channel_mask_range(
        ModelInstance *actor, s32 param1, s32 param2, s32 param3);
extern s32 entity_act_c_blend_or_play(MapObjBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer,
        s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 func_0012FA18(void *ctrl, s32 mode, f32 scale);
extern s32 entity_w31_d_queue_step_handler(MapObjBehavCtrl *ctrl, void *handler);
extern void func_0014F7F8(void);
extern void map_w38_j_drake_update(MapObjBehavCtrl *ctrl, ModelInstance *actor);

void mapobj_flyer_start_death(MapObjBehavCtrl *ctrl) {
    ctrl->flags |= 0x40;
    entity_w31_d_queue_step_handler(ctrl, mapobj_flyer_on_die);
}

s32 mapobj_flyer_get_variant_idx(MapObjBehavCtrl *ctrl) {
    switch (ctrl->entity_id) {
    case 0x34:
        return 0;
    case 0x35:
        return 1;
    case 0x36:
        return 2;
    case 0x37:
        return 3;
    case 0x38:
        return 4;
    case 0x39:
        return 5;
    default:
        return 6;
    }
}

void mapobj_drake_enter_init(MapObjBehavCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, mapobj_drake_init);
}

void mapobj_drake_init(MapObjBehavCtrl *ctrl, void *init_arg) {
    func_0012B0D0(init_arg);
    ctrl->aim_active = 0;
    ctrl->track_active = 0;
    mapobj_drake_set_aim_target(ctrl, 0.0f);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 4, 8, 2);
    ctrl->on_update = map_w38_j_drake_update;
    ctrl->on_free_voice = effect_free_voice_cb;
    ctrl->status.status_bits |= ((u64)0x8000 << 34);
    ctrl->flags |= 0xA;
    entity_w31_d_queue_step_handler(ctrl, mapobj_drake_idle);
}

void mapobj_drake_idle(MapObjBehavCtrl *ctrl, ModelInstance *actor) {
    mapobj_drake_set_aim_target(ctrl, 0.0f);
    if (ctrl->step_state == 0) {
        ctrl->status.wait.wait_limit = entity_rand_range(0x96, 0xF0);
        ctrl->step_state += 1;
    }

    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x14, 0.3f, 0);
    if (actor->bones[3].frame_timer == 0x78) {
        func_0012FA18(ctrl, 2, 100000.0f);
    }

    if (entity_act_c_is_anim_finished(actor, 0, 0) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_0014F7F8);
    }
}
