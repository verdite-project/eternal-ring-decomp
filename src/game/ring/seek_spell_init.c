#include "common.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "game/effect.h"
#include "game/math.h"
#include "game/ring.h"

void SeekSpell_Init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 0;
    spell->max_timer = spell->timer = 0x258;
    spell->rot[0] = PI / 4 - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * HALF_PI;
    spell->rot[1] = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    spell->flags &= ~0x10000;
}
