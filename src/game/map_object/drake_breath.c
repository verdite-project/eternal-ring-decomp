#include "common.h"
#include "actor.h"
#include "entity/entity_act_c.h"
#include "entity/entity_util.h"
#include "entity/entity_w31_d.h"
#include "game/entity.h"
#include "game/map_object.h"

void Drake_BreathAttack(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 target[4];
    s32 frame = actor->bones[3].frame_timer;

    switch (ctrl->step_state) {
    case 0:
        mapobj_drake_set_aim_target(ctrl, 0.0f);
        if (entity_act_c_blend_or_play(ctrl, 0, 2, ctrl->step_timer, 2, 0.5f, 0) != 0) {
            Actor_PlaySfxRange(ctrl, 3, 100000.0f);
            ctrl->step_state++;
        }

        break;
    case 1:
        if (frame >= 0x1F) {
            ctrl->step_state++;
            ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate = -D_0035BF10;
        }

        break;
    case 2:
        target[0] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[0];
        target[1] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[1];
        target[2] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[2];
        target[3] = 0.0f;
        entity_turn_toward_pos(ctrl, target, 25.0f);
        if (frame >= 0x46) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate = 0.0f;
            if (frame >= 0x64) {
                entity_alloc_voice(ctrl, 4, 0x7F, actor->bones[8].mat[3], 10000.0f);
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }

            ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed =
                    entity_act_d_sin_quarter_turn(frame - 0x46, 0x1E);
        }

        break;
    case 3:
        if (ctrl->step_timer > (s32)D_0035BF04) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase = 1;
            mapobj_drake_set_aim_target(ctrl, 0.0f);
        }

        if (ctrl->step_timer < (s32)D_0035BF08) {
            mapobj_drake_emit_breath(ctrl, actor);
        } else {
            entity_act_h_ease_f32_clamped(
                    &ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed, 0.0f, 0.2f, 999.0f);
            entity_free_voice(ctrl, 1);
            ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase = 0;
        }

        if (entity_act_c_is_anim_finished(actor, 0, 2) != 0) {
            entity_w31_d_queue_step_handler(ctrl, mapobj_drake_idle);
        }

        break;
    }
}
