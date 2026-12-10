/* Player spell initialization handler (0x00198EA8 - 0x00198F07). */
#include "common.h"
#include "player/player_w35_h.h"
#include "actor.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/player.h"

void player_w35_h_spell_init(Spell *spell) {
    if (menu_spell_find_matching_slot(spell) != NULL) {
        spell->active = 0;

        return;
    }

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->timer = 0xC8;
    spell->sub_timer = 0x20;
    spell->max_timer = 0;
    spell->active_flag = 0;
}
