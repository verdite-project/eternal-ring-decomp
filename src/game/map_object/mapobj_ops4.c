/* Winged map object retreat, finish step, and flight states (0x0014CC10 - 0x0014CCD0). */
#include "map_object/mapobj_ops.h"
#include "game/entity.h"
#include "actor.h"

extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 unused, f32 speed);
extern void map_w44_a_wing_strafe_step(void *ctrl, void *actor);
extern void map_w31_b_idle_step(void *ctrl);
extern void map_w31_b_descend_step(void *ctrl, void *actor);
extern s32 map_w31_b_select_action(ActorCtrl *ctrl);
extern void map_w31_b_set_action_if_changed(ActorCtrl *ctrl, void *handler);

void mapobj_winged_retreat(ActorCtrl *ctrl) {
    map_w31_b_set_action_if_changed(ctrl, map_w31_b_descend_step);
    mapobj_winged_blend_idle(ctrl, ctrl->step_timer);
    if (ctrl->step_timer >= 0x1F) {
        map_w31_b_select_action(ctrl);
    }
}

void mapobj_winged_finish_step(ActorCtrl *ctrl) {
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAction)->sub_mode = 0;
        map_w31_b_set_action_if_changed(ctrl, map_w44_a_wing_strafe_step);
    /* fallthrough */
    case 1:
        mapobj_winged_blend_idle(ctrl, ctrl->step_timer);
        map_w31_b_select_action(ctrl);
        break;
    }
}

void mapobj_winged_turn_and_fly(ActorCtrl *ctrl) {
    switch (ctrl->step_state) {
    case 0:
        map_w31_b_set_action_if_changed(ctrl, map_w31_b_idle_step);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        entity_act_h_ease_angle_toward(
                &ACTOR_WORK(ctrl, ActorWorkAction)->wing_tilt, (D_0035BE3C * PI) / 180.0f, 10.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 1, ctrl->step_timer, 0x28, 0, 0.2f) != 0) {
            ctrl->step_state += 1;
        }

        break;
    case 2:
        break;
    }
}
