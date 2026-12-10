/* Wind zone actor reset helper. */
#include "enemy/enemy_ops.h"
#include "actor.h"
#include "game/math.h"
#include "game/enemy.h"

extern void entity_actor_world_to_local_delta(f32 *out_vec, ModelInstance *actor, f32 *origin);

void wind_zone_setup(ActorCtrl *wind, ModelInstance *actor) {
    f32 local_vec[4];

    wind->health = 0x7530;
    Vector_Copy(actor->pos, wind->anchor_pos);
    actor->scale[3] = 0.0f;
    actor->scale[0] = 1.0f;
    actor->scale[1] = 1.0f;
    actor->scale[2] = 1.0f;
    entity_actor_world_to_local_delta(local_vec, actor, game_camera.pos);
}
