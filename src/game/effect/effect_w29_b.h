/* Spell projectile targeting, damage-target setup, and slot lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W29_B_H
#define ER_EFFECT_EFFECT_W29_B_H

#include "common.h"
#include "actor.h"
#include "game/libdev.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} EffectW29BSplitWord;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20]; /* 0x252 */
} EffectW29BPlayerStats;

typedef void (*EffectW29BSpellFunc)(Spell *spell);

extern f32 D_001FF470[];
extern EffectW29BPlayerStats D_001FF8B0;
extern EffectW29BSpellFunc D_0034BB30[];
extern f32 effect_camera_spawn_pos[4];
extern EffectW29BSpellFunc D_0034C0E0[];
extern ActorCtrl *D_0034C320[];
extern s32 D_0035C370;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void effect_w33_c_find_spell_target(void);
s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
void effect_w29_b_init_actor_target(
        ActorAttack *attack, DamageTarget *target, ActorCtrl *actor_slot);
void effect_w29_b_init_player_target(ActorAttack *attack, DamageTarget *target);
f32 effect_w29_b_calc_launch_pitch(Spell *spell);
#endif
