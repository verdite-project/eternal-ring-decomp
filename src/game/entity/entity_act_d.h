/* Entity parent helpers, trig/angle utilities, mode setup, and hierarchy lookup. */
#ifndef ER_ENTITY_ENTITY_ACT_D_H
#define ER_ENTITY_ENTITY_ACT_D_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x19E]; /* 0x000 */
    s16 max_frame; /* 0x19E */
} EntityActDAnimData;

u16 entity_act_d_get_parent_id(ActorCtrl *ctrl);
s32 entity_act_d_has_parent_id(ActorCtrl *ctrl, s32 target_id);
void entity_act_d_set_mode(ActorCtrl *ctrl, u8 mode);
s32 entity_act_d_is_past_anim_end(ActorCtrl *ctrl, s16 frame);
ActorCtrl *entity_act_d_find_first_child(ActorCtrl *parent, ActorCtrl *ctrls, s32 count);
#endif
