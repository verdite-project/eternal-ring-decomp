/* Shield spell state dispatcher (part 2: 0x001B6660). */
#include "common.h"
#include "ui/ui_panel_a.h"
#include "actor.h"
#include "game/ui.h"
#include "game/effect.h"

void ui_panel_a_update_shield_b(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C850[spell->state](spell);
}
