/* Wyvern takeoff/breath steps and enemy debug menu runner (0x00156B60 - 0x00156E03, 0x001575D8 - 0x001576C3, 0x00157B08 - 0x00157B4F). */
#ifndef ER_ENEMY_ENEMY_W46_D_H
#define ER_ENEMY_ENEMY_W46_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "actor.h"

typedef struct EnemyW46DDebugMenu EnemyW46DDebugMenu;
typedef s32 (*EnemyW46DDebugRunFn)(
        EnemyW46DDebugMenu *menu, ActorCtrl *ctrl, s32 user_data, ModelInstance *actor);

struct EnemyW46DDebugMenu {
    EnemyW46DDebugRunFn handler; /* 0x00 */
    s32 initialized; /* 0x04 */
    s32 counter; /* 0x08 */
    s32 selected; /* 0x0C */
};

extern void enemy_wyvern_set_action(ActorCtrl *ctrl, void *action_fn);
extern s32 entity_act_c_blend_channels(ActorCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer,
        s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern void entity_act_e_deactivate(ActorCtrl *ctrl);
extern void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern void *entity_w30_e_spawn_spell_dir(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir);
extern s32 func_0012FA18(ActorCtrl *ctrl, s32 mode, f32 scale);
extern void enemy_w40_g_update_wing_aim(ActorCtrl *ctrl);
extern void enemy_wyvern_action_hover(ActorCtrl *ctrl);

extern f32 D_0035C0E8;
extern f32 D_0035C0EC;
extern f32 D_0035C0F0;
extern f32 D_0035C0F4;
extern EnemyW46DDebugMenu enemy_debug_menu;

void enemy_w46_d_wyvern_takeoff_step(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w46_d_wyvern_action_takeoff(ActorCtrl *ctrl);
void enemy_w46_d_wyvern_spawn_breath(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_w46_d_debug_menu_run(ActorCtrl *ctrl);
#endif
