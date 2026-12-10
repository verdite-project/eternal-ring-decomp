/* Map zone B hit/die callbacks, idle motion, and jump parameter setup (0x00145EF8 - 0x00145FE7). */
#include "common.h"
#include "map/map_zone_b.h"
#include "actor.h"

extern s32 effect_burst_run(ActorCtrl *ctrl, void *target);
extern s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_w30_f_patrol_step(void *ctrl, void *actor);

void map_zone_b_on_hit(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    }

    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 1;
        entity_w31_d_queue_step_handler(ctrl, map_w30_f_patrol_step);
    }
}

void map_zone_b_on_die(ActorCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    }

    effect_burst_run(ctrl, target);
}

s32 map_zone_b_play_idle_motion(ActorCtrl *ctrl) {
    return entity_act_c_blend_channels(ctrl, 3, 0, ctrl->step_timer, 0x28, 1, 0.25f);
}

void map_zone_b_set_jump_params(ActorCtrl *ctrl, f32 speed, f32 min_dist, s32 use_alt) {
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = min_dist;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = speed;
    if (speed > 0.0f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0xD;
        ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = (use_alt != 0) ? 0xA : 0xD;
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0xC;
        ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = (use_alt != 0) ? 0xB : 0xC;
    }
}
