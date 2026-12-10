/* Primary map object aim and action state helpers (0x0014C748 - 0x0014C820). */
#include "map_object/mapobj_ops.h"
#include "actor.h"
#include "game/map_object.h"
#include "game/entity.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);

s32 mapobj_toggle_attack_anim(s32 anim_id) {
    return (anim_id != 9) ? 9 : 8;
}

s32 mapobj_blend_idle_anim(ActorCtrl *ctrl, s32 timer) {
    return entity_act_c_blend_or_play(ctrl, 0, 0, timer, 0x28, 0.08f, 1);
}

void mapobj_aim_upper_bones(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_a_update_actor_matrices(actor);
    func_0012DDA0(actor, 3, 2, ctrl->target_pos, D_0032FF90, D_0035BE24);
    entity_w31_a_update_actor_matrices(actor);
    func_0012DDA0(actor, 5, 4, ctrl->target_pos, D_0032FFA0, D_0035BE28);
    entity_w31_a_update_actor_matrices(actor);
}

void mapobj_set_action(ActorCtrl *ctrl, MapObjActionFn action_fn) {
    ACTOR_WORK(ctrl, ActorWorkAction)->action_fn = action_fn;
    ACTOR_WORK(ctrl, ActorWorkAction)->action_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAction)->track_target = 0;
}

void mapobj_set_action_if_changed(ActorCtrl *ctrl, MapObjActionFn action_fn) {
    if (ACTOR_WORK(ctrl, ActorWorkAction)->action_fn != action_fn) {
        mapobj_set_action(ctrl, action_fn);
    }
}
