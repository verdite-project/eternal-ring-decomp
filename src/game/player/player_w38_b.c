/* Player healing ring spell initialization (0x00197390 - 0x001973F3). */
#include "common.h"
#include "player/player_w38_b.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"

void player_w38_b_heal_init(Spell *spell) {
    effect_w29_b_set_spell_faction(spell, 0);
    if (menu_spell_find_matching_slot(spell) != NULL) {
        spell->active = 0;

        return;
    }

    spell->timer = 0x3C;
    spell->active_flag = 0;
    sound_ops_a_play_se_simple(0x204, 0x3C006C);
    HealWaveSpell_SpawnSprites();
}
