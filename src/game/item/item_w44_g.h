/* Item / effect timer and orb slot initialization helpers. */
#ifndef ER_ITEM_ITEM_W44_G_H
#define ER_ITEM_ITEM_W44_G_H

#include "common.h"
#include "particle.h"

typedef struct {
    u8 byte_0; /* 0x00 */
} ItemW44GParticleByte;

typedef struct {
    u8 pad_00[2]; /* 0x00 */
    u8 active; /* 0x02 */
    u8 flags; /* 0x03 */
    u8 pad_04[8]; /* 0x04 */
    u32 timer; /* 0x0C */
    f32 pos[4]; /* 0x10 */
    u8 pad_20[0x30]; /* 0x20 */
    s32 duration; /* 0x50 */
    s32 spell_id; /* 0x54 */
} ItemW44GEffect;

extern ParticleParams effect_particle_params;

void item_w44_g_enable_effect_timer(ItemW44GEffect *effect);
void item_w44_g_reset_effect_timer(ItemW44GEffect *effect);
void item_w44_g_disable_effect_timer(ItemW44GEffect *effect);
void item_w44_g_init_orb_slot(ItemW44GEffect *effect);
#endif
