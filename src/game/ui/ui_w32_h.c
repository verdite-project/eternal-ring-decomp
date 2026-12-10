/* Spell emitter state dispatcher (0x001B4DF8 - 0x001B4E3B). */
#include "common.h"
#include "ui/ui_w32_h.h"

void ui_w32_h_spell_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C838[spell->state](spell);
}
