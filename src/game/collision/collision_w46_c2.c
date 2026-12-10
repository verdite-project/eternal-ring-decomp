/* Flyer entity initialization (0x00140AC0 - 0x00140B87). */
#include "common.h"
#include "collision/collision_w46_c.h"
#include "actor.h"
#include "game/enemy.h"

extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void player_flyer_on_hit(void *ctrl);
extern void player_flyer_on_die(void *ctrl);
extern void player_flyer_perch_wait(void *ctrl, void *target);

void collision_w46_c_flyer_init(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 speed;

    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = 0.0f;
    actor = ctrl->actor;
    ctrl->sight_range = 1000000.0f;
    ctrl->flags = (ctrl->flags | 8) & 0xFC;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = ctrl->anchor_pos[1];
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0x33;
    speed = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0];
    ctrl->on_hit_b = ctrl->on_hit_a = player_flyer_on_hit;
    ctrl->on_damage = player_flyer_on_die;
    ctrl->on_alert = func_001411E8;
    ctrl->on_update = func_001414A0;
    if (actor->clip_dist == speed) {
        actor->clip_dist = 200000.0f;
    }

    ACTOR_AUX(ctrl, ActorAuxEvent)->flyer_timer = 0x1E;
    entity_w44_e_set_forward_velocity(ctrl, speed);
    entity_w31_d_queue_step_handler(ctrl, player_flyer_perch_wait);
}
