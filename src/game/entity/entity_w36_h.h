/* Entity anchor-relative position clamping and facing side helpers. */
#ifndef ER_ENTITY_ENTITY_W36_H_H
#define ER_ENTITY_ENTITY_W36_H_H

#include "common.h"
#include "math/vu0.h"
#include "math/vec_math.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x50]; /* 0x000 */
    f32 world_mat[4][4]; /* 0x050 */
    f32 pos[4]; /* 0x090 */
    u8 pad_A0[0x80]; /* 0x0A0 */
    f32 roam_bounds[4]; /* 0x120 */
} EntityW36HActor;

s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
s32 entity_w36_h_clamp_pos_cylinder(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
f32 entity_w36_h_clamp_y(ActorCtrl *ctrl, f32 target_y);
f32 entity_w36_h_anchor_side_sign(ActorCtrl *ctrl);
#endif
