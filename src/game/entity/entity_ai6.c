/* Entity caster summon helper and sub-timer reset. */
#include "common.h"
#include "entity/entity_ai.h"
#include "actor.h"
#include "game/entity.h"
#include "game/enemy.h"

extern Spell *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);

void entity_caster_ensure_summon(ActorCtrl *ctrl) {
    ModelInstance *actor;

    if (func_00154800(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl) == 0) {
        actor = ctrl->actor;
        ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl =
                func_0012C360(ctrl, 0xAE, 2, actor->bones[11].mat[3], actor->rot);
    }
}

void entity_ai_reset_sub_timers(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = 0;
}
