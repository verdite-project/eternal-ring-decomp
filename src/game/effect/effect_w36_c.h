/* Spell update state dispatch helper. */
#ifndef ER_EFFECT_EFFECT_W36_C_H
#define ER_EFFECT_EFFECT_W36_C_H

#include "common.h"
#include "actor.h"

typedef void (*EffectW36CSpellFunc)(Spell *spell);

extern EffectW36CSpellFunc D_0034C190[];

extern void effect_w33_c_find_spell_target(Spell *spell);
void effect_w36_c_spell_update(Spell *spell);
#endif
