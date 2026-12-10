/* Player target-tracking spell burst and direction helpers. */
#ifndef ER_PLAYER_PLAYER_W37_F_H
#define ER_PLAYER_PLAYER_W37_F_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355DE0;

extern void player_w35_b_emit_scatter_spark(Spell *spell);
void player_w37_f_burst_update(Spell *spell);
s32 player_w37_f_calc_target_dir(Spell *spell);
#endif
