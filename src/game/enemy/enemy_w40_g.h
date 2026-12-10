/* Wyvern wing phase aiming and tail aim helpers (0x00157018 - 0x001570F4, 0x00157258 - 0x001573CB). */
#ifndef ER_ENEMY_ENEMY_W40_G_H
#define ER_ENEMY_ENEMY_W40_G_H

#include "common.h"
#include "actor.h"

extern void func_0012DF90(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        f32 *limits, f32 rate, f32 pitch_offset);

extern f32 D_00330340[4];
extern f32 D_00330350[4];
extern f32 D_0035C0E8;
extern f32 D_0035C100;
extern f32 D_0035C104;
#endif
