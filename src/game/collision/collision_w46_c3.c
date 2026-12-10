/* Flyer turn-back state (0x00140D00 - 0x00140DD7). */
#include "common.h"
#include "collision/collision_w46_c.h"
#include "actor.h"
#include "game/math.h"
#include "game/entity.h"
#include "game/collision.h"
#include "game/player.h"

void collision_w46_c_flyer_turn_back(ActorCtrl *ctrl, ModelInstance *actor) {
    sceVu0FMATRIX basis;
    f32 angles[4];

    if (ctrl->step_state == 0) {
        Vector_Copy(basis[2], ctrl->fly_dir);
        basis[1][0] = 0.0f;
        basis[1][1] = 1.0f;
        basis[1][2] = 0.0f;
        basis[1][3] = 0.0f;
        Vector_Cross(basis[0], basis[1], basis[2]);
        Matrix_ToEulerZYX(angles, basis);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[1] = angles[1];
        actor->rot[1] = angles[1];
        ctrl->step_state++;
    }

    entity_act_h_ease_angle_toward(&actor->rot[0], -HALF_PI, 10.0f);
    if (ctrl->step_timer >= 0x15) {
        entity_w31_d_queue_step_handler(ctrl, player_flyer_perch_wait);
    }
}
