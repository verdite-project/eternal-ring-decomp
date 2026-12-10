/* Wyvern boss sweep step handler (0x00156678 - 0x0015688F). */
#include "common.h"
#include "enemy/enemy_w37_j.h"
#include "actor.h"
#include "game/entity.h"
#include "game/enemy.h"

void enemy_w37_j_wyvern_sweep_step(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 i;
    s32 dir;
    s32 blend_frames;
    s32 saved_turns;

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 1;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[2] = 0x3E7;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = entity_rand_range(3, 4);
        blend_frames = entity_rand_range(0xE, 0x12);
        saved_turns = ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1] = blend_frames;
        if (saved_turns > 0) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] = saved_turns;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1] = blend_frames - 3;
            ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count = 0;
        }

        ctrl->step_state = 1;
    /* fall through */
    case 1:
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]--;
        for (i = 0; i < 5; i++) {
            dir = entity_rand_range(0, 2) - 1;
            if (dir != ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[2]) {
                break;
            }
        }

        ctrl->step_state = 2;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[2] = dir;
        ACTOR_WORK(ctrl, ActorWorkLinked)->offset_y = ((D_0035C0FC * PI) / 180.0f) * (f32)dir;
    /* fall through */
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer,
                    (s16)ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[1], 0, 0.3f) != 0) {
            Actor_PlaySfx(ctrl, 4);
            ctrl->step_timer = 0;
            ctrl->step_state = 3;
        }

        break;
    case 3:
        if (actor->bones[11].frame_timer == 5) {
            enemy_w46_d_wyvern_spawn_breath(ctrl, actor);
        }

        if (entity_act_c_is_anim_finished(actor, 1, 0xA) != 0) {
            if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] > 0) {
                ctrl->step_state = 1;
                ctrl->step_timer = 0;
            } else {
                ACTOR_WORK(ctrl, ActorWorkLinked)->offset_y = 0.0f;
                ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] = entity_rand_range(0x1E, 0x3C);
                entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
            }
        }

        entity_act_h_ease_f32_clamped(
                &ACTOR_WORK(ctrl, ActorWorkLinked)->offset_x, 1.0f, 0.4f, 1.0f);
        break;
    }
}
