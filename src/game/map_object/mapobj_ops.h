/* Map object / winged creature AI, wing kinematics, and animation state helpers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_OPS_H
#define ER_MAP_OBJECT_MAPOBJ_OPS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*MapObjActionFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*MapObjUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*MapObjHitFn)(ActorCtrl *ctrl);
typedef void (*MapObjDamageFn)(ActorCtrl *ctrl, s32 hit_info);

void mapobj_step_idle_motion(ActorCtrl *ctrl);
void mapobj_step_chase_motion(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_update_primary(ActorCtrl *ctrl, ModelInstance *actor);
s32 mapobj_register_callbacks(ActorCtrl *ctrl);
void mapobj_trigger_death_fx(ActorCtrl *ctrl);
void mapobj_spawn_bone17_fx(ActorCtrl *ctrl);
s32 mapobj_blend_idle_anim(ActorCtrl *ctrl, s32 timer);
void mapobj_aim_upper_bones(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_set_action(ActorCtrl *ctrl, MapObjActionFn action_fn);
void mapobj_set_action_if_changed(ActorCtrl *ctrl, MapObjActionFn action_fn);
void mapobj_winged_hover_rise(ActorCtrl *ctrl);
void mapobj_winged_retreat(ActorCtrl *ctrl);
void mapobj_winged_finish_step(ActorCtrl *ctrl);
void mapobj_winged_turn_and_fly(ActorCtrl *ctrl);
void mapobj_winged_spawn_bone14_fx(ActorCtrl *ctrl);
s32 mapobj_winged_blend_idle(ActorCtrl *ctrl, s32 timer);
void mapobj_winged_update(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_winged_aim_bones(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_winged_on_hit(ActorCtrl *ctrl);
void mapobj_winged_on_damage(ActorCtrl *ctrl, s32 hit_info);

extern f32 D_0035BE1C;
extern f32 D_0035BE20;
extern u8 D_0032FF90[];
extern u8 D_0032FFA0[];
extern f32 D_0035BE24;
extern f32 D_0035BE28;
extern f32 D_0035BE3C;
extern sceVu0FMATRIX identity_matrix;
extern u8 D_0032FFB0[];
extern u8 D_0032FFC0[];
extern u8 D_0032FFD0[];
extern f32 D_0035BE6C;
extern f32 D_0035BE70;
extern f32 D_0035BE74;
#endif
