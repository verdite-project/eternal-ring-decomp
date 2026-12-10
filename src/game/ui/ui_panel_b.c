/* Ring spell bolt A initialization and state dispatcher (part 1: 0x001B2230 - 0x001B2280). */
#include "common.h"
#include "ui/ui_panel_b.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ui.h"

void ui_panel_b_bolt_a_init(Spell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xA;
    spell->active_flag = 1;
}

void ui_panel_b_bolt_a_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C7B8[spell->state](spell);
}
