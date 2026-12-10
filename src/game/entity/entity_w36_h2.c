/* Entity anchor facing side helper (0x0012C020 - 0x0012C098). */
#include "common.h"
#include "entity/entity_w36_h.h"
#include "game/math.h"
#include "actor.h"
#include "game/entity.h"

f32 entity_w36_h_anchor_side_sign(ActorCtrl *ctrl) {
    f32 delta[4];
    EntityW36HActor *actor;
    f32 side;

    Vector_Subtract(delta, ctrl->anchor_pos, ((EntityW36HActor *)ctrl->actor)->pos);
    actor = ((EntityW36HActor *)ctrl->actor);
    side = 1.0f;
    if (delta[0] * actor->world_mat[0][0] + delta[2] * actor->world_mat[0][2] >= 0.0f) {
        side = -1.0f;
    }

    return side;
}
