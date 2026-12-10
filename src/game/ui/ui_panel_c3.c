/* Cyclone spell initialization and dispatch (part 3: 0x001B1198 - 0x001B1200). */
#include "common.h"
#include "ui/ui_panel_c.h"
#include "game/sound.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ui.h"

void ui_panel_c_init_cyclone(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xC9;
    spell->max_timer = 0xC9;
    spell->active_flag = 1;
    sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
}

void ui_panel_c_dispatch_cyclone(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C7A0[spell->state](spell);
}
