/* Wyvern boss close-range combo attack step handler (0x00156420 - 0x00156677). */
#include "common.h"
#include "enemy/enemy_w41_e.h"
#include "game/entity.h"
#include "actor.h"
#include "game/enemy.h"

void enemy_w41_e_wyvern_combo_step(ActorCtrl *ctrl, ModelInstance *actor) {
    // match: preserves retail 0x10-byte stack frame slot at 0x0($sp) and epilogue layout
    f32 unused_pos[4];
    s32 attack_count;
    s32 saved_turns;

    switch (ctrl->step_state) {
    case 0:
        attack_count = entity_rand_range(1, 2);
        saved_turns = ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = attack_count;
        if (saved_turns > 0) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count = 0;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = attack_count + saved_turns;
        }

        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1] = 0;
        ctrl->step_state = 1;
    /* fall through */
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] <= 0 ||
                entity_ctrl_dist_xz_to_target(ctrl) > D_0035C11C ||
                entity_ctrl_abs_yaw_diff_to_target(ctrl) > (D_0035C118 * PI) / 180.0f) {
            ctrl->step_state = 5;
        } else {
            ctrl->step_timer = 0;
            ctrl->step_state = 2;
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, D_0035C124);
        if (ctrl->step_timer > (s32)D_0035C120) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 1;
            Actor_PlayAnim(actor, 1, 0x10, 0);
            Actor_PlayAnim(actor, 0, 0x10, 0);
            ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub = 0;
            ctrl->step_timer = 0;
            ctrl->step_state = 3;
            Actor_PlaySfx(ctrl, 3);
        }

        break;
    case 3:
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub == 0) {
            if (entity_try_apply(ctrl, 0) != 0) {
                ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub = 1;
                ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1]++;
            }
        }

        if (entity_act_c_is_anim_finished(actor, 0, 0x10) != 0) {
            /* retail passes the actor to the empty stub */
            CALL_UNPROTOTYPED(void, enemy_wyvern_nop, (ModelInstance *))(actor);
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]--;
            if (ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub == 0) {
                ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[2]++;
            }

            ctrl->step_state = 1;
        }

        break;
    case 4:
        break;
    case 5:
        entity_act_c_blend_or_play(ctrl, 1, 0xD, ctrl->step_timer, 0x3C, 0.25f, 1);
        if (entity_act_c_blend_or_play(ctrl, 0, 0xD, ctrl->step_timer, 0x3C, 0.25f, 1) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
        }

        break;
    }
}
