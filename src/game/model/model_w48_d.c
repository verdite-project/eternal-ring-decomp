/* Model charge attack state handler (0x001361B0 - 0x001363BF). */
#include "common.h"
#include "model/model_w48_d.h"
#include "actor.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/model.h"

// match: entity_ops.h omits trailing f32 volume parameter passed implicitly in $f12
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 func_0012C208(ActorCtrl *ctrl, s32 mode);

void model_w48_d_charge_attack(ActorCtrl *ctrl, ModelInstance *target) {
    f32 *effect_pos;

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_move_forward_xz_velocity(ctrl, 0.4f, 2.0f);
        if (entity_act_c_blend_or_play(ctrl, 1, 0x10, ctrl->step_timer, 0x3C, 0.05f, 0) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
            entity_w44_e_set_forward_velocity(ctrl, D_0035B9F4);
            entity_alloc_voice(ctrl, 3, 0x7F, target->pos, D_0035BA00);
            ctrl->step_state += 1;
        }

        break;
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, 0x11, ctrl->step_timer, 4, 0.2f, 0);
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer -= 1;
        if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer < 0) {
            if ((entity_ctrl_dist_xz_to_target(ctrl) <= (target->radius + D_001FF46C[0] + 5.0f)) &&
                    (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 1.2217306f)) {
                if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) {
                    func_0012C208(ctrl, 3);
                    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0xC;
                } else {
                    func_0012C208(ctrl, 4);
                    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 6;
                }

                shockwave_spawn(0, target->pos, target->rot, 0x1E, 30.0f, 1024.0f);
                ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag += 1;
            }
        }

        if (entity_w31_d_scale_velocity_and_move(ctrl, D_0035B9F8) <= D_0035B9FC) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
            entity_free_voice(ctrl, 1);
        }

        if ((ctrl->step_timer & 7) == 0) {
            effect_pos = target->pos;
            if (effect_is_within_arena(effect_pos) != 0) {
                entity_spawn_effect_simple(0x19, effect_pos, target->rot);
            }
        }

        break;
    }
}
