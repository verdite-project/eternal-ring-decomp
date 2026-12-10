/* Spell flare end and camera flash effect helpers. */
#ifndef ER_EFFECT_EFFECT_W35_G_H
#define ER_EFFECT_EFFECT_W35_G_H

#include "common.h"
#include "sdk/libvu0.h"
#include "particle.h"

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    u32 timer; /* 0x04 */
    u8 pad_08[0x58]; /* 0x08 */
    f32 rot[4]; /* 0x60 */
    u8 pad_70[0x08]; /* 0x70 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW35GSpell;

extern f32 sin_cos_table[];
extern Camera game_camera;
extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;

extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
void effect_w35_g_flare_end(EffectW35GSpell *spell);
void effect_w35_g_camera_flash_init(EffectW35GSpell *spell);
void effect_w35_g_flash_end(EffectW35GSpell *spell);
#endif
