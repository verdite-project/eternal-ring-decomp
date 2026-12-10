/* Entity wing-boss action states, movement, jump attacks, and callbacks. */
#ifndef ER_ENTITY_ENTITY_ACT_F_H
#define ER_ENTITY_ENTITY_ACT_F_H

#include "common.h"
#include "actor.h"
#include "game/entity.h"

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

extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
s32 entity_act_f_jump_arc(ActorCtrl *ctrl, ModelInstance *actor, EntityActFAttackParam *param);
#endif
