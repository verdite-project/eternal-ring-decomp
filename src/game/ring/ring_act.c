/* Ring aura spell initialization. */
#include "common.h"
#include "ring/ring_act.h"
#include "game/sound.h"
#include "actor.h"
#include "game_work.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/ring.h"

void ring_act_aura_init(Spell *spell) {
    Spell *preset;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x206, 0x360050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        player_render_work.aura_timer_d = 0x23A;
        spell->timer = 2;
        preset->active = 0;

        return;
    }

    D_001FF530[0] = 0x258;
    spell->timer = 2;
    spell->state = 0;
}
