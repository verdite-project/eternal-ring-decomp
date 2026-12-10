/* Player storm spell initialization and state dispatch. */
#include "common.h"
#include "player/player_act.h"
#include "game/effect.h"
#include "actor.h"
#include "game/item.h"

extern Spell *menu_spell_find_matching_slot(Spell *spell);
// match: caller passes unused f32 dist arg matching retail callsite
extern s32 player_w33_d_snap_target_to_floor(Spell *spell, f32 dist);
extern void (*D_0034C218[])(Spell *spell);

void player_spell_storm_init(Spell *spell) {
    f32 dist;
    ActorCtrl *actor_slot;

    if (menu_spell_find_matching_slot(spell) != NULL ||
            (actor_slot = func_0017C500(&dist)) == NULL || dist > 2048.0f ||
            (spell->target = actor_slot, player_w33_d_snap_target_to_floor(spell, dist) != 0)) {
        spell->timer = 0x30;
        spell->state = 3;

        return;
    }

    SPELL_WORK(spell, SpellWorkMove)->effect = NULL;
    spell->state = 0;
    spell->timer = 0xB4;
    effect_w29_b_set_active_actor_marks(0x244);
}

void player_spell_storm_update(Spell *spell) {
    D_0034C218[spell->state](spell);
}
