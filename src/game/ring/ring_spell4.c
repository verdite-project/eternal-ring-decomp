/* Ring barrier spell initialization. */
#include "common.h"
#include "ring/ring_spell.h"
#include "game/sound.h"
#include "actor.h"
#include "game_work.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/ring.h"

void ring_spell_barrier_init(Spell *spell) {
    Spell *preset;
    PlayerRenderWork *render_work;

    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x214, 0x370050);
    preset = menu_spell_find_matching_slot(spell);
    if (preset != NULL) {
        *spell = *preset;
        render_work = &player_render_work;
        render_work->aura_timer_c = 0x6CC;
        spell->timer = 2;
        preset->active = 0;

        return;
    }

    D_001FF52C[0] = 0x708;
    spell->timer = 2;
    spell->active_flag = 0;
}
