/* Ring cast spell B init and state dispatcher (0x001AE440 - 0x001AE4D4). */
#include "common.h"
#include "ring/ring_cast_g.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

void ring_cast_g_spell_b_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 10;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 1;
}

void ring_cast_g_spell_b_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C778[spell->state](spell);
}
