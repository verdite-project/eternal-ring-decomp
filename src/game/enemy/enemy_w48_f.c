/* Enemy orb link progress helper (0x001533F0 - 0x00153427). */
#include "common.h"
#include "enemy/enemy_w48_f.h"
#include "actor.h"
#include "game/enemy.h"

s32 enemy_w48_f_set_linked_progress(ActorCtrl *ctrl, f32 value) {
    BoneFxHandle *link = ACTOR_WORK(ctrl, ActorWorkLinked)->link.effect;

    if (link != NULL) {
        link->unk_4C = value;
        if (1.0f <= value) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->link.effect = NULL;

            return 1;
        }
    }

    return 0;
}
