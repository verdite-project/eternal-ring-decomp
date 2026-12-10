/* Ring spell state dispatchers, particle effects, and target helpers. */
#ifndef ER_RING_RING_SPELL_H
#define ER_RING_RING_SPELL_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u32 pad_0 : 20;
    u32 flag_20 : 1;
} RingParticleFlags;

typedef void (*RingSpellStateFunc)(Spell *spell);

extern s32 D_001FF52C[];
extern RingSpellStateFunc D_0034C290[];
extern RingSpellStateFunc D_0034C2A0[];
extern RingSpellStateFunc D_0034C2B0[];
extern const Vec4 effect_color_128_vec4;
extern const Vec4 player_spell_scale_vec4;
extern const Vec4 D_00355F00;

extern void effect_w33_c_find_spell_target(void);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
#endif
