#include "common.h"
#include "actor.h"
#include "game/entity.h"

static s32 Caster_IsSummonActive(ActorCtrl *ctrl, Spell *summon) {
    if (summon == NULL) {
        return 0;
    }

    if (summon->active != 0 && summon->owner == ctrl &&
            summon->meta == Spell_GetParamsInline(0xAE)) {
        return 1;
    }

    return 0;
}

void Caster_EnsureSummon(ActorCtrl *ctrl) {
    ModelInstance *actor;

    if (Caster_IsSummonActive(ctrl, ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl) == 0) {
        actor = ctrl->actor;
        ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl =
                Actor_SpawnSpell(ctrl, 0xAE, 2, actor->bones[11].mat[3], actor->rot);
    }
}

void Actor_ClearLinkedCounters(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = 0;
}
