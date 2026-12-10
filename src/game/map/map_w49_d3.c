/* Map stalker swim step and guardian initialization (0x0014B0F8 - 0x0014B338). */
#include "common.h"
#include "map/map_w49_d.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_w30_e_is_target_visible(ActorCtrl *ctrl);
extern f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 speed, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern void map_guardian_action_idle(ActorCtrl *ctrl);
extern void map_guardian_cleanup(ActorCtrl *ctrl);
extern void map_guardian_on_hit(ActorCtrl *ctrl);

s32 map_w49_d_stalker_swim_step(ActorCtrl *ctrl, ModelInstance *actor, s32 sync_sub) {
    s32 done;
    s32 anim_id;
    s32 step;
    s32 timer;

    done = 0;
    step = ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer;
    anim_id = (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) ? 0xA : 1;
    timer = ACTOR_WORK(ctrl, ActorWorkAim)->move_timer + 1;
    switch (step) {
    case 0:
        if (entity_w30_e_is_target_visible(ctrl) == 0) {
            return 1;
        }

        step = 1;
    /* fallthrough */
    case 1: {
        s32 anim_byte;

        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        anim_byte = (u8)anim_id;
        if (sync_sub != 0) {
            entity_act_c_blend_or_play(ctrl, 1, anim_byte, timer, 0x14, 0.08f, 0);
        }

        if (entity_act_c_blend_or_play(ctrl, 0, anim_byte, timer, 0x14, 0.08f, 0) != 0) {
            entity_w44_e_set_forward_velocity(ctrl, D_0035BDD8);
            step += 1;
        } else if (timer == 0xA) {
            func_0012F9C0(ctrl, 3);
        }
    } break;
    case 2:
        if (actor->bones[0].frame_timer < 0x1FU) {
            entity_w31_d_turn_toward_target(ctrl, 50.0f);
            entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BDDC, D_0035BDE0);
        } else if (entity_act_c_is_anim_finished(actor, 0, anim_id) != 0) {
            func_0012F9C0(ctrl, 4);
            step = 0;
            timer = 0;
            done = 1;
            ACTOR_WORK(ctrl, ActorWorkAim)->track_target ^= 1;
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = step;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = timer;

    return done;
}

void map_w49_d_guardian_init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xE, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 7, 0x19, 2);
    ctrl->on_hit_b = ctrl->on_hit_a = map_guardian_on_hit;
    ctrl->on_update = map_guardian_cleanup;
    entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
}
