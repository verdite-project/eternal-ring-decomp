/* Map beholder initializer (0x00148F40 - 0x00148FF7). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"

extern void effect_free_voice_cb(MapW46ACtrl *ctrl);
extern void enemy_hover_orbit(MapW46ACtrl *ctrl, ModelInstance *target);
extern s32 entity_w31_d_queue_step_handler(MapW46ACtrl *ctrl, void *handler);
extern void entity_w44_e_set_forward_velocity(MapW46ACtrl *ctrl, f32 speed);
extern void map_beholder_on_extra(MapW46ACtrl *ctrl);
extern void map_beholder_on_hit(MapW46ACtrl *ctrl);
extern void map_beholder_set_hover_params(
        MapW46ACtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit);
extern void map_beholder_update_eye(MapW46ACtrl *ctrl, ModelInstance *actor);

void map_w46_a_beholder_init(MapW46ACtrl *ctrl) {
    ctrl->hover_vel_x = 0.0f;
    ctrl->hover_vel_y = 0.0f;
    map_beholder_set_hover_params(ctrl, D_0035BD98, D_0035BD9C, D_0035BDA0, D_0035BDA4);
    ctrl->on_update = map_beholder_update_eye;
    ctrl->on_hit_b = ctrl->on_hit_a = map_beholder_on_hit;
    ctrl->on_wake = map_beholder_on_extra;
    ctrl->on_die_fx = effect_free_voice_cb;
    ctrl->on_damage = map_w46_a_beholder_die_step;
    ctrl->flags |= 8;
    ctrl->sub_param = 0x50;
    entity_w44_e_set_forward_velocity(ctrl, 0.0f);
    ctrl->actor->bones[1].skip_anim = 1;
    entity_w31_d_queue_step_handler(ctrl, enemy_hover_orbit);
}
