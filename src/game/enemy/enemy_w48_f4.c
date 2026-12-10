/* Enemy caster movement helper (0x001548A8 - 0x00154A6B). */
#include "common.h"
#include "enemy/enemy_w48_f.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

s32 enemy_w48_f_caster_move(ActorCtrl *ctrl, ModelInstance *actor, s32 play_intro) {
    s32 finished = 0;
    s32 anim_id = (ACTOR_WORK(ctrl, ActorWorkLinked)->phase != 0) ? 1 : 0xB;
    s32 action_state = ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5];
    s32 timer = ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] + 1;

    switch (action_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkLinked)->phase ^= 1;
        anim_id = (anim_id == 1) ? 0xB : 1;
        action_state = 1;
    /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        anim_id &= 0xFF;
        if (play_intro != 0) {
            entity_act_c_blend_or_play(ctrl, 0, anim_id, timer, (s16)D_0035C078, D_0035C07C, 0);
        }

        if (entity_act_c_blend_or_play(ctrl, 1, anim_id, timer, (s16)D_0035C078, D_0035C07C, 0) !=
                0) {
            entity_w44_e_set_forward_velocity(ctrl, D_0035C080);
            action_state++;
        }

        break;
    case 2:
        if (actor->bones[2].frame_timer < 0x22U) {
            entity_w31_d_turn_toward_target(ctrl, 30.0f);
            entity_w31_d_move_forward_xz_velocity(ctrl, D_0035C084, D_0035C088);
        } else {
            entity_w31_d_scale_xz_velocity_and_move(ctrl, D_0035C08C);
            if (entity_act_c_is_anim_finished(actor, 1, anim_id) != 0) {
                action_state = 0;
                timer = 0;
                finished = 1;
            }
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = action_state;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = timer;

    return finished;
}
