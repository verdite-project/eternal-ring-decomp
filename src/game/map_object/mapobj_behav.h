/* Aerial flyer and drake map object AI behaviors, aiming, and movement helpers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_BEHAV_H
#define ER_MAP_OBJECT_MAPOBJ_BEHAV_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*MapObjBehavUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);

typedef struct {
    f32 vel[4]; /* 0x00 */
    f32 rise_accel; /* 0x10 */
    u8 rise_anim; /* 0x14 */
    u8 fall_anim; /* 0x15 */
    u8 pad_16[2]; /* 0x16 */
    f32 dist_xz; /* 0x18 */
} MapObjBehavMoveCfg;

void mapobj_flyer_land_or_recover(ActorCtrl *ctrl);
void mapobj_flyer_swoop_attack(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_flyer_roost_attack(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_flyer_spawn_proj(ActorCtrl *ctrl);
s32 mapobj_flyer_steer_to_goal(ActorCtrl *ctrl, s32 check_anim);
s32 mapobj_flyer_check_aggro(ActorCtrl *ctrl);
s32 mapobj_flyer_check_slot_aggro(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_flyer_on_hit(ActorCtrl *ctrl);
void mapobj_flyer_on_die(ActorCtrl *ctrl);
s32 mapobj_flyer_is_idle_state(ActorCtrl *ctrl);
s32 mapobj_flyer_get_alert_level(ActorCtrl *ctrl);
s32 mapobj_flyer_play_anim_a(ActorCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
s32 mapobj_flyer_play_anim_b(ActorCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
void mapobj_flyer_set_goal_pos(ActorCtrl *ctrl, f32 pos_x, f32 pos_y, f32 pos_z);
void mapobj_flyer_set_orbit_goal(ActorCtrl *ctrl, f32 angle, f32 height, f32 radius);
void mapobj_flyer_start_death(ActorCtrl *ctrl);
s32 mapobj_flyer_get_variant_idx(ActorCtrl *ctrl);
void mapobj_drake_enter_init(ActorCtrl *ctrl);
void mapobj_drake_init(ActorCtrl *ctrl, void *init_arg);
void mapobj_drake_idle(ActorCtrl *ctrl, ModelInstance *actor);
void mapobj_drake_set_aim_target(ActorCtrl *ctrl, f32 y_offset);
void mapobj_drake_emit_breath(ActorCtrl *ctrl, ModelInstance *actor);
s32 mapobj_leap_move_step(ActorCtrl *ctrl, ModelInstance *actor, MapObjBehavMoveCfg *move_cfg);

extern u8 D_0032FFF0[];
extern f32 D_0035BED4;
extern f32 D_0035BED8;
extern f32 D_0035BEDC;
extern f32 D_0035BEE0;
extern f32 D_0035BEE4;
extern sceVu0FMATRIX identity_matrix;
extern f32 D_0035BECC;
extern f32 D_0035BF0C;
extern f32 D_0035BF14;
extern f32 D_0035BF18;

f32 func_0014F550(ActorCtrl *ctrl, s32 check_anim);
#endif
