/* Bone and spell collision queries against player and actor bounds. */
#ifndef ER_CORE_CORE_W33_I_H
#define ER_CORE_CORE_W33_I_H

#include "common.h"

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

typedef struct {
    u8 pad_00[0x02]; /* 0x00 */
    u8 shape_a; /* 0x02 */
    u8 shape_b; /* 0x03 */
    f32 radius_a; /* 0x04 */
    f32 height_a; /* 0x08 */
    f32 radius_b; /* 0x0C */
    f32 height_b; /* 0x10 */
} CoreW33ISpellMeta;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 pos[4]; /* 0x50 */
    u8 pad_60[0x14]; /* 0x60 */
    CoreW33ISpellMeta *meta; /* 0x74 */
} CoreW33ISpell;

extern Camera game_camera;
extern f32 player_eye_height_offset[];

extern void func_00113ED8(s32 actor_ptr, s32 bone_id, f32 *out_pos, s32 mode);
s32 core_w33_i_check_spell_actor_hit(CoreW33IActorSlot *slot, CoreW33ISpell *spell, s32 mode);
#endif
