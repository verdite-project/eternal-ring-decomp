#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/player.h"

void Player_AlertParentNearby(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorCtrl *other;
    s32 i;
    f64 height_diff;

    if (entity_ctrl_abs_height_diff_ref(ctrl) <= 1.0f &&
            entity_ctrl_dist_xz_to_target(ctrl) <= 150.0f) {
        player_alert_parent(ctrl, ctrl->target_pos);

        return;
    }

    other = active_actor_slots;
    for (i = 0; i < stage_control->active_slots; i++, other++) {
        if (other->health > 0 && other != ctrl) {
            height_diff = (f64)(actor->pos[1] - other->actor->pos[1]);
            if (height_diff < 0.0) {
                height_diff = -height_diff;
            }

            if (height_diff <= 1.0 && Vec_DistanceXZ(actor->pos, other->actor->pos) <= 150.0f) {
                player_alert_parent(ctrl, other->actor->pos);

                return;
            }
        }
    }
}
