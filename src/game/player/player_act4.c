/* Player burst spell initialization. */
#include "common.h"
#include "player/player_act.h"
#include "game/player.h"
#include "game/sound.h"
#include "actor.h"

extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);

void player_spell_burst_init(Spell *spell) {
    spell->active_flag = 0;
    spell->timer = 0x20;
    sound_ops_a_play_se_simple(0x203, 0x3C006C);
    func_00193828();
    effect_w29_b_set_spell_faction(spell, 0);
}
