/* Player healing spell initialization helper (0x001918B8 - 0x00191907). */
#include "common.h"
#include "player/player_w40_a.h"
#include "actor.h"
#include "game/effect.h"
#include "game/player.h"

void player_w40_a_spell_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->phase_timer = 0;
    spell->timer = 0xA;
    spell->active_flag = 1;
}
