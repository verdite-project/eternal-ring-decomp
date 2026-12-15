/* Orb slot effect update (0x0015F880 - 0x0015F953). */
#include "common.h"
#include "effect/effect_emit_c.h"
#include "game/effect.h"
#include "game/math.h"

void effect_emit_c_orb_slot_update(EffectEmitCEffect *effect) {
    u32 phase;

    D_00330938[effect->duration](effect);
    Vector_Copy(effect->pos, forge_orb_storage[effect->hold_len].pos);
    phase = (game_frame_counter + (effect->hold_len * 0x14)) % 120U;
    effect->rot[2] = (((f32)phase / 120.0f) * TWO_PI) + (-PI);
}
