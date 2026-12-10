#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

void Wyvern_FlyToGoalAndLand(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorWorkWyvernLand *work = ACTOR_WORK(ctrl, ActorWorkWyvernLand);
    f32 target[4];

    switch (ctrl->step_state) {
    case 0:
        work->wings_folded = 0;
        work->fold_timer = 0;
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) < (D_0035C110 * PI) / 180.0f) {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            ctrl->step_state = 3;
        } else {
            enemy_wyvern_reset_swim(ctrl);
            ctrl->step_state = 1;
        }

        break;
    case 1:
        target[0] = work->goal_x;
        target[1] = work->goal_y;
        target[2] = work->goal_z;
        target[3] = 0.0f;
        if (enemy_wyvern_step_swim(ctrl, target, 1) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state = 3;
        }

        break;
    case 2:
        break;
    case 3:
        ctrl->step_timer = 0;
        ctrl->step_state = 4;
    /* fall through */
    case 4:
        if (entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 10, 0.3f, 0) != 0 &&
                work->wings_folded != 0) {
            ctrl->actor->anim_flags |= 2;
            Actor_PlayAnim(actor, 1, 9, 0);
            Actor_PlayAnim(actor, 0, 9, 0);
            work->track_target = 1;
            ctrl->step_state = 5;
            work->hit_done = 0;
        }

        break;
    case 5:
        if (work->hit_done == 0) {
            if (entity_try_apply(ctrl, 0) != 0) {
                work->hit_done = 1;
            }
        }

        if (entity_act_c_is_anim_finished(actor, 0, 9) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w41_e_wyvern_combo_step);

            return;
        }

        if (actor->bones->frame_timer == 11) {
            Actor_PlaySfx(ctrl, 3);
            /* retail passes the actor to the empty stub */
            CALL_UNPROTOTYPED(void, enemy_wyvern_nop, (ModelInstance *))(actor);
        }

        break;
    case 6:
        if (ctrl->step_timer >= 7) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w41_e_wyvern_combo_step);

            return;
        }

        break;
    }

    if (ctrl->step_state < 5) {
        work->fold_timer++;
        if (entity_act_c_blend_or_play(ctrl, 1, 8, work->fold_timer, D_0035C10C, D_0035C108, 0) !=
                0) {
            work->wings_folded = 1;
        }

        work->track_target = 0;
        entity_act_c_blend_or_play(ctrl, 3, 8, work->fold_timer, D_0035C10C, D_0035C108, 0);
    }
}
