/* Player scatter spark particle burst and target-snap positioning helpers. */
#ifndef ER_PLAYER_PLAYER_W35_B_H
#define ER_PLAYER_PLAYER_W35_B_H

#include "common.h"
#include "sdk/libvu0.h"
#include "math/vu0.h"
#include "particle.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4]; /* 0x90 */
} PlayerW35BActor;

typedef struct {
    PlayerW35BActor *actor; /* 0x00 */
    u8 pad_04[0x60]; /* 0x04 */
    s16 cur_hp; /* 0x64 */
} PlayerW35BTarget;

typedef struct {
    u8 pad_00[0x20]; /* 0x00 */
    PlayerW35BTarget *target; /* 0x20 */
    u8 pad_24[0x1C]; /* 0x24 */
    f32 offset[4]; /* 0x40 */
    f32 pos[4]; /* 0x50 */
} __attribute__((aligned(8))) PlayerW35BSpell;

extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355D80;

extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
void player_w35_b_emit_scatter_spark(PlayerW35BSpell *spell);
s32 player_w35_b_snap_to_target(PlayerW35BSpell *spell);
#endif
