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

extern Spell *menu_spell_find_matching_slot(Spell *spell);
extern void effect_w33_c_find_spell_target(void);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);
extern void ring_cast_c_calc_front_pos(Spell *spell, f32 *out_pos);
extern void ring_cast_c_spawn_charge_orb(Spell *spell, f32 scale);
extern void func_001A6140(Spell *spell);
extern void ring_w50_i_spawn_cast_flash(Spell *spell);
extern s32 ring_cast_c_snap_target_floor(Spell *spell, f32 dist);
extern void ring_w50_g_update_orbit_pos(Spell *spell, s32 timer);
void ring_spell_snare_hide_target(Spell *spell);
void ring_spell_snare_release_target(Spell *spell);
void ring_spell_snare_init(Spell *spell);
void ring_spell_snare_update(Spell *spell);
void ring_spell_snare_charge(Spell *spell);
void ring_spell_snare_lock(Spell *spell);
void ring_spell_snare_fade(Spell *spell);
void ring_spell_snare_hide_actor(Spell *spell);
void ring_spell_snare_show_actor(Spell *spell);
void ring_spell_cure_init(Spell *spell);
void ring_spell_barrier_init(Spell *spell);
void ring_spell_missile_update(Spell *spell);
void ring_spell_beam_init(Spell *spell);
void ring_spell_beam_update(Spell *spell);
void ring_spell_beam_sustain(Spell *spell);
#endif
