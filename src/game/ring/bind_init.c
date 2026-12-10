#include "common.h"
#include "game/gfx.h"
#include "game/ring.h"
#include "game/effect.h"
#include "game/item.h"
#include "actor.h"

void RingBind_Init(Spell *spell) {
    f32 dist;
    ActorCtrl *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
            (target_actor = Spell_FindAimedActor(&dist)) == NULL || dist > 2048.0f ||
            (spell->target = target_actor, ring_cast_a_snap_to_target_center(spell) != 0)) {
        spell->timer = 0x40;
        spell->state = 3;

        return;
    }

    spell->active_flag = 1;
    spell->timer = 0x5A;
    spell->state = 0;
    effect_w29_b_max_actor_mark(target_actor, 0x120);
}
