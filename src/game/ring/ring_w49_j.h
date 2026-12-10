/* Ring spell bound-target initialization and triple ring emitter. */
#ifndef ER_RING_RING_W49_J_H
#define ER_RING_RING_W49_J_H

#include "common.h"
#include "sdk/libvu0.h"
#include "math/vu0.h"
#include "particle.h"

typedef struct {
    u16 active; /* 0x00 */
    u16 pad_02; /* 0x02 */
    u32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    u32 flags; /* 0x0C */
    s32 max_timer; /* 0x10 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    s32 phase_timer; /* 0x1C */
    u8 pad_20[0x30]; /* 0x20 */
    f32 pos[4]; /* 0x50 */
    f32 rot[4]; /* 0x60 */
    s32 kind; /* 0x70 */
    s32 damage; /* 0x74 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) RingW49JSpell;

extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern const Vec4 D_00356020;
extern const Vec4 D_00356030;

extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w45_a_offset_pos_by_rot(RingW49JSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(RingW49JSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
void ring_w49_j_init_bound_spell(RingW49JSpell *spell);
void ring_w49_j_emit_triple_ring(RingW49JSpell *spell);
#endif
