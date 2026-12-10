/* Spell projectile targeting, damage-target setup, and slot lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W29_B_H
#define ER_EFFECT_EFFECT_W29_B_H

#include "common.h"
#include "actor.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} EffectW29BSplitWord;

typedef struct {
    u8 pad_00[0x190]; /* 0x000 */
    s16 resist_table[42]; /* 0x190 */
    u16 guard_rate; /* 0x1E4 */
} EffectW29BActorMeta;

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20]; /* 0x252 */
} EffectW29BPlayerStats;

typedef struct {
    f32 *pos; /* 0x00 */
    s16 *resist_table; /* 0x04 */
    u16 guard_rate; /* 0x08 */
    u8 pad_0A[0x02]; /* 0x0A */
    void *extra_data; /* 0x0C */
} EffectW29BDamageTarget;

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    f32 speed; /* 0x18 */
} EffectW29BSpellMeta;

typedef struct {
    u16 active; /* 0x00 */
    u16 spell_id; /* 0x02 */
    u32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    EffectW29BSplitWord flags; /* 0x0C */
    u32 max_timer; /* 0x10 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    u8 pad_1C[0x04]; /* 0x1C */
    ActorCtrl *target; /* 0x20 */
    u8 pad_24[0x0C]; /* 0x24 */
    f32 move_speed; /* 0x30 */
    u8 pad_34[0x1C]; /* 0x34 */
    f32 pos[4]; /* 0x50 */
    f32 rot[4]; /* 0x60 */
    s32 kind; /* 0x70 */
    EffectW29BSpellMeta *meta; /* 0x74 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x02]; /* 0x79 */
    s8 target_index; /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} EffectW29BSpell;

typedef void (*EffectW29BSpellFunc)(EffectW29BSpell *spell);

extern f32 D_001FF470[];
extern EffectW29BPlayerStats D_001FF8B0;
extern EffectW29BSpellFunc D_0034BB30[];
extern f32 effect_camera_spawn_pos[4];
extern EffectW29BSpellFunc D_0034C0E0[];
extern ActorCtrl *D_0034C320[];
extern s32 D_0035C370;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void effect_w45_a_offset_pos_by_rot(EffectW29BSpell *spell, f32 radius);
extern EffectW29BSpell *func_0017D0B8(s32 *out_slot_id);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(EffectW29BSpell *spell);
extern void menu_spell_bind_owner(EffectW29BSpell *spell);
s32 effect_w29_b_copy_target_pos(EffectW29BSpell *spell);
s32 effect_w29_b_copy_target_xz(EffectW29BSpell *spell);
s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
void effect_w29_b_init_actor_target(
        f32 *pos, EffectW29BDamageTarget *target, ActorCtrl *actor_slot);
void effect_w29_b_init_player_target(f32 *pos, EffectW29BDamageTarget *target);
void effect_w29_b_max_actor_mark(ActorCtrl *actor_slot, s32 value);
void effect_w29_b_max_actor_rank(ActorCtrl *actor_slot, s32 value);
f32 effect_w29_b_get_actor_resist(ActorCtrl *actor_slot, s32 index);
s32 effect_w29_b_get_target_bounds(
        EffectW29BSpell *spell, f32 *out_radius, f32 *out_half_height, f32 scale);
f32 effect_w29_b_calc_launch_pitch(EffectW29BSpell *spell);
void effect_w29_b_set_spell_faction(EffectW29BSpell *spell, s32 faction);
EffectW29BSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
void effect_w29_b_dispatch_init(EffectW29BSpell *spell);
void effect_w29_b_spell_0_init(EffectW29BSpell *spell);
void effect_w29_b_spell_0_update(EffectW29BSpell *spell);
#endif
