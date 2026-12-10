/* Flying enemy fall and deactivate handler (0x0013E760 - 0x0013E817). */
#include "common.h"
#include "collision/collision_w47_h.h"
#include "actor.h"
#include "game/entity.h"

extern void collision_act_b_sync_parent_flag(void *ctrl);
extern void entity_act_e_deactivate(void *ctrl);
extern s32 entity_ctrl_apply_vertical_step(void *ctrl, f32 delta_y);
extern s32 entity_play_sfx_1c6(void *slot);

void collision_w47_h_fall_and_deactivate(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
        ctrl->velocity[1] = 0.0f;
        ctrl->gravity = 0.2f;
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state++;
    }

    entity_act_h_ease_angle_toward(actor->rot, -1.5707963f, 15.0f);
    ctrl->velocity[1] += ctrl->gravity;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
        entity_act_e_deactivate(ctrl);
        if (collision_w47_h_all_parts_clear(ctrl) != 0) {
            collision_act_b_sync_parent_flag(ctrl->parent);
        }
    }
}
