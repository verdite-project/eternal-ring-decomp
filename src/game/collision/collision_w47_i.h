/* Boss entity initialization and part idle behavior (0x0013C510 - 0x0013C657, 0x0013D688 - 0x0013D7A3). */
#ifndef ER_COLLISION_COLLISION_W47_I_H
#define ER_COLLISION_COLLISION_W47_I_H

#include "common.h"
#include "actor.h"

typedef struct CollisionW47ICtrl CollisionW47ICtrl;

struct CollisionW47ICtrl {
    ModelInstance *actor; /* 0x000 */
    u8 pad_04[0x08]; /* 0x004 */
    s8 attack_active; /* 0x00C */
    u8 pad_0D[0x03]; /* 0x00D */
    s32 state_timer; /* 0x010 */
    u8 pad_14[0x56]; /* 0x014 */
    u16 group_flags; /* 0x06A */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad_70[0x10]; /* 0x070 */
    f32 anchor_buf[4]; /* 0x080 */
    u8 pad_90[0x30]; /* 0x090 */
    void *on_update; /* 0x0C0 */
    void *on_hit_a; /* 0x0C4 */
    void *on_hit_b; /* 0x0C8 */
    void *on_die; /* 0x0CC */
    void *on_default_mode; /* 0x0D0 */
    void *on_check_guard; /* 0x0D4 */
    void *on_alert; /* 0x0D8 */
    u8 pad_DC[0x08]; /* 0x0DC */
    f32 sight_range; /* 0x0E4 */
    CollisionW47ICtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x0C]; /* 0x0EC */
    void *on_damage; /* 0x0F8 */
    u8 pad_FC[0x40]; /* 0x0FC */
    f32 aim_yaw_limit; /* 0x13C */
};

void collision_w47_i_boss_init(CollisionW47ICtrl *ctrl);
void collision_w47_i_part_idle(CollisionW47ICtrl *ctrl);
void func_0013CE28(CollisionW47ICtrl *ctrl, ModelInstance *actor);
s32 func_0013D838(CollisionW47ICtrl *ctrl);
#endif
