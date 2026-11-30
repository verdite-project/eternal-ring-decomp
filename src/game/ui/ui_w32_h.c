/* Spell emitter state dispatcher (0x001B4DF8 - 0x001B4E3B). */
#include "common.h"
#include "ui/ui_w32_h.h"

void ui_w32_h_spell_update(UiW32HSpell *spell) {
    effect_w33_c_find_spell_target();
    D_0034C838[spell->state](spell);
}
