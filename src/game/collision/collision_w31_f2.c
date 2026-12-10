/* Collision entity behavior initialization (0x0013D5D0 - 0x0013D687). */
#include "common.h"
#include "collision/collision_w31_f.h"
#include "game/map_object.h"
#include "actor.h"

extern void effect_free_voice_cb(ActorCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void collision_w47_i_part_idle(ActorCtrl *ctrl);

void collision_w31_f_init_ctrl(ActorCtrl *ctrl) {
    f32 clip_dist;
    f32 actor_clip_dist;

    clip_dist = 350.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    actor_clip_dist = ctrl->actor->clip_dist;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    if (actor_clip_dist != ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1]) {
        clip_dist = actor_clip_dist;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = clip_dist;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = clip_dist * TWO_PI;
    ctrl->on_default_mode = mapobj_behav_get_default_mode;
    ctrl->on_hit_a = collision_w31_f_on_hit;
    ctrl->on_hit_b = collision_w31_f_on_hit;
    ctrl->unk_E0 = effect_free_voice_cb;
    ctrl->on_damage = collision_w31_f_on_damage;
    ctrl->on_update = collision_w31_f_step_update;
    collision_w31_f_init_parts(ctrl);
    entity_w31_d_queue_step_handler(ctrl, collision_w47_i_part_idle);
}
