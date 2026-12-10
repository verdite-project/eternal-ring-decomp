/* Primary map object AI and animation state helpers (0x0014C4D8 - 0x0014C630). */
#include "common.h"
#include "map_object/mapobj_ops.h"
#include "entity/entity_ctrl.h"
#include "actor.h"
#include "game/map_object.h"
#include "game/map.h"
#include "game/entity.h"

extern void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 slot_mask);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
// match: caller passes s32 args and ignores return value to match original codegen
extern void *entity_w30_e_spawn_aimed_spell_at_offset(
        ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 unk_a, f32 unk_b);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(
        ActorCtrl *ctrl, void *fn_a, void *fn_b, void *fn_c, void *fn_d, void *fn_e);
// match: callback signature in mapobj_ops.c
extern void map_w30_b_special_action(void);
// match: callback signature in mapobj_ops.c
extern void map_w30_b_attack_action(void);

void mapobj_step_idle_motion(ActorCtrl *ctrl) {
    entity_act_c_blend_or_play(
            ctrl, 1, 0, ACTOR_WORK(ctrl, ActorWorkAction)->action_timer, 0x14, 0.2f, 1);
}

void mapobj_nop_action(void) {}

void mapobj_step_chase_motion(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_d_turn_toward_target(ctrl, D_0035BE20);
    entity_actor_move_forward(actor, D_0035BE1C);
    entity_act_c_blend_or_play(
            ctrl, 1, 1, ACTOR_WORK(ctrl, ActorWorkAction)->action_timer, 0x14, 0.2f, 1);
}

void mapobj_update_primary(ActorCtrl *ctrl, ModelInstance *actor) {
    ACTOR_WORK(ctrl, ActorWorkAction)->action_timer += 1;
    ((MapObjActionFn)ACTOR_WORK(ctrl, ActorWorkAction)->action_fn)(ctrl, actor);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    if (ACTOR_WORK(ctrl, ActorWorkAction)->aim_enabled != 0) {
        Bone *model;

        mapobj_aim_upper_bones(ctrl, actor);
        model = actor->bones;
        model[5].skip_anim = 1;
        model[3].skip_anim = 1;
    } else {
        Bone *model = actor->bones;

        model[5].skip_anim = 0;
        model[3].skip_anim = 0;
    }

    entity_act_c_step_ctrl_masked(ctrl, 1);
}

s32 mapobj_register_callbacks(ActorCtrl *ctrl) {
    return entity_w41_b_change_band_step_handler(ctrl, map_w30_b_special_action,
            map_w30_b_special_action, func_0014C110, map_w30_b_attack_action,
            map_w30_b_attack_action);
}

void mapobj_trigger_death_fx(ActorCtrl *ctrl) {
    entity_ctrl_spawn_bone_back_fx(ctrl, 0xA6, 2, 5);
}

void mapobj_spawn_bone17_fx(ActorCtrl *ctrl) {
    entity_w30_e_spawn_aimed_spell_at_offset(
            ctrl, 0xA5, 1, ctrl->actor->bones[17].mat[3], 0.0f, 10.0f);
}
