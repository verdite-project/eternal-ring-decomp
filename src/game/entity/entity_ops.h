/* Entity motion, SFX, voice, and debug parameter tuning helpers. */
#ifndef ER_ENTITY_ENTITY_OPS_H
#define ER_ENTITY_ENTITY_OPS_H

#include "common.h"
#include "actor.h"
#include "game/debug.h"

void debug_tune_f32_default(DebugTuneF32 *entries, s32 count);
void func_0012EEB0(f32 *out);
s32 func_0012C208(ActorCtrl *slot, s32 mode);

extern char D_0035B9A0[];
#endif
