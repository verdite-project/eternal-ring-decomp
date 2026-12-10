#include "common.h"
#include "actor.h"
#include "sdk/stdlib.h"
#include "game/entity.h"

s32 Actor_PlayHitReaction(ActorCtrl *ctrl, s32 anim_base, s32 part_mask) {
    s32 done;
    s32 i;
    s32 variant;

    if (ctrl->step_state == 0) {
        if (ctrl->prev_step_fn != ctrl->on_hit_a && ctrl->prev_step_fn != ctrl->on_hit_b) {
            variant = rand();
        } else {
            variant = ACTOR_WORK(ctrl, ActorWorkAction)->action_param + 1;
        }

        ACTOR_WORK(ctrl, ActorWorkAction)->action_param = variant % 3;
        ctrl->step_state++;
        entity_free_voice(ctrl, 0);

        return 0;
    }

    done = 1;
    for (i = 0; i < 7; i++) {
        if ((part_mask >> i) & 1) {
            if (entity_act_c_blend_or_play(ctrl, i,
                        ((u8)ACTOR_WORK(ctrl, ActorWorkAction)->action_param + anim_base) & 0xFF,
                        ctrl->step_timer, 0x1E, 0.1f, 0) == 0) {
                done = 0;
            }
        }
    }

    return done;
}
