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
extern f32 effect_w29_b_calc_launch_pitch(Spell *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
#endif
