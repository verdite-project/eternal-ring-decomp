/* Spell initialization and state dispatchers (0x001B5298 - 0x001B5334, 0x001B5568 - 0x001B55E8). */
#ifndef ER_UI_UI_W32_F_H
#define ER_UI_UI_W32_F_H

#include "common.h"
#include "game/math.h"
#include "actor.h"

typedef void (*UiW32FStateFunc)(Spell *spell);

extern UiW32FStateFunc D_0034C848[];

extern void effect_w33_c_find_spell_target(void);
#endif
