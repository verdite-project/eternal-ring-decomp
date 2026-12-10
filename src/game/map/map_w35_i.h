/* Map zone C guardian death, animation channel, eye visibility, and beam helpers (0x00151200 - 0x0015132C, 0x00151640 - 0x0015166C, 0x001516E8 - 0x001517FC). */
#ifndef ER_MAP_MAP_W35_I_H
#define ER_MAP_MAP_W35_I_H

#include "common.h"
#include "actor.h"

void map_w35_i_guardian_die(ActorCtrl *ctrl, ModelInstance *actor);
s32 map_w35_i_set_anim_mode(ActorCtrl *ctrl, s8 anim_mode, s32 blend, f32 blend_speed);
s32 map_w35_i_set_track_mode(ActorCtrl *ctrl, s8 track_mode);
void map_w35_i_set_eye_visible(ActorCtrl *ctrl, s32 visible);
s32 map_w35_i_is_eye_visible(ActorCtrl *ctrl);
void map_w35_i_fire_beam(ActorCtrl *ctrl, s32 anim_id, u16 effect_id, s32 attack_idx);
#endif
