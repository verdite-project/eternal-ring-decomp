/* Entity target initialization, action dispatch, and deactivation (0x00132108 - 0x001321FC). */
#include "common.h"
#include "entity/entity_act_e.h"
#include "game/entity.h"
#include "game/math.h"
#include "actor.h"

void entity_act_e_init_targets(ActorCtrl *ctrl) {
    f32 delta[4];
    f32 *target_a = ctrl->target_a;
    f32 *target_b = ctrl->cam_rot;

    Vector_Copy(target_a, ctrl->actor->pos);
    delta[0] = game_camera.pos[0] - ctrl->target_a[0];
    delta[1] = player_tilt_angle[0] - ctrl->target_a[1];
    delta[2] = game_camera.pos[2] - ctrl->target_a[2];
    Vector_Scale(delta, delta, entity_rand_range_f32(0.2f, 0.99f));
    Vector_Add(target_a, target_a, delta);
    Vector_Copy(target_b, &game_camera.rot[0]);
    ctrl->target_pos = target_a;
    ctrl->target_rot = target_b;
}

void entity_act_e_dispatch_actor_action(ActorCtrl *ctrl) {
    Actor_InitCtrl(ctrl, ctrl->actor, ctrl->entity_id);
}

void entity_act_e_deactivate(ActorCtrl *ctrl) {
    ctrl->health = 0;
    ctrl->motion.fields.flags |= 0x80;
}
