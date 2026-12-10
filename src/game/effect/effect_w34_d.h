/* Spell B lifecycle initialization and state dispatch helpers. */
#ifndef ER_EFFECT_EFFECT_W34_D_H
#define ER_EFFECT_EFFECT_W34_D_H

#include "common.h"
#include "actor.h"

typedef void (*EffectW34DSpellFunc)(Spell *spell);

extern EffectW34DSpellFunc D_0034C0F0[];

extern void effect_w33_c_find_spell_target(Spell *spell);
#endif
