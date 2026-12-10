/* Flyer entity pitch adjustment step (0x0014DAC8 - 0x0014DC94). */
#include "common.h"
#include "map/map_w44_a.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"

extern void map_w31_i_ease_move_speed(void *ctrl);
extern void map_w31_i_set_cb_c_if_changed(void *ctrl, MapW44AFlyerCb callback);
extern void map_w31_i_step_move_speed(void *ctrl);

void map_w44_a_flyer_pitch_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 height_diff;
    f32 min_pitch;
    f32 pitch_speed;
    f32 pitch_step;
    f32 clamped_pitch;
    f64 abs_diff;
    f64 abs_limit;

    if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag_b == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag_b++;
    }

    height_diff = actor->pos[1] - ctrl->anchor_pos[1];
    abs_diff = (f64)height_diff;
    if (abs_diff < 0.0) {
        abs_diff = -abs_diff;
    }

    abs_limit = (f64)actor->height_limit;
    if (abs_limit < 0.0) {
        abs_limit = -abs_limit;
    }

    if (abs_diff > abs_limit) {
        pitch_step = (D_0035BE98 * PI) / 180.0f;
        if (!(height_diff < 0.0f)) {
            pitch_step = -pitch_step;
        }

        entity_act_h_add_clamped_f32(&ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1], pitch_step,
                (D_0035BE94 * PI) / 180.0f);
        map_w31_i_set_cb_c_if_changed(ctrl, map_w31_i_ease_move_speed);

        return;
    }

    min_pitch = (D_0035BE90 * PI) / 180.0f;
    pitch_speed = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] * D_0035BEA4;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = pitch_speed;
    if (pitch_speed >= min_pitch) {
        clamped_pitch = pitch_speed;
    } else if (pitch_speed <= -min_pitch) {
        clamped_pitch = pitch_speed;
    } else {
        clamped_pitch = (pitch_speed < 0.0f) ? -min_pitch : min_pitch;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = clamped_pitch;
    map_w31_i_set_cb_c_if_changed(ctrl, map_w31_i_step_move_speed);
}
