/* Player/unit flyer behavior: hit reaction and death fall callbacks. */
#include "common.h"
#include "player/player_behav.h"
#include "actor.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/entity.h"
#include "game/player.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);

void player_flyer_on_hit(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ctrl->velocity[1] += 0.03f;
    effect_push_step_primary(ctrl, 3);
    if (ctrl->step_timer >= 0x15) {
        entity_w31_d_queue_step_handler(ctrl, collision_w46_c_flyer_chase);
    }
}

void player_flyer_on_die(ActorCtrl *ctrl) {
    f32 next_vel_y;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state += 1;
    }

    entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 0xA, 0, 0.1f);
    next_vel_y = ctrl->velocity[1] + 0.3f;
    ctrl->velocity[1] = next_vel_y;
    if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}
