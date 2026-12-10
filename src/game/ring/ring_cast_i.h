/* Ring cast spell target-sync, seek, and state dispatcher helpers. */
#ifndef ER_RING_RING_CAST_I_H
#define ER_RING_RING_CAST_I_H

#include "common.h"
#include "game/math.h"
#include "actor.h"

typedef void (*RingCastIStateFunc)(Spell *spell);

extern RingCastIStateFunc D_0034C720[];
extern RingCastIStateFunc D_0034C730[];
extern RingCastIStateFunc D_0034C740[];

extern void *func_0017CD20(Spell *spell, f32 *pos, s32 mode, f32 *out_dist);
extern void effect_w33_c_find_spell_target(void);
extern void func_001B8958(Spell *spell);
s32 ring_cast_i_sync_target_pos(Spell *spell);
void ring_cast_i_spell_a_update(Spell *spell);
void ring_cast_i_spell_a_seek(Spell *spell);
void ring_cast_i_spell_b_update(Spell *spell);
void ring_cast_i_spell_c_update(Spell *spell);
#endif
