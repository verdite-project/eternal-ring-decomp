/* Stalker leap attack state (0x001423E0). */
#include "common.h"
#include "map/map_w48_b.h"
#include "actor.h"

extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern void player_stalker_calc_leap_vel(void *ctrl);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(void *ctrl, s32 channel);
extern s32 func_0012FC38(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void func_00142118(void *ctrl, void *target);

void map_w48_b_stalker_leap_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    s16 step_state;

    step_state = ctrl->step_state;
    switch (step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 4.0f);
        player_stalker_calc_leap_vel(ctrl);
        func_0012F9C0(ctrl, 2);
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_timer = 0;
        ctrl->step_state += 1;
        break;
    case 1:
        if ((entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0xC, 0, 0.3f) != 0) &&
                (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) &&
                (func_0012FC38(ctrl, 0, 1, 0x3E7) != 0)) {
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = step_state;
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
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 4, 0, 0.35f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, func_00142118);
        }

        break;
    }
}
