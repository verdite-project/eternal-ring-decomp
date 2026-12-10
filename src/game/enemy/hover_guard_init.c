#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"

void HoverGuard_Init(ActorCtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;

    if (entity_act_d_has_parent_id(ctrl, 0x1A) != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = 0.0f;
        Vector_Copy(ctrl->anchor_pos, ctrl->parent->anchor_pos);
        Vector_Copy(actor->pos, ctrl->parent->anchor_pos);
        actor->clip_dist = 1000.0f;
        ctrl->active = 0;
        ctrl->on_hit_b = ctrl->on_hit_a = hover_entity_on_hit;
        ctrl->on_damage = hover_entity_on_death;
        ctrl->unk_E0 = hover_entity_free_voice;
        ctrl->on_update = hover_entity_update;
        ctrl->flags |= 0xC;
        ctrl->sub_flag_b = 1;
        entity_w31_d_queue_step_handler(ctrl, map_w38_g_hover_guard_drop_step);
    }
}
