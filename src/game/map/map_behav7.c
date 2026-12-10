/* Map lurker step-turn state handler. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_lerp_actor_yaw(
        ActorCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void func_00149EE8(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_0014A238(ActorCtrl *ctrl, ModelInstance *actor);

void map_lurker_action_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;
    f32 angle;
    f32 wrapped;
    f32 delta;

    if (ctrl->step_state == 0) {
        ctrl->step_state += 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
    }

    if (entity_w41_b_set_band_step_handler(
                ctrl, map_lurker_action_attack, func_0014A238, NULL, NULL, NULL) != 0) {
        return;
    }

    speed = 0.2f;
    entity_act_c_blend_or_play(ctrl, 1, 0xE, ctrl->step_timer, 6, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 6, speed, 0) != 0) {
        angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        wrapped = angle - ((s32)(angle / TWO_PI) * TWO_PI);
        delta = entity_act_h_wrap_angle_diff(
                wrapped - PI, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer += 1;
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->action_timer, 0x14,
                    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], delta) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, func_0014A238,
                    func_0014A500, func_00149EE8, map_lurker_action_idle);
        }
    }
}
