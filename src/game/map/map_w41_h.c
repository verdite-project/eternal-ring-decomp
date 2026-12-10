/* Aerial flyer takeoff and hover/attack dispatch step handlers (0x0014E450 - 0x0014E740). */
#include "common.h"
#include "core/game.h"
#include "map/map_w41_h.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 mapobj_flyer_get_variant_idx(ActorCtrl *ctrl);
extern s32 mapobj_flyer_play_anim_a(ActorCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
// match: speed precedes flags in retail argument evaluation order
extern s32 mapobj_flyer_play_anim_b(ActorCtrl *ctrl, s8 anim_id, s32 blend, f32 speed, s32 flags);
extern void mapobj_flyer_roost_attack(ActorCtrl *ctrl, ModelInstance *actor);
extern void mapobj_flyer_set_goal_pos(ActorCtrl *ctrl, f32 pos_x, f32 pos_y, f32 pos_z);
extern void mapobj_flyer_set_orbit_goal(ActorCtrl *ctrl, f32 angle, f32 height, f32 radius);
extern s32 mapobj_flyer_steer_to_goal(ActorCtrl *ctrl, s32 check_anim);
extern void mapobj_flyer_swoop_attack(ActorCtrl *ctrl, ModelInstance *actor);

void map_w41_h_flyer_takeoff(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 anim_speed;

    switch (ctrl->step_state) {
    case 0:
        anim_speed = 1.0f;
        mapobj_flyer_play_anim_b(ctrl, 8, 1, anim_speed, 0);
        if (mapobj_flyer_play_anim_a(ctrl, 8, 1, 0, anim_speed) != 0) {
            func_0012F9C0(ctrl, 3);
            ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 1;
            ctrl->step_state += 1;
        }

        break;
    case 1:
        if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        anim_speed = 0.2f;
        entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 4, anim_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 4, anim_speed, 0) != 0) {
            ACTOR_WORK(ctrl, ActorWorkAim)->attack_active = 1;
            ctrl->velocity[0] = 0.0f;
            ctrl->velocity[1] = D_0035BEC8;
            ctrl->velocity[2] = 0.0f;
            ctrl->velocity[3] = 0.0f;
            ctrl->step_state += 1;
        }

        break;
    case 3:
        if (entity_act_c_is_anim_finished(actor, 1, 9) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);

            return;
        }

        break;
    case 4:
        if ((pad_buttons_held.raw & pad_buttons_pressed & 0x8000) != 0) {
            Vector_Copy(actor->pos, ctrl->anchor_pos);
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_takeoff);
        }

        break;
    }
}

void map_w41_h_flyer_hover(ActorCtrl *ctrl) {
    s32 target_band;

    if (mapobj_flyer_get_variant_idx(ctrl) == 6) {
        mapobj_flyer_set_orbit_goal(ctrl, 0.0f, 0.0f, 50.0f);
    } else {
        mapobj_flyer_set_goal_pos(
                ctrl, ctrl->anchor_pos[0], ctrl->anchor_pos[1] - 200.0f, ctrl->anchor_pos[2]);
    }

    target_band = mapobj_flyer_steer_to_goal(ctrl, 1);
    if (mapobj_flyer_play_anim_a(ctrl, 1, 0xF, 1, 0.2f) == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->attack_active = 1;

        return;
    }

    switch (target_band) {
    case 0:
    case 1:
        entity_w31_d_queue_step_handler(ctrl, mapobj_flyer_swoop_attack);
        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 < 0) {
            entity_w31_d_queue_step_handler(ctrl, mapobj_flyer_roost_attack);
        }

        break;
    case 3:
        if ((ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 < 0) &&
                (entity_act_d_rand_percent() < 0x14)) {
            entity_w31_d_queue_step_handler(ctrl, mapobj_flyer_roost_attack);
        }

        break;
    case 4:
        break;
    }
}
