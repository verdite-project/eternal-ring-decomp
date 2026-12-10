#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/ring.h"

void SkySpell_Init(Spell *spell) {
    f32 dist;
    ActorCtrl *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
            (target_actor = Spell_FindAimedActor(&dist)) == NULL || dist > 2048.0f ||
            (spell->target = target_actor, ring_cast_d_init_target_ground_pos(spell) != 0)) {
        spell->timer = 0x40;
        spell->state = 4;

        return;
    }

    spell->rot[1] = 0.0f;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->rot[0] = -PI / 2;
    SPELL_WORK(spell, SpellWorkSky)->origin_y = spell->pos[1];
    spell->timer = 0x3C;
    spell->active_flag = 1;
    effect_w29_b_max_actor_mark(target_actor, 0x118);
}
