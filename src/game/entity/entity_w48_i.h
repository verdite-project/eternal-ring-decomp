/* Entity debug mode initialization and player combat alert blend/push handlers. */
#ifndef ER_ENTITY_ENTITY_W48_I_H
#define ER_ENTITY_ENTITY_W48_I_H

#include "common.h"
#include "actor.h"

typedef void (*EntityW48IUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern u8 player_combat_flag[];

extern s32 entity_act_c_blend_channels(
        void *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_e_debug_enter_menu(ActorCtrl *ctrl, void *hit);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
#endif
