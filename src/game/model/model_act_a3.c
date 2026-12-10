/* Model flyer movement and dive transition (part 3: 0x0013A888 - 0x0013AA24). */
#include "common.h"
#include "model/model_act_a.h"
#include "actor.h"
#include "game/math.h"
#include "game/sound.h"

extern s32 entity_motion_op_b6b0(ActorCtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 param);

void model_act_a_flyer_move(ActorCtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;
    s8 phase = ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase;
    f32 speed;
    s32 count;
    f64 abs_pitch;

    if (phase != 0) {
        entity_motion_op_b6b0(ctrl, 0x10, 1, 0.1f);
        ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed *= D_0035BA74;
        if (ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed < D_0035BA78) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase = 0;
            ctrl->step_timer = 0;
        }
    } else {
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x17, 1, 0.18f) != 0) {
            if (actor->bones[7].frame_timer == 5) {
                sound_ops_a_play_se_simple(((ModelActAModel *)ctrl->actor->data)->model_id, 0x7F);
            }
        }

        speed = ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed + D_0035BA70;
        ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = speed;
        if (speed > D_0035BA68) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = D_0035BA68;
            count = ACTOR_WORK(ctrl, ActorWorkAnchor)->dash_count + 1;
            ACTOR_WORK(ctrl, ActorWorkAnchor)->dash_count = count;
            if (count >= (s32)D_0035BA6C) {
                abs_pitch = actor->rot[0];
                if (abs_pitch < 0.0) {
                    abs_pitch = -abs_pitch;
                }

                if (abs_pitch <= (f64)((0.1f * PI) / 180.0f) && actor->bones[7].frame_timer < 4) {
                    ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase = 1;
                    actor->rot[0] = (0.1f * PI) / 180.0f;
                    ctrl->step_timer = 0;
                }
            }
        } else {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->dash_count = 0;
        }
    }

    entity_w44_e_set_forward_velocity(ctrl, ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed);
    Vector_Add(actor->pos, actor->pos, ctrl->velocity);
}
