/* Enemy linked action callbacks and state helpers (0x00154B38 - 0x00155B9F). */
#ifndef ER_ENEMY_ENEMY_ACT_C_H
#define ER_ENEMY_ENEMY_ACT_C_H

#include "common.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern s32 enemy_w30_a_dispatch_by_band(ActorCtrl *ctrl, void *handler, s32 mode);

extern u8 D_00330330[];
extern f32 D_0035C0E4;
#endif
