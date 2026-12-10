/* Wyvern boss AI/kinematics, wind zone controller, and enemy debug menu helpers. */
#ifndef ER_ENEMY_ENEMY_OPS_H
#define ER_ENEMY_ENEMY_OPS_H

#include "common.h"
#include "actor.h"

typedef void (*EnemyActionFn)(ActorCtrl *ctrl);

typedef struct {
    u8 pad00[8]; /* 0x00 */
    ActorCtrl *owner; /* 0x08 */
} EnemyHitInfo;

typedef struct EnemyDebugMenu EnemyDebugMenu;
typedef void (*EnemyDebugMenuFn)(EnemyDebugMenu *menu);
typedef void (*EnemyDebugRunFn)(
        EnemyDebugMenu *menu, ActorCtrl *ctrl, s32 user_data, ModelInstance *actor);

struct EnemyDebugMenu {
    EnemyDebugRunFn handler; /* 0x00 */
    s32 initialized; /* 0x04 */
    s32 counter; /* 0x08 */
    s32 selected; /* 0x0C */
};

s32 enemy_wyvern_check_hit_range(ActorCtrl *ctrl, f32 *target_pos);
s32 enemy_wyvern_on_hit(ActorCtrl *ctrl);
void enemy_wyvern_update_death(ActorCtrl *ctrl);
void enemy_wyvern_on_collide(ActorCtrl *ctrl, EnemyHitInfo *hit);
void enemy_wyvern_action_idle(ActorCtrl *ctrl);
void enemy_wyvern_action_hover(ActorCtrl *ctrl);
void enemy_wyvern_action_descend(ActorCtrl *ctrl);
void enemy_wyvern_action_recoil(ActorCtrl *ctrl);
void enemy_wyvern_aim_wing(ActorCtrl *ctrl, s32 bone_idx, f32 offset_y, f32 scale);
void enemy_wyvern_reset_swim(ActorCtrl *ctrl);
s32 enemy_wyvern_step_swim(ActorCtrl *ctrl, s32 unused, s32 sync_sub);
void enemy_wyvern_nop(void);
s32 enemy_wyvern_check_dead(ActorCtrl *ctrl);
void enemy_wyvern_set_action(ActorCtrl *ctrl, EnemyActionFn action_fn);
void wind_zone_setup(ActorCtrl *wind, ModelInstance *actor);
void wind_zone_think(ActorCtrl *wind, ModelInstance *actor);
void enemy_debug_menu_set_state(EnemyDebugMenu *menu, EnemyDebugMenuFn handler);

extern f32 D_0035C134;
extern u8 D_00330360[];
extern u8 D_00330370[];
extern f32 D_0035C128;
extern f32 game_camera[];
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern f32 D_0035C138;
extern EnemyDebugMenu enemy_debug_menu;

void func_001577C0(ActorCtrl *wind);
#endif
