/* Player spell C initialization (0x001956A0 - 0x0019575F). */
#include "common.h"
#include "player/player_w49_h.h"
#include "game/effect.h"
#include "actor.h"
#include "game/item.h"
#include "game/player.h"

void player_w49_h_spell_c_init(Spell *spell) {
    Vec4 unused_scale;
    Vec4 unused_color;
    f32 dist;
    ActorCtrl *target_actor;

    unused_scale = player_spell_scale_vec4;
    unused_color = effect_color_128_vec4;
    if (menu_spell_find_matching_slot(spell) != NULL ||
            (target_actor = Spell_FindAimedActor(&dist)) == NULL || dist > 2048.0f ||
            (spell->target = target_actor, ring_cast_h_init_target_pos_a(spell, dist) != 0)) {
        spell->timer = 0x40;
        spell->state = 4;

        return;
    }

    SPELL_WORK(spell, SpellWorkTimed)->active_slot = NULL;
    spell->state = 0;
    spell->timer = 0xB4;
    effect_w29_b_set_active_actor_marks(0x212);
}
