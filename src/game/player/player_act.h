/* Player spell projectile AI, rotation, orb, burst, storm, and state dispatch helpers. */
#ifndef ER_PLAYER_PLAYER_ACT_H
#define ER_PLAYER_PLAYER_ACT_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "game/math.h"
#include "actor.h"

void player_spell_track_update(Spell *spell);
void player_spell_orb_init(Spell *spell);
void player_spell_orb_update(Spell *spell);
void player_spell_burst_init(Spell *spell);
void player_spell_storm_init(Spell *spell);
void player_spell_storm_update(Spell *spell);
void player_spell_fade_color_a(Spell *spell);
void player_spell_barrage_update(Spell *spell);
void player_spell_fade_color_b(Spell *spell);
void player_spell_homing_update(Spell *spell);

extern f32 sin_cos_table[];
extern sceVu0FMATRIX D_001FF180;

void func_0019F440(Spell *spell);
Spell *func_001934E0(Spell *self, s32 team);
void func_0019FD10(Spell *spell);
#endif
