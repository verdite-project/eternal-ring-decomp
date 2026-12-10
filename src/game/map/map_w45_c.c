/* Flyer entity yaw adjustment step (0x0014DC98 - 0x0014DDD4). */
#include "common.h"
#include "map/map_w45_c.h"
#include "actor.h"
#include "game/entity.h"

extern f32 entity_actor_yaw_turn_step(ModelInstance *actor, f32 *target_pos, f32 step);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, ActorCtrl *ctrl, f32 *pos);

void map_w45_c_flyer_yaw_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 min_turn;
    f32 turn_speed;
    f32 clamped_turn;
    f32 turn_delta;

    if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag++;
    }

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        turn_delta =
                entity_actor_yaw_turn_step(actor, ctrl->anchor_pos, (D_0035BEA0 * PI) / 180.0f);
        entity_act_h_add_clamped_f32(&ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2], turn_delta,
                (D_0035BE9C * PI) / 180.0f);

        return;
    }

    min_turn = (D_0035BE90 * PI) / 180.0f;
    turn_speed = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] * D_0035BEA4;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = turn_speed;
    if (turn_speed >= min_turn) {
        clamped_turn = turn_speed;
    } else if (turn_speed <= -min_turn) {
        clamped_turn = turn_speed;
    } else {
        clamped_turn = (turn_speed < 0.0f) ? -min_turn : min_turn;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = clamped_turn;
}
