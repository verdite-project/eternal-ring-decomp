/* Boss head bone aim update. */
#ifndef ER_COLLISION_COLLISION_W41_G_H
#define ER_COLLISION_COLLISION_W41_G_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0xE0]; /* 0x00 */
    Bone *bones; /* 0xE0 */
} CollisionW41GActor;

typedef struct {
    u8 pad_00[0x130]; /* 0x000 */
    f32 *target_pos; /* 0x130 */
} CollisionW41GCtrl;

void collision_w41_g_ease_bone_aim(CollisionW41GCtrl *ctrl, CollisionW41GActor *actor);

extern f32 D_00359534;
extern f32 D_00359538;
extern f32 D_0035953C;
extern f32 D_00359540;
#endif
