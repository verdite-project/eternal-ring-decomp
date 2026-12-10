/* Ring spell orbital positioning helper. */
#ifndef ER_RING_RING_W50_G_H
#define ER_RING_RING_W50_G_H

#include "common.h"
#include "game/math.h"
#include "actor.h"

extern f32 sin_cos_table[];
extern f32 game_camera_rot[];

void ring_w50_g_update_orbit_pos(Spell *spell, s32 step);
#endif
