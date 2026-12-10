/* Enemy hit reaction and orbit/strafe helpers (0x00147D88 - 0x00147F77). */
#include "common.h"
#include "core/game.h"
#include "enemy/enemy_behav.h"
#include "actor.h"

extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_play_sfx(void *ctrl, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume);
extern s32 entity_play_sfx_1c6(void *ctrl);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 effect_burst_run(void *ctrl, void *target);
extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_act_e_deactivate(void *ctrl);
extern s32 map_w39_g_idle_step(ActorCtrl *ctrl, void *actor);

void enemy_behav_step_sub(ActorCtrl *ctrl, ModelInstance *target) {
    entity_act_c_step_ctrl(ctrl, target);
}

void enemy_behav_recover_push(ActorCtrl *ctrl) {
    ctrl->flags &= ~8;
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w39_g_idle_step);
    }
}

void enemy_behav_hit_react(ActorCtrl *ctrl, ModelInstance *target) {
    if (ctrl->step_state == 0) {
        ctrl->flags &= ~8;
        entity_play_sfx(ctrl, 0xBD2, 0x7F, 0, 2500.0f);
        ctrl->step_state += 1;
    }

    if (entity_motion_op_b890(ctrl, 2, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
        if (entity_motion_op_ba30(target, 2) != 0) {
            entity_act_e_deactivate(ctrl);
        } else if (target->bones[0].frame_timer == (s32)D_0035BD70) {
            entity_play_sfx_1c6(ctrl);
        }
    }
}

void enemy_behav_burst_die(ActorCtrl *ctrl, ModelInstance *target) {
    effect_burst_run(ctrl, target);
}

s32 enemy_check_strafe_input(ActorCtrl *ctrl) {
    f32 dir;

    if (!(pad_buttons_held.raw & 0x20)) {
        dir = (pad_buttons_held.raw & 0x80) ? -1.0f : 0.0f;
    } else {
        dir = 1.0f;
    }

    return (ACTOR_WORK(ctrl, ActorWorkAim)->move_speed * dir) > 0.0f;
}

void enemy_set_orbit_dir(ActorCtrl *ctrl, f32 dir) {
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = dir;
    if (dir == 1.0f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0xC;
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0xD;
    } else if (dir == -1.0f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0xE;
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0xF;
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0xD;
    }
}
