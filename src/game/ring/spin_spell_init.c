#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

void SpinSpell_Init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    SPELL_WORK(spell, SpellWorkBank)->prev_yaw = spell->rot[1];
    spell->timer = 0xA;
    spell->sub_timer = 0;
    spell->state = 0;
    SPELL_WORK(spell, SpellWorkVel)->active_slot = NULL;
    spell->max_timer = 0xA;
}
