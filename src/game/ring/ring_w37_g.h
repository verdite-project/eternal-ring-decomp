/* Ring spell floor ripple particle emitter. */
#ifndef ER_RING_RING_W37_G_H
#define ER_RING_RING_W37_G_H

#include "common.h"
#include "sdk/libvu0.h"
#include "math/vu0.h"
#include "particle.h"

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 pos[4]; /* 0x50 */
} __attribute__((aligned(8))) RingW37GSpell;

extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;

extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *rot, void *scale, void *color);
extern void effect_w46_e_scale_vectors_by_life(
        RingW37GSpell *spell, f32 *scale, f32 *color, f32 floor_y);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
void ring_w37_g_spawn_floor_ripple(RingW37GSpell *spell);
#endif
