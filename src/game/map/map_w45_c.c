/* Flyer entity yaw adjustment step (0x0014DC98 - 0x0014DDD4). */
#include "common.h"
#include "map/map_w45_c.h"
#include "actor.h"

extern s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit);
extern f32 entity_actor_yaw_turn_step(ModelInstance *actor, f32 *target_pos, f32 step);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, MapW45CFlyerCtrl *ctrl, f32 *pos);

void map_w45_c_flyer_yaw_step(MapW45CFlyerCtrl *ctrl, ModelInstance *actor) {
    f32 min_turn;
    f32 turn_speed;
    f32 clamped_turn;
    f32 turn_delta;

    if (ctrl->turn_state == 0) {
        ctrl->turn_state++;
    }

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        turn_delta =
                entity_actor_yaw_turn_step(actor, ctrl->origin_pos, (D_0035BEA0 * PI) / 180.0f);
        entity_act_h_add_clamped_f32(&ctrl->turn_speed, turn_delta, (D_0035BE9C * PI) / 180.0f);

        return;
    }

    min_turn = (D_0035BE90 * PI) / 180.0f;
    turn_speed = ctrl->turn_speed * D_0035BEA4;
    ctrl->turn_speed = turn_speed;
    if (turn_speed >= min_turn) {
        clamped_turn = turn_speed;
    } else if (turn_speed <= -min_turn) {
        clamped_turn = turn_speed;
    } else {
        clamped_turn = (turn_speed < 0.0f) ? -min_turn : min_turn;
    }

    ctrl->turn_speed = clamped_turn;
}
