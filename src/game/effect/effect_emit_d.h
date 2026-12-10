/* Effect emitters for spell initialization, beam update, and arc setup. */
#ifndef ER_EFFECT_EFFECT_EMIT_D_H
#define ER_EFFECT_EFFECT_EMIT_D_H

#include "common.h"
#include "particle.h"
#include "actor.h"

extern void item_w44_c_copy_block64(void *src, void *dst);
extern Spell *effect_w29_b_spawn_spell(s32 effect_id, f32 *pos, f32 *rot, s32 param_a, s32 param_b);
#endif
