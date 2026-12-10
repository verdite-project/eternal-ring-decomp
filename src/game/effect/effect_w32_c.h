/* Bolt and lightning spell lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W32_C_H
#define ER_EFFECT_EFFECT_W32_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "actor.h"

typedef void (*EffectW32CStateFunc)(Spell *spell);

extern EffectW32CStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern EffectW32CStateFunc D_0034C1B8[];
extern u32 game_frame_counter;

extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
extern s32 func_0017C738(Spell *spell, s32 param, f32 scale);
extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern void func_0019E590(Spell *spell);
void effect_w32_c_bolt_spell_init(Spell *spell);
void effect_w32_c_bolt_spell_update(Spell *spell);
void effect_w32_c_lightning_clear(Spell *spell);
void effect_w32_c_lightning_update(Spell *spell);
#endif
