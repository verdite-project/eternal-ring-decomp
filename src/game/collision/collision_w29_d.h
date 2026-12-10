/* Boss entity collision and AI behavior helpers (0x0013C9A8 - 0x0013CE27, 0x0013D068 - 0x0013D087). */
#ifndef ER_COLLISION_COLLISION_W29_D_H
#define ER_COLLISION_COLLISION_W29_D_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 target_pos[4]; /* 0x00 */
    f32 origin_pos[4]; /* 0x10 */
} CollisionW29DHitSpan;

typedef struct {
    ModelInstance *actor; /* 0x00 */
    u8 pad_04[0x08]; /* 0x04 */
    s8 attack_active; /* 0x0C */
    s8 sub_mode; /* 0x0D */
    u8 pad_0E; /* 0x0E */
    s8 track_flag; /* 0x0F */
    s32 state_timer; /* 0x10 */
    u8 pad_14[0x18]; /* 0x14 */
    s32 sub_timer; /* 0x2C */
    u8 pad_30[0x3C]; /* 0x30 */
    s16 step_timer; /* 0x6C */
    s16 step_state; /* 0x6E */
} CollisionW29DCtrl;

void collision_w29_d_boss_patrol(CollisionW29DCtrl *ctrl);
void collision_w29_d_boss_attack(CollisionW29DCtrl *ctrl);
void collision_w29_d_boss_attack_recover(CollisionW29DCtrl *ctrl);
void collision_w29_d_update(CollisionW29DCtrl *ctrl, ModelInstance *actor);
s32 collision_w29_d_on_sight(CollisionW29DCtrl *ctrl);
void collision_w29_d_on_alert(CollisionW29DCtrl *ctrl);
s32 collision_w29_d_check_guard(
        CollisionW29DCtrl *ctrl, ModelInstance *actor, CollisionW29DHitSpan *hit_span);
void collision_w29_d_on_hit(CollisionW29DCtrl *ctrl, ModelInstance *actor);
void collision_w29_d_on_damage(CollisionW29DCtrl *ctrl);
void collision_w29_d_sub_step_1(CollisionW29DCtrl *ctrl, ModelInstance *actor);
void func_0013CF78(CollisionW29DCtrl *ctrl, ModelInstance *actor);
void func_0013D088(CollisionW29DCtrl *ctrl, ModelInstance *actor);
#endif
