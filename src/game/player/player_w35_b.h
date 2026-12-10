/* Player scatter spark particle burst and target-snap positioning helpers. */
#ifndef ER_PLAYER_PLAYER_W35_B_H
#define ER_PLAYER_PLAYER_W35_B_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355D80;

void player_w35_b_emit_scatter_spark(Spell *spell);
s32 player_w35_b_snap_to_target(Spell *spell);
#endif
