/* Ring cure spell initialization. */
#include "common.h"
#include "ring/ring_spell.h"
#include "game/ring.h"
#include "game/sound.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"

void ring_spell_cure_init(Spell *spell) {
    effect_w29_b_set_spell_faction(spell, 0);
    if (menu_spell_find_matching_slot(spell) != NULL) {
        spell->active = 0;

        return;
    }

    spell->timer = 0x70;
    spell->active_flag = 0;
    sound_ops_a_play_se_simple(0x204, 0x3C006C);
    CureWaveSpell_SpawnCastSprites();
}
