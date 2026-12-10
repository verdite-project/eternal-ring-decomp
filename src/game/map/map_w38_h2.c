/* Enemy flyer ranged spit attack state (0x001486F0 - 0x0014889B). */
#include "common.h"
#include "map/map_w38_h.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_act_c_blend_or_play(
        void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller declares s32 return matching retail callsite; model_behav3.c uses void
extern void *entity_w44_e_spawn_aimed_bone_spell(
        void *ctrl, s32 effect_id, s32 param_a, s32 param_b);
extern s32 func_0012F9C0(void *ctrl, s32 channel);
extern void map_w43_a_flyer_hover(ActorCtrl *ctrl, ModelInstance *target);

void map_w38_h_flyer_spit_attack(ActorCtrl *ctrl, ModelInstance *target) {
    f32 recoil_dir[4];

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if ((entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->step_timer, 0x14, 0.25f, 0) != 0) &&
                (entity_act_c_is_anim_finished(target, 1, 0xA) != 0)) {
            func_0012F9C0(ctrl, 4);
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(4, 6);
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = 0;
            ctrl->step_timer = -1;
            ctrl->step_state += 1;
        }

        break;
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 40.0f);
        if (--ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer <= 0) {
            recoil_dir[0] = -target->world_mat[2][0];
            recoil_dir[1] = 1.0f;
            recoil_dir[2] = -target->world_mat[2][2];
            recoil_dir[3] = 0.0f;
            entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x96, 1, 3);
            if (--ACTOR_WORK(ctrl, ActorWorkAim)->action_timer <= 0) {
                ctrl->step_timer = 0;
                ctrl->step_state += 1;
            } else {
                ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = entity_rand_range(4, 7);
            }
        }

        break;
    case 2:
        if (ctrl->step_timer >= 0x14) {
            entity_w31_d_queue_step_handler(ctrl, map_w43_a_flyer_hover);
            ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = entity_rand_range(0x5A, 0x96);
        }

        break;
    }
}
