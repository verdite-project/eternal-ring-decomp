/* Player spell floor snap, camera attenuation, and target aura helpers. */
#ifndef ER_PLAYER_PLAYER_W33_D_H
#define ER_PLAYER_PLAYER_W33_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;

s32 player_w33_d_snap_target_to_floor(Spell *spell);
#endif
