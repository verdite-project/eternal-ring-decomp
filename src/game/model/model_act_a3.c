/* Model flyer movement and dive transition (part 3: 0x0013A888 - 0x0013AA24). */
#include "common.h"
#include "model/model_act_a.h"
#include "actor.h"

extern void Vector_Add(f32 *out, f32 *vec_a, f32 *vec_b);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b6b0
extern s32 entity_motion_op_b6b0(ModelActACtrl *ctrl, s32 anim_id, s32 blend, f32 speed);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(
        ModelActACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern void entity_w44_e_set_forward_velocity(ModelActACtrl *ctrl, f32 param);
extern s32 sound_ops_a_play_se_simple(s32 param0, s32 param1);

void model_act_a_flyer_move(ModelActACtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;
    s8 phase = ctrl->sub_phase;
    f32 speed;
    s32 count;
    f64 abs_pitch;

    if (phase != 0) {
        entity_motion_op_b6b0(ctrl, 0x10, 1, D_0035948C);
        ctrl->move_speed *= D_0035BA74;
        if (ctrl->move_speed < D_0035BA78) {
            ctrl->sub_phase = 0;
            ctrl->step_timer = 0;
        }
    } else {
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x17, 1, D_00359490) != 0) {
            if (actor->bones[7].frame_timer == 5) {
                sound_ops_a_play_se_simple(((ModelActAModel *)ctrl->actor->data)->model_id, 0x7F);
            }
        }

        speed = ctrl->move_speed + D_0035BA70;
        ctrl->move_speed = speed;
        if (speed > D_0035BA68) {
            ctrl->move_speed = D_0035BA68;
            count = ctrl->dash_count + 1;
            ctrl->dash_count = count;
            if (count >= (s32)D_0035BA6C) {
                abs_pitch = actor->rot[0];
                if (abs_pitch < 0.0) {
                    abs_pitch = -abs_pitch;
                }

                if (abs_pitch <= (f64)((0.1f * PI) / 180.0f) && actor->bones[7].frame_timer < 4) {
                    ctrl->sub_phase = 1;
                    actor->rot[0] = (0.1f * PI) / 180.0f;
                    ctrl->step_timer = 0;
                }
            }
        } else {
            ctrl->dash_count = 0;
        }
    }

    entity_w44_e_set_forward_velocity(ctrl, ctrl->move_speed);
    Vector_Add(actor->pos, actor->pos, ctrl->push_vec);
}
