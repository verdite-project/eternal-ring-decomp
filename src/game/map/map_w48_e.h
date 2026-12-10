/* Winged and flyer map entity strafe attack and evade behaviors. */
#ifndef ER_MAP_MAP_W48_E_H
#define ER_MAP_MAP_W48_E_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    void *owner; /* 0x08 */
    u8 pad_0C[0x44]; /* 0x0C */
    f32 pos[4]; /* 0x50 */
} MapW48ECollider;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4]; /* 0x10 */
} MapW48EHitInfo;

void map_w48_e_wing_strafe_shoot(ActorCtrl *ctrl);
s32 map_w48_e_winged_fire_spell(ActorCtrl *ctrl, s32 anim_id, s32 step_timer);
void map_w48_e_flyer_evade_check(
        ActorCtrl *ctrl, MapW48ECollider *collider, MapW48EHitInfo *hit_info);

extern sceVu0FMATRIX identity_matrix;
extern f32 D_0035BEE4;
#endif
