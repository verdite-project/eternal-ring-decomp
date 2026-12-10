#include "common.h"
#include "game/entity.h"
#include "game/math.h"

/* Retail inlines entity_actor_world_to_local_delta here; a call compiles differently. */
static inline void entity_actor_world_to_local_deltaInline(
        f32 *out_delta, ModelInstance *actor, f32 *local_delta) {
    sceVu0FMATRIX inv_mat;
    f32 flipped[4];

    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    entity_act_h_transpose_matrix(inv_mat, actor->world_mat);
    Vector_ApplyMatrix(out_delta, inv_mat, flipped);
}

void Actor_WorldToLocalPos(f32 *out, ModelInstance *actor, f32 *pos) {
    f32 delta[4];

    Vector_Subtract(delta, pos, actor->pos);
    entity_actor_world_to_local_deltaInline(out, actor, delta);
}
