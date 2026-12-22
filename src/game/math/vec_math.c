/* The nearest live actor in range, vector distance, angle computation, step smoothing, and actor
   scoring helpers. */
#include "sdk/math.h"
#include "game/gfx.h"
#include "game/math.h"
#include "actor.h"
#include "game_work.h"

ActorCtrl *Actor_FindNearestInRange(f32 *pos, f32 *out_dist, f32 range) {
    ActorCtrl *ctrl;
    ActorCtrl *nearest;
    f32 diff[4];
    f32 dist_sq;
    f32 nearest_sq;
    f32 range_sq;
    s32 n;
    s32 i;
    ModelInstance *actor;

    nearest = NULL;
    ctrl = active_actor_slots;
    nearest_sq = 16777216.0f;
    range_sq = range * range;
    n = stage_control->active_slots;
    for (i = 0; i < n; i++, ctrl++) {
        actor = ctrl->actor;
        if (ctrl->health > 0 && !(actor->flags & 4)) {
            Vector_Subtract(diff, pos, actor->pos);
            dist_sq = diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2];
            if (dist_sq < range_sq && dist_sq < nearest_sq) {
                nearest_sq = dist_sq;
                nearest = ctrl;
            }
        }
    }

    if (nearest == NULL) {
        return NULL;
    }

    *out_dist = sqrtf(nearest_sq);

    return nearest;
}

f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
}

f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return sqrtf(diff[0] * diff[0] + diff[2] * diff[2]);
}

f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return atan2f(diff[0], diff[2]);
}

f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b) {
    f32 diff[4];

    Vector_Subtract(diff, pos_a, pos_b);

    return atan2f(diff[1], sqrtf(diff[0] * diff[0] + diff[2] * diff[2]));
}

void Math_StepToward(f32 *value, f32 target) {
    f32 cur;

    cur = *value;
    if (cur - target < -0.0f) {
        *value = cur + 0.01f;
    } else {
        *value = cur - 0.01f;
    }
}

void Vu0_ProjectWorldToScreen(void *point, void *screen) {
    Vu0_LoadMatrix(world_view_matrix);
    Vu0_ProjectToScreen(screen, point);
}

s32 Spell_FindStrongestElement(Spell *spell) {
    s16 *scores;
    s32 best_idx;
    s32 i;
    s32 best_score;

    scores = spell->attack->elements.power;
    best_idx = 0;
    best_score = scores[0];
    for (i = 1; i < 7; i++) {
        if (best_score < scores[i]) {
            best_score = scores[i];
            best_idx = i;
        }
    }

    return best_idx;
}
