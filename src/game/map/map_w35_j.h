/* Map W35 J guardian leap attack, head aim, and sight-check handlers. */
#ifndef ER_MAP_MAP_W35_J_H
#define ER_MAP_MAP_W35_J_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    void *owner; /* 0x08 */
    u8 pad_0C[0x44]; /* 0x0C */
    f32 hit_pos[4]; /* 0x50 */
} MapW35JHit;

void map_w35_j_leap_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_w35_j_calc_leap_vel(ActorCtrl *ctrl);
void map_w35_j_check_target_in_sight(ActorCtrl *ctrl, MapW35JHit *hit);
s32 map_w35_j_can_react_a(ActorCtrl *ctrl);
s32 map_w35_j_can_react_b(ActorCtrl *ctrl);
s32 map_w35_j_is_idle_anim(ActorCtrl *ctrl);

extern f32 D_0035BCF0;
extern f32 D_0035BCF4;
#endif
