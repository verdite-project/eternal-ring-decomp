/* Ring spell launch velocity, particle timer copy, beam state machine, and floor-snap helpers. */
#ifndef ER_RING_RING_W33_A_H
#define ER_RING_RING_W33_A_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef void (*RingW33AStateFunc)(Spell *spell);

extern RingW33AStateFunc D_0034C788[];
extern const Vec4 D_00356020;
extern const Vec4 D_00356030;
extern ModelInstance *stage_actor_model_slots;

extern void item_w44_c_copy_block64(void *src, void *dst);
extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern void func_001AF870(Spell *spell, f32 *pos, f32 *rot);
extern f32 effect_w29_b_calc_launch_pitch(Spell *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void ui_menu_effect_aim_player_bones(Spell *spell);
void ring_w33_a_set_launch_vel(Spell *spell);
void ring_w33_a_copy_particle_timer(Spell *spell);
void ring_w33_a_init_beam_spell(Spell *spell);
void ring_w33_a_update_beam_spell(Spell *spell);
void ring_w33_a_beam_charge_update(Spell *spell);
void ring_w33_a_beam_fire_update(Spell *spell);
void ring_w33_a_init_floor_spell(Spell *spell);
#endif
