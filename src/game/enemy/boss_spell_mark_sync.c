#include "common.h"
#include "actor.h"
#include "game/enemy.h"

void BossPart_SyncSpellMarks(ActorCtrl *ctrl_a, ActorCtrl *ctrl_b) {
    if ((ctrl_a->entity_id == 0x13 && ctrl_b->entity_id == 0x20) ||
            (ctrl_b->entity_id == 0x13 && ctrl_a->entity_id == 0x20)) {
        if (ctrl_a->spell_mark < ctrl_b->spell_mark) {
            ctrl_a->spell_mark = ctrl_b->spell_mark;
        } else {
            ctrl_b->spell_mark = ctrl_a->spell_mark;
        }

        if (ctrl_a->spell_rank < ctrl_b->spell_rank) {
            ctrl_a->spell_rank = ctrl_b->spell_rank;
        } else {
            ctrl_b->spell_rank = ctrl_a->spell_rank;
        }
    }
}
