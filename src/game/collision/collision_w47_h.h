/* Flying enemy attack, fall, and part-check behaviors (0x0013E410 - 0x0013E8C7). */
#ifndef ER_COLLISION_COLLISION_W47_H_H
#define ER_COLLISION_COLLISION_W47_H_H

#include "common.h"
#include "actor.h"

#define COLLISION_W47_H_SPR_BASE 0x70000000
#define COLLISION_W47_H_COLLISION ((CollisionW47HCollisionResult *)COLLISION_W47_H_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit; /* 0x10 */
    f32 distance; /* 0x14 */
} CollisionW47HCollisionResult;

typedef struct {
    u8 pad_00[0xDC]; /* 0x000 */
    f32 radius; /* 0x0DC */
    f32 height; /* 0x0E0 */
    u8 pad_E4[0x08]; /* 0x0E4 */
    f32 eye_height; /* 0x0EC */
} CollisionW47HRenderWork;

void collision_w47_h_flyer_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w47_h_fall_and_deactivate(ActorCtrl *ctrl, ModelInstance *actor);
s32 collision_w47_h_all_parts_clear(ActorCtrl *ctrl);

extern CollisionW47HRenderWork player_render_work;
extern f32 D_0035BB24;
extern f32 D_0035BB28;
extern f32 D_0035BB2C;
#endif
