#include "common.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

void FactionPillarSpell_Init(Spell *spell) {
    s32 timer;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    timer = 0xA;
    spell->active_flag = 1;
    spell->timer = timer;
    spell->state = 0;
    spell->sub_timer = 0;
}
