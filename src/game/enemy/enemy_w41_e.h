/* Wyvern boss close-range combo attack step handler (0x00156420 - 0x00156677). */
#ifndef ER_ENEMY_ENEMY_W41_E_H
#define ER_ENEMY_ENEMY_W41_E_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[4]; /* 0x000 */
} EnemyW41EActor;

extern void enemy_w30_a_wyvern_alert(ActorCtrl *ctrl);
// match: retail caller passes actor in $a0 to empty enemy_wyvern_nop stub
extern void enemy_wyvern_nop(EnemyW41EActor *actor);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(EnemyW41EActor *actor, s32 channel, s32 anim_id);
extern f32 entity_ctrl_abs_yaw_diff_to_target(ActorCtrl *ctrl);
extern f32 entity_ctrl_dist_xz_to_target(ActorCtrl *ctrl);
extern s32 entity_try_apply(ActorCtrl *ctrl, s32 mode);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 func_0012B540(EnemyW41EActor *actor, s32 channel, s32 anim_id, s32 loop);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);

extern f32 D_0035C118;
extern f32 D_0035C11C;
extern f32 D_0035C120;
extern f32 D_0035C124;

void enemy_w41_e_wyvern_combo_step(ActorCtrl *ctrl, EnemyW41EActor *actor);
#endif
