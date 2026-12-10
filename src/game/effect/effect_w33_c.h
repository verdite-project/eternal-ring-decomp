/* Effect camera flash, target search, actor hit masks, and target tracking helpers. */
#ifndef ER_EFFECT_EFFECT_W33_C_H
#define ER_EFFECT_EFFECT_W33_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

extern f32 sin_cos_table[];
extern f32 player_eye_height_offset[];
extern f32 effect_camera_spawn_pos[4];
extern const Vec4 D_00355A50;

void effect_w33_c_find_spell_target(Spell *spell);
s32 effect_w33_c_is_actor_hit(Spell *spell, ActorCtrl *actor_slot);
void effect_w33_c_mark_actor_hit(Spell *spell, ActorCtrl *actor_slot);
u64 effect_w33_c_is_player_hit(Spell *spell);
void effect_w33_c_mark_player_hit(Spell *spell);
s32 effect_w33_c_follow_target_center(Spell *spell);
#endif
