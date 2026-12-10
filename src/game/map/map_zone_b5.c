/* Map zone B swoop attack state handler (0x00146C20 - 0x00146DF4). */
#include "common.h"
#include "map/map_zone_b.h"
#include "actor.h"

extern s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_scale_velocity_and_move(ActorCtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void func_001469B8(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_w46_f_calc_swoop_arc(ActorCtrl *ctrl);

void map_zone_b_action_swoop_b(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 step_state;

    step_state = ctrl->step_state;
    ctrl->flags |= 8;
    switch (step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 4.0f);
        map_w46_f_calc_swoop_arc(ctrl);
        func_0012F9C0(ctrl, 2);
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        break;
    case 1:
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, (s16)D_0035BD10, 0, 0.3f) != 0) {
            if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
                if (func_0012FC38(ctrl, 0, 1, 0x3E7) != 0) {
                    ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = step_state;
                }
            }
        }

        actor->pos[0] += ctrl->velocity[0];
        actor->pos[2] += ctrl->velocity[2];
        ctrl->velocity[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        entity_w31_d_scale_velocity_and_move(ctrl, 0.97f);
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x3C, 0, 0.15f) != 0) {
            ctrl->flags &= ~8;
            entity_w31_d_queue_step_handler(ctrl, func_001469B8);
        }

        break;
    }
}
