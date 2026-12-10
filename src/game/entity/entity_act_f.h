/* Entity wing-boss action states, movement, jump attacks, and callbacks. */
#ifndef ER_ENTITY_ENTITY_ACT_F_H
#define ER_ENTITY_ENTITY_ACT_F_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 offset[4]; /* 0x00 */
    f32 vel_y; /* 0x10 */
    u8 anim_rise; /* 0x14 */
    u8 anim_end; /* 0x15 */
    u16 pad_16; /* 0x16 */
    f32 dist; /* 0x18 */
} EntityActFAttackParam;

extern f32 D_0035B9DC;
extern f32 D_0035B9E0;
extern f32 D_0035B9E4;
extern f32 D_0035B9E8;
extern f32 D_0035B9EC;
extern EntityActFAttackParam D_0032FCF0;
extern f32 D_0032FD08[];
extern u8 player_combat_flag[];

extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern s32 entity_motion_op_b6b0(ActorCtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: caller passes target pos and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w31_d_pick_step_handler(
        ActorCtrl *ctrl, s32 weight, void *handler_a, void *handler_b);
extern void *entity_w31_d_get_step_handler(ActorCtrl *ctrl);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w42_h_select_band_action(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_00133458(ActorCtrl *ctrl, ModelInstance *actor);
s32 entity_act_f_jump_arc(ActorCtrl *ctrl, ModelInstance *actor, EntityActFAttackParam *param);
#endif
