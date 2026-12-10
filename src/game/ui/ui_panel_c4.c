/* Gale spell initialization and dispatch (part 4: 0x001B1960 - 0x001B19A8). */
#include "common.h"
#include "ui/ui_panel_c.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ui.h"

void ui_panel_c_init_gale(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->timer = 1;
    spell->state = 0;
    spell->active_flag = 1;
}

void ui_panel_c_dispatch_gale(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C7A8[spell->state](spell);
}
