/* Entity debug motion stub, sound test, and transform tuner (0x00132340 - 0x001325E4). */
#include "common.h"
#include "entity/entity_act_e.h"
#include "actor.h"
#include "game/entity.h"
#include "game/sound.h"

void entity_act_e_debug_motion_stub(ActorCtrl *ctrl, ModelInstance *actor) {
    func_00132A08(ctrl, actor);
}

void entity_act_e_debug_sound_test(ActorCtrl *ctrl) {
    s32 sound_idx;
    EntityActESoundField *field;
    u32 i;
    s32 buttons;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
    }

    sound_idx = ACTOR_WORK(ctrl, ActorWorkAim)->action_timer;
    debug_adjust_s32(
            pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &sound_idx, 1, 0, 5, 1);
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = sound_idx;
    field = &D_0032FB98[sound_idx];
    debug_adjust_s32(pad_debug_buttons_held, 0x20, 0x80, field->target, field->step, field->min_val,
            field->max_val, 1);
    i = 0;
    do {
        i++;
    } while (i < 6U);

    buttons = (*(volatile s32 *)&pad_debug_buttons_held) &
              (*(volatile s32 *)&pad_debug_buttons_pressed);
    if (buttons & 0x8000) {
        sound_ops_a_play_se_3d(
                D_0035B9B8, (D_0035B9C0 << 0x10) | D_0035B9BC, ctrl->actor->pos, (f32)D_0035B9C4);

        return;
    }

    if (buttons & 0x2000) {
        sound_ops_a_play_se_simple(D_0035B9B8, (D_0035B9C0 << 0x10) | D_0035B9BC);
    }
}

void entity_act_e_debug_transform_tuner(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 rad_scale = PI;

    entity_tuner_fields[0].target = &actor->pos[0];
    entity_tuner_fields[1].target = &actor->pos[1];
    entity_tuner_fields[2].target = &actor->pos[2];
    entity_tuner_fields[6].target = &actor->scale[0];
    D_0035C490 = (actor->rot[0] * 180.0f) / rad_scale;
    D_0035C494 = (actor->rot[1] * 180.0f) / rad_scale;
    D_0035C498 = (actor->rot[2] * 180.0f) / rad_scale;
    entity_tuner_fields[7].target = &actor->scale[1];
    entity_tuner_fields[8].target = &actor->scale[2];
    entity_tuner_fields[9].target = &actor->radius;
    entity_tuner_fields[10].target = &actor->height;
    debug_tune_f32_default(entity_tuner_fields, 0xB);
    actor->rot[0] = (D_0035C490 * rad_scale) / 180.0f;
    actor->rot[1] = (D_0035C494 * rad_scale) / 180.0f;
    actor->rot[2] = (D_0035C498 * rad_scale) / 180.0f;
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x4000) {
        entity_w31_d_queue_step_handler(ctrl, ActorDebug_RunMenu);
    }
}
