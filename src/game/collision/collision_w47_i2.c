/* Collision entity part idle behavior (0x0013D688 - 0x0013D7A3). */
#include "common.h"
#include "collision/collision_w47_i.h"
#include "game/entity.h"
#include "actor.h"

// match: caller passes anchor_buf and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern void collision_w31_f_reset_motion_timers(ActorCtrl *ctrl);

void collision_w47_i_part_idle(ActorCtrl *ctrl) {
    s32 timer;

    switch (ctrl->step_state) {
    case 0:
        entity_alloc_voice(ctrl, 3, 0, ctrl->anchor_pos, 2500.0f);
        entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x3C, 0.08f, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x3C, 0.08f, 0) != 0) {
            collision_w31_f_reset_motion_timers(ctrl);
            ctrl->step_state++;
        }

        break;
    case 1:
        if (func_0013D838(ctrl) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(0, 3);
            ctrl->step_state++;
        }

        break;
    case 2:
        timer = ACTOR_WORK(ctrl, ActorWorkAim)->action_timer - 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = timer;
        if (timer < 0) {
            ctrl->step_state = 1;
        }

        break;
    }
}
