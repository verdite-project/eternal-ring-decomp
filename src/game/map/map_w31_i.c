/* Map flyer entity movement, callback dispatch, and wing animation (0x0014DDD8 - 0x0014E114). */
#include "common.h"
#include "map/map_w31_i.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/map_object.h"

// match: retail callers pass extra pos and volume args ignored by entity_alloc_voice
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void *entity_w31_d_get_step_handler(ActorCtrl *ctrl);

void map_w31_i_step_move_speed(ActorCtrl *ctrl) {
    s32 next_timer;

    switch (ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_timer = entity_rand_range(0x1E, 0xB4);
        ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_state = entity_rand_range(1, 3);
        break;
    case 1:
        break;
    case 2:
        entity_act_h_ease_f32_clamped(&ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_speed, D_0035BEA8,
                0.01f, D_0035BEB0[0]);
        break;
    case 3:
        entity_act_h_ease_f32_clamped(&ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_speed, D_0035BEAC,
                0.01f, D_0035BEB0[0]);
        break;
    }

    next_timer = ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_timer - 1;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_timer = next_timer;
    if (next_timer < 0) {
        ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_state = 0;
    }
}

void map_w31_i_ease_move_speed(ActorCtrl *ctrl) {
    entity_act_h_ease_f32_clamped(
            &ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_speed, D_0035BEA8, 0.01f, D_0035BEB4[0]);
}

void map_w31_i_set_cb_b(ActorCtrl *ctrl, ActorStepFn callback) {
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_b = callback;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->timer_b = 0;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->state_b = 0;
}

void map_w31_i_set_cb_a(ActorCtrl *ctrl, ActorStepFn callback) {
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_a = callback;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->timer_a = 0;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->state_a = 0;
}

void map_w31_i_set_cb_c(ActorCtrl *ctrl, ActorStepFn callback) {
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_c = callback;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->timer_c = 0;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_state = 0;
}

void map_w31_i_set_cb_c_if_changed(ActorCtrl *ctrl, ActorStepFn callback) {
    if (ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_c != callback) {
        map_w31_i_set_cb_c(ctrl, callback);
    }
}

void map_w31_i_update_flyer(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 pitch;
    f64 abs_pitch;

    ACTOR_WORK(ctrl, ActorWorkCallbacks)->timer_b += 1;
    ((MapW31ICallbackFn)ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_b)(ctrl, actor);
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->timer_a += 1;
    ((MapW31ICallbackFn)ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_a)(ctrl, actor);
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->timer_c += 1;
    ((MapW31ICallbackFn)ACTOR_WORK(ctrl, ActorWorkCallbacks)->cb_c)(ctrl, actor);
    map_w31_i_update_wings(actor);
    pitch = entity_act_d_wrap_angle_add(
            actor->rot[0], ACTOR_WORK(ctrl, ActorWorkCallbacks)->pitch_speed);
    actor->rot[0] = pitch;
    abs_pitch = (f64)pitch;
    if (abs_pitch < 0.0) {
        abs_pitch = -abs_pitch;
    }

    if (abs_pitch > (f64)((40.0f * PI) / 180.0f)) {
        actor->rot[0] =
                (actor->rot[0] < ((-40.0f * PI) / 180.0f))
                        ? ((-40.0f * PI) / 180.0f)
                        : ((actor->rot[0] > ((40.0f * PI) / 180.0f)) ? ((40.0f * PI) / 180.0f)
                                                                     : actor->rot[0]);
        ACTOR_WORK(ctrl, ActorWorkCallbacks)->pitch_speed *= 0.5f;
    }

    actor->rot[1] = entity_act_d_wrap_angle_add(
            actor->rot[1], ACTOR_WORK(ctrl, ActorWorkCallbacks)->yaw_speed);
    entity_actor_move_forward(actor, ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_speed);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_damage) {
        WingedFlyer_UpdateFx(ctrl, actor);
        entity_alloc_voice(ctrl, 2, 0x7F, ctrl->actor->pos, 1200.0f);
    }
}

void map_w31_i_update_wings(ModelInstance *actor) {
    Bone *model;
    f32 neg_angle;

    if (D_0035BEC0 != game_frame_counter) {
        D_0035BEC4 = entity_ping_pong_deg(&D_0035BEB8, &D_0035BEBC, 0x14, -0x32, 0x28);
        D_0035BEC0 = game_frame_counter;
    }

    neg_angle = -D_0035BEC4;
    model = actor->bones;
    model[4].rot[1] = D_0035BEC4;
    model[5].rot[1] = D_0035BEC4;
    model[3].rot[1] = neg_angle;
    model[2].rot[1] = neg_angle;
}
