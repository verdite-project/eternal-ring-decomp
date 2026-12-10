/* Effect camera flash, target search, actor hit masks, and target tracking helpers. */
#ifndef ER_EFFECT_EFFECT_W33_C_H
#define ER_EFFECT_EFFECT_W33_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "math/vu0.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x14]; /* 0x00 */
    f32 range; /* 0x14 */
} EffectW33CSpellMeta;

typedef struct {
    u16 active; /* 0x00 */
    u16 spell_id; /* 0x02 */
    u32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    u32 flags; /* 0x0C */
    u32 max_timer; /* 0x10 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    u8 pad_1C[0x04]; /* 0x1C */
    ActorCtrl *target; /* 0x20 */
    u8 pad_24[0x2C]; /* 0x24 */
    f32 pos[4]; /* 0x50 */
    f32 rot[4]; /* 0x60 */
    s32 kind; /* 0x70 */
    EffectW33CSpellMeta *meta; /* 0x74 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x07]; /* 0x79 */
    u8 hit_bits[0x20]; /* 0x80 */
} __attribute__((aligned(8))) EffectW33CSpell;

extern f32 sin_cos_table[];
extern Camera game_camera;
extern f32 player_eye_height_offset[];
extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern f32 effect_camera_spawn_pos[4];
extern const Vec4 D_00355A50;

extern ActorCtrl *func_00111348(f32 *pos, f32 *out_pos, f32 range);
void effect_w33_c_find_spell_target(EffectW33CSpell *spell);
s32 effect_w33_c_is_actor_hit(EffectW33CSpell *spell, ActorCtrl *actor_slot);
void effect_w33_c_mark_actor_hit(EffectW33CSpell *spell, ActorCtrl *actor_slot);
u64 effect_w33_c_is_player_hit(EffectW33CSpell *spell);
void effect_w33_c_mark_player_hit(EffectW33CSpell *spell);
s32 effect_w33_c_follow_target_center(EffectW33CSpell *spell);
#endif
