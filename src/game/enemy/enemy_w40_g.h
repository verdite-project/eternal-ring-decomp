/* Wyvern wing phase aiming and tail aim helpers (0x00157018 - 0x001570F4, 0x00157258 - 0x001573CB). */
#ifndef ER_ENEMY_ENEMY_W40_G_H
#define ER_ENEMY_ENEMY_W40_G_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min; /* 0x08 */
    f32 yaw_max; /* 0x0C */
} EnemyW40GAimLimits;

extern void entity_aim_bone_clamped_deg(ModelInstance *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, EnemyW40GAimLimits *limits, f32 rate);
extern void func_0012DF90(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        EnemyW40GAimLimits *limits, f32 rate, f32 pitch_offset);
extern void enemy_wyvern_aim_wing(ActorCtrl *ctrl, s32 bone_idx, f32 offset_y, f32 scale);

extern EnemyW40GAimLimits D_00330340;
extern EnemyW40GAimLimits D_00330350;
extern f32 D_0035C0E8;
extern f32 D_0035C100;
extern f32 D_0035C104;

void enemy_w40_g_update_wing_aim(ActorCtrl *ctrl);
void enemy_w40_g_update_tail_aim(ActorCtrl *ctrl, ModelInstance *actor);
#endif
