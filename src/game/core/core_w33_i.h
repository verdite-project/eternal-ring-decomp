/* Bone and spell collision queries against player and actor bounds. */
#ifndef ER_CORE_CORE_W33_I_H
#define ER_CORE_CORE_W33_I_H

#include "common.h"
#include "actor.h"

#define CORE_W33_I_SPR_BASE 0x70000000
#define CORE_W33_I_COLLISION ((CoreW33ICollisionResult *)CORE_W33_I_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit; /* 0x10 */
    f32 distance; /* 0x14 */
} CoreW33ICollisionResult;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    u8 pad_A0[0x74]; /* 0x0A0 */
    f32 radius; /* 0x114 */
    f32 height; /* 0x118 */
} CoreW33IActor;

typedef struct {
    CoreW33IActor *actor; /* 0x00 */
} CoreW33IActorSlot;

extern f32 player_eye_height_offset[];

s32 core_w33_i_check_spell_actor_hit(CoreW33IActorSlot *slot, Spell *spell, s32 mode);
#endif
