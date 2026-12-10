/* Entity facing and line-of-sight helpers (0x0012C128 - 0x0012C208). */
#include "common.h"
#include "entity/entity_w30_e.h"
#include "game/math.h"
#include "actor.h"
#include "game/entity.h"

s32 entity_w30_e_is_point_in_front(ModelInstance *actor, f32 *point) {
    f32 delta[4];

    Vector_Subtract(delta, actor->pos, point);

    return (actor->world_mat[2][0] * delta[0] + actor->world_mat[2][2] * delta[2]) > 0.0f;
}

s32 entity_w30_e_is_target_visible(ActorCtrl *ctrl) {
    f32 hit_pos[4];
    ModelInstance *actor = ctrl->actor;

    if ((entity_w36_h_clamp_pos_xz_box(hit_pos, ctrl, ctrl->target_pos) |
                entity_w47_d_clamp_pos_radius(0, ctrl, hit_pos)) == 0) {
        return 1;
    }

    return entity_w30_e_is_point_in_front(actor, ctrl->anchor_pos) != 0;
}
