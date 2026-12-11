/*
 * func_00153798 (0x153798): near 5 of 94.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "entity/entity_ai.h"
#include "entity/entity_w31_d.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

extern s32 D_0035C06C;

void func_00153798(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 offset[4];

    D_0035C06C = (D_0035C06C + 1) & 3;
    ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count = 0;
    actor = ctrl->actor;
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = D_0035C06C;
    entity_sentinel_advance_offset(ctrl);
    if (entity_act_d_has_parent_id(ctrl, 0x2E)) {
        offset[0] = ACTOR_WORK(ctrl, ActorWorkLinked)->offset_x;
        offset[1] = ACTOR_WORK(ctrl, ActorWorkLinked)->offset_y;
        offset[2] = 0.0f;
        offset[3] = 0.0f;
        Vector_Copy(ctrl->anchor_pos, ctrl->parent->anchor_pos);
        Vector_Copy(actor->rot, ctrl->parent->actor->rot);
        entity_actor_calc_local_delta(actor->pos, ctrl->actor, offset);
        Vector_Add(actor->pos, actor->pos, ctrl->anchor_pos);
    } else if (current_stage_id == 0x17) {
        return;
    }
    ctrl->on_update = entity_sentinel_update;
    ctrl->on_check_guard = entity_sentinel_check_owner_hit;
    ctrl->on_hit_b = ctrl->on_hit_a = entity_sentinel_on_hit;
    ctrl->on_damage = entity_sentinel_on_die;
    ctrl->flags |= 8;
    ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = NULL;
    entity_w44_e_set_forward_velocity(ctrl, 1.0f);
    entity_ai_aim_at_target(ctrl, ctrl->actor, 1.0f);
    entity_w31_d_queue_step_handler(ctrl, entity_sentinel_spawn_wait);
    entity_ai_set_sub_action(ctrl, entity_sentinel_nop);
}
