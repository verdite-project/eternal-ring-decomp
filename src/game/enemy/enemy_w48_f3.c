/* Enemy caster attack B and spell handlers (0x001543B0 - 0x00154693). */
#include "common.h"
#include "enemy/enemy_w48_f.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void enemy_w48_f_caster_attack_b(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0] =
                (ACTOR_WORK(ctrl, ActorWorkLinked)->phase != 0) ? 9 : 0xC;
        ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub_b = 0;
    /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 15.0f);
        if (entity_act_c_blend_channels(ctrl, 3,
                    (u8)ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0], ctrl->step_timer,
                    (s16)D_0035C090, 0, D_0035C094) != 0) {
            func_0012F9C0(ctrl, 2);
            entity_w44_e_set_forward_velocity(ctrl, D_0035C098);
            ctrl->step_state++;
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub_b == 0 &&
                func_0012FC38(ctrl, 1, 1, 0x14) != 0) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub_b = 1;
        }

        if (actor->bones[0].frame_timer < 0x12U) {
            entity_w31_d_move_forward_xz_velocity(ctrl, D_0035C09C, D_0035C0A0);
        }

        if (entity_act_c_is_anim_finished(
                    actor, 0, ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[0]) != 0) {
            ctrl->step_timer = 0;
            ACTOR_WORK(ctrl, ActorWorkLinked)->phase ^= 1;
            ctrl->step_state++;
            ctrl->wait_timer = (s16)D_0035C0A4;
        }

        break;
    case 3:
        if (ctrl->step_timer > ctrl->wait_timer) {
            entity_w41_b_set_band_step_handler(ctrl, entity_caster_attack_a,
                    enemy_w48_f_caster_attack_b, enemy_w48_f_caster_spell,
                    enemy_w48_f_caster_decide, (EnemyW48FStepFn)entity_caster_idle);
        }

        break;
    }
}

void enemy_w48_f_caster_spell(ActorCtrl *ctrl, ModelInstance *actor) {
    (void)actor;
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if (entity_act_c_blend_channels(
                    ctrl, 3, 0xA, ctrl->step_timer, (s16)D_0035C0C4, 0, D_0035C0C8) != 0) {
            func_0012F9C0(ctrl, 4);
            entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x99, 2, 0xF);
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        if (ctrl->step_timer >= 0x1F) {
            entity_w41_b_set_band_step_handler(ctrl, entity_caster_attack_a,
                    enemy_w48_f_caster_attack_b, enemy_w48_f_caster_decide,
                    enemy_w48_f_caster_decide, (EnemyW48FStepFn)entity_caster_idle);
        }

        break;
    }
}
