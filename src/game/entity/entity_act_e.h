/* Entity target initialization and debug sound/transform/menu helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_E_H
#define ER_ENTITY_ENTITY_ACT_E_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x0A]; /* 0x00 */
    u8 motion_id; /* 0x0A */
} EntityActEActorData;

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 flags; /* 0x0C */
} EntityActEHitInfo;

typedef struct {
    s32 field_id; /* 0x00 */
    s32 *target; /* 0x04 */
    s32 step; /* 0x08 */
    s32 min_val; /* 0x0C */
    s32 max_val; /* 0x10 */
} EntityActESoundField;

typedef struct {
    u8 pad_00[4]; /* 0x00 */
    f32 *target; /* 0x04 */
    f32 step; /* 0x08 */
    f32 min_val; /* 0x0C */
    f32 max_val; /* 0x10 */
} EntityActETuneField;

extern f32 game_camera[];
extern f32 player_tilt_angle[];
extern EntityActESoundField D_0032FB98[];
extern EntityActETuneField entity_tuner_fields[];
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern s32 D_0035B9B8;
extern s32 D_0035B9BC;
extern s32 D_0035B9C0;
extern s32 D_0035B9C4;
extern f32 D_0035C490;
extern f32 D_0035C494;
extern f32 D_0035C498;

extern void debug_tune_f32_default(EntityActETuneField *entries, s32 count);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void func_00131930(ActorCtrl *ctrl, ModelInstance *actor, u16 entity_id);
extern void func_00132278(ActorCtrl *ctrl);
extern void func_001325E8(ActorCtrl *ctrl, ModelInstance *actor);
extern s32 func_00132938(ActorCtrl *ctrl);
extern void func_00132A08(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_e_init_targets(ActorCtrl *ctrl);
void entity_act_e_dispatch_actor_action(ActorCtrl *ctrl);
void entity_act_e_deactivate(ActorCtrl *ctrl);
void entity_act_e_init_health(ActorCtrl *ctrl);
void entity_act_e_debug_motion_stub(ActorCtrl *ctrl, ModelInstance *actor);
void entity_act_e_debug_sound_test(ActorCtrl *ctrl);
void entity_act_e_debug_transform_tuner(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_act_e_debug_enter_cam(ActorCtrl *ctrl);
s32 entity_act_e_debug_enter_menu(ActorCtrl *ctrl, EntityActEHitInfo *hit);
void entity_act_e_sync_entity_id(ActorCtrl *ctrl, ModelInstance *actor);
#endif
