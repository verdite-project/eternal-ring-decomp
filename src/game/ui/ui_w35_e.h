/* Spell no-op callbacks and ring B emitter (0x001B7B10 - 0x001B7D57). */
#ifndef ER_UI_UI_W35_E_H
#define ER_UI_UI_W35_E_H

#include "common.h"
#include "sdk/libvu0.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 D_003561A0;

extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);
void ui_w35_e_ring_b_init(Spell *spell);
void ui_w35_e_ring_b_update(Spell *spell);
#endif
