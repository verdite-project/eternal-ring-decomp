/* Player spell initialization helper (0x00199D48 - 0x00199E03). */
#ifndef ER_PLAYER_PLAYER_W39_C_H
#define ER_PLAYER_PLAYER_W39_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

extern const Vec4 effect_color_128_vec4;
extern const Vec4 player_spell_scale_vec4;

extern Spell *menu_spell_find_matching_slot(Spell *spell);
extern s32 ring_cast_b_sync_target_pos(Spell *spell);
void player_w39_c_spell_init(Spell *spell);
#endif
