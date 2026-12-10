#ifndef ER_GAME_MAP_OBJECT_H
#define ER_GAME_MAP_OBJECT_H

#include "common.h"
#include "actor.h"

void mapobj_act_a_noop(void);
void mapobj_act_b_noop_a(void);
void mapobj_act_b_noop_b(void);
void mapobj_flyer_tilt_wings(ModelInstance *actor, f32 pitch_angle);
s32 mapobj_behav_get_default_mode(void);
void mapobj_nop_action(void);
s32 mapobj_toggle_attack_anim(s32 anim_id);
s32 mapobj_winged_toggle_shot_anim(s32 anim_id);
void mapobj_winged_update_wings(ModelInstance *actor, f32 tilt);
void mapobj_winged_nop(void);
void func_0014F7F8(void);
#endif
