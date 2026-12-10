/* Guardian controller reset and chase step helpers (0x0014BD50 - 0x0014BF40). */
#include "common.h"
#include "map/map_w44_a.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);

void map_w44_a_reset_action(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->sub_action = NULL;
}

void map_w44_a_reset_timers(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = 0;
}

s32 map_w44_a_guardian_chase_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 dir[4];
    s32 result;
    u16 state_id;

    result = 0;
    entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
    Vector_Subtract(dir, ctrl->target_pos, actor->pos);
    dir[1] = 0.0f;
    Vector_Normalize(dir, dir);
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] += 1;
    state_id = actor->bones[0].frame_timer;
    entity_act_c_blend_channels(
            ctrl, 3, 1, ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6], 8, 1, 0.3f);
    switch (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5]) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 1;
    /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 5.0f);
        ctrl->velocity[0] += dir[0] * D_0035BDF0;
        ctrl->velocity[2] += dir[2] * D_0035BDF0;
        entity_clamp_vector_length(ctrl->velocity, D_0035BDF4);
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 2;
        break;
    case 2:
        if (state_id == 1) {
            result = 1;
        }

        if (state_id == 0x10) {
            result = -1;
        }

        if (result != 0) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 3;
        }

        break;
    case 3:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        ctrl->velocity[0] *= D_0035BDF8;
        ctrl->velocity[2] *= D_0035BDF8;
        if ((state_id == 7) || (state_id == 0x15)) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 1;
        }

        break;
    }

    actor->pos[0] += ctrl->velocity[0];
    actor->pos[2] += ctrl->velocity[2];

    return result;
}
