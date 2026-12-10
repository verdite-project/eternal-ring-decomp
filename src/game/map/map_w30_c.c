/* Map object and flyer entity lifecycle helpers (0x0014E118 - 0x0014E258). */
#include "common.h"
#include "map/map_w30_c.h"
#include "game/map.h"
#include "actor.h"

extern void entity_act_e_deactivate(ActorCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
extern void entity_free_voice(ActorCtrl *ctrl, s32 stop_flag);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_w31_i_set_cb_b(ActorCtrl *ctrl, void *callback);
extern void map_w31_i_set_cb_a(ActorCtrl *ctrl, void *callback);
extern void map_w31_i_set_cb_c(ActorCtrl *ctrl, void *callback);

void map_w30_c_nop_init(void) {}

void map_w30_c_cleanup_voice(ActorCtrl *ctrl) {
    map_w30_c_clear_effect(ctrl);
    entity_free_voice(ctrl, 0);
}

void map_w30_c_enter_state_a(ActorCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, map_w31_b_nop_init);
}

void map_w30_c_fall_and_deactivate(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkEffect)->goal_pos[1] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkEffect)->goal_pos[2] = 0.0f;
        ACTOR_WORK(ctrl, ActorWorkEffect)->breath_scale = 0.0f;
        map_w31_i_set_cb_b(ctrl, map_w31_b_nop_b);
        map_w31_i_set_cb_a(ctrl, map_w31_b_nop_b);
        map_w31_i_set_cb_c(ctrl, map_w31_b_nop_b);
        map_w30_c_clear_effect(ctrl);
        entity_free_voice(ctrl, 1);
        ctrl->flags |= 8;
        ctrl->gravity = 1.0f;
        ctrl->step_state++;
        ctrl->velocity[0] = 0.0f;
        ctrl->velocity[1] = 0.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
    }

    ctrl->velocity[1] += ctrl->gravity;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}

void map_w30_c_nop_hit(void) {}

void map_w30_c_nop_die(void) {}
