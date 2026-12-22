/* Player/unit behavior parent owner hit check and bone copy helpers. */
#include "common.h"
#include "player/player_behav.h"
#include "actor.h"
#include "game/math.h"
#include "game/player.h"

s32 player_behav_check_owner_hit(ActorCtrl *ctrl, Spell *hit, SpellHitInfo *hit_info) {
    (void)hit_info;

    return hit->owner != ctrl->parent;
}

void player_behav_copy_parent_bone(ActorCtrl *ctrl, ModelInstance *target) {
    Vector_Copy(target->pos, ctrl->parent->actor->bones[21].mat[3]);
}
