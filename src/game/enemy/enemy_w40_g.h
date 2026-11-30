/* Wyvern wing phase aiming and tail aim helpers (0x00157018 - 0x001570F4, 0x00157258 - 0x001573CB). */
#ifndef ER_ENEMY_ENEMY_W40_G_H
#define ER_ENEMY_ENEMY_W40_G_H

#include "common.h"

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min;   /* 0x08 */
    f32 yaw_max;   /* 0x0C */
} EnemyW40GAimLimits;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} EnemyW40GActor;

typedef struct {
    u8 pad_00[0x0E];  /* 0x000 */
    s8 phase;         /* 0x00E */
    u8 pad_0F[0x19];  /* 0x00F */
    s32 phase_timer;  /* 0x028 */
    u8 pad_2C[0x18];  /* 0x02C */
    f32 speed_scale;  /* 0x044 */
    f32 aim_yaw_rate; /* 0x048 */
    u8 pad_4C[0xE4];  /* 0x04C */
    f32 *target_pos;  /* 0x130 */
} EnemyW40GCtrl;

extern void Vector_Copy(f32 *dst, f32 *src);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern f32 cosf(f32 angle);
extern f32 sinf(f32 angle);

extern void entity_aim_bone_clamped_deg(EnemyW40GActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
                                        EnemyW40GAimLimits *limits, f32 rate);
extern void entity_w31_a_update_actor_matrices(EnemyW40GActor *actor);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
extern void func_0012DF90(EnemyW40GActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
                          EnemyW40GAimLimits *limits, f32 rate, f32 pitch_offset);
extern void enemy_wyvern_aim_wing(EnemyW40GCtrl *ctrl, s32 bone_idx, f32 offset_y, f32 scale);

extern EnemyW40GAimLimits D_00330340;
extern EnemyW40GAimLimits D_00330350;
extern f32 D_00359C2C;
extern f32 D_00359C30;
extern f32 D_0035C0E8;
extern f32 D_0035C100;
extern f32 D_0035C104;

void enemy_w40_g_update_wing_aim(EnemyW40GCtrl *ctrl);
void enemy_w40_g_update_tail_aim(EnemyW40GCtrl *ctrl, EnemyW40GActor *actor);

#endif
