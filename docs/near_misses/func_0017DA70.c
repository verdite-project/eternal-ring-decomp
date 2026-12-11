/*
 * func_0017DA70 (0x17DA70): near 54.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/effect.h"

void func_0017DA70(void) {
    ActorCtrl *ctrl;
    Spell *spell;
    u16 flags;
    s32 count;
    s32 i;

    effect_w33_c_copy_camera_ground_pos();
    D_0035C370 = 0;
    count = stage_control->active_slots;
    ctrl = active_actor_slots;
    if (count != 0) {
        i = count;
        count = 0;
        do {
            if (ctrl->active != 0 && ctrl->entity_id != 0 && ctrl->health > 0 && !(ctrl->flags & 0x80)) {
                flags = ctrl->actor->flags;
                if (!(flags & 2)) if (!(ctrl->actor->flags & 1)) {
                    D_0034C320[count] = ctrl;
                    count++;
                }
            }

            i--;
            ctrl++;
        } while (i != 0);

        D_0035C370 = count;
    }

    spell = menu_spell_slots;
    for (i = 0x1FF; i >= 0; i--, spell++) {
        if (spell->active != 0) {
            D_0034BD68[spell->spell_id](spell);
            if (--spell->timer == 0) {
                spell->active = 0;
            }
        }
    }
}
