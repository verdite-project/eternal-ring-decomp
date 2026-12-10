/* Enemy orb link progress helper (0x001533F0 - 0x00153427). */
#include "common.h"
#include "enemy/enemy_w48_f.h"
#include "actor.h"

s32 enemy_w48_f_set_linked_progress(EnemyW48FCtrl *ctrl, f32 value) {
    BoneFxHandle *link = ctrl->orb_link;

    if (link != NULL) {
        link->unk_4C = value;
        if (1.0f <= value) {
            ctrl->orb_link = NULL;

            return 1;
        }
    }

    return 0;
}
