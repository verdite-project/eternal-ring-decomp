/* Flyer entity initialization (0x00140AC0 - 0x00140B87). */
#include "common.h"
#include "collision/collision_w46_c.h"
#include "actor.h"

extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void player_flyer_on_hit(void *ctrl);
extern void player_flyer_on_die(void *ctrl);
extern void player_flyer_perch_wait(void *ctrl, void *target);
extern void func_001411E8(void);
extern void func_001414A0(void);

void collision_w46_c_flyer_init(CollisionW46CCtrl *ctrl) {
    ModelInstance *actor;
    f32 speed;

    ctrl->forward_speed = 0.0f;
    actor = ctrl->actor;
    ctrl->sight_range = 1000000.0f;
    ctrl->state_flags = (ctrl->state_flags | 8) & 0xFC;
    ctrl->hover_height = ctrl->init_hover_height;
    ctrl->phase = 0;
    ctrl->sub_phase = 0;
    ctrl->strafe_speed = 0.0f;
    ctrl->mode_id = 0x33;
    speed = ctrl->forward_speed;
    ctrl->on_die = ctrl->on_damage = player_flyer_on_hit;
    ctrl->on_step = player_flyer_on_die;
    ctrl->on_event = func_001411E8;
    ctrl->on_spawn = func_001414A0;
    if (actor->clip_dist == speed) {
        actor->clip_dist = 200000.0f;
    }

    ctrl->flyer_timer = 0x1E;
    entity_w44_e_set_forward_velocity(ctrl, speed);
    entity_w31_d_queue_step_handler(ctrl, player_flyer_perch_wait);
}
