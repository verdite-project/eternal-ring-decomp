/* Map beholder initializer (0x00148F40 - 0x00148FF7). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"

extern void effect_free_voice_cb(ActorCtrl *ctrl);
extern void enemy_hover_orbit(ActorCtrl *ctrl, ModelInstance *target);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void entity_w44_e_set_forward_velocity(ActorCtrl *ctrl, f32 speed);
extern void map_beholder_on_extra(ActorCtrl *ctrl);
extern void map_beholder_on_hit(ActorCtrl *ctrl);
extern void map_beholder_set_hover_params(
        ActorCtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit);
extern void map_beholder_update_eye(ActorCtrl *ctrl, ModelInstance *actor);

void map_w46_a_beholder_init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = 0.0f;
    map_beholder_set_hover_params(ctrl, D_0035BD98, D_0035BD9C, D_0035BDA0, D_0035BDA4);
    ctrl->on_update = map_beholder_update_eye;
    ctrl->on_hit_b = ctrl->on_hit_a = map_beholder_on_hit;
    ctrl->unk_F8 = map_beholder_on_extra;
    ctrl->unk_E0 = effect_free_voice_cb;
    ctrl->on_damage = map_w46_a_beholder_die_step;
    ctrl->flags |= 8;
    ACTOR_AUX(ctrl, ActorAuxParam)->sub_param = 0x50;
    entity_w44_e_set_forward_velocity(ctrl, 0.0f);
    ctrl->actor->bones[1].skip_anim = 1;
    entity_w31_d_queue_step_handler(ctrl, enemy_hover_orbit);
}
