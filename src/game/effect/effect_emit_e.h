/* Orb, blast, beam, and target-orb emitter effect helpers. */
#ifndef ER_EFFECT_EFFECT_EMIT_E_H
#define ER_EFFECT_EFFECT_EMIT_E_H

#include "common.h"
#include "core/game.h"
#include "actor.h"

typedef void (*EffectEmitEStateFunc)(Spell *spell);

extern EffectEmitEStateFunc D_0034C1A0[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
void effect_emit_e_orb_cleanup_a(Spell *spell);
void effect_emit_e_orb_cleanup_b(Spell *spell);
void effect_emit_e_blast_init(Spell *spell);
void effect_emit_e_beam_init(Spell *spell);
void effect_emit_e_target_orb_init(Spell *spell);
void effect_emit_e_target_orb_update(Spell *spell);
#endif
