/* Enemy flyer initializer (0x00148360 - 0x001483E3). */
#include "common.h"
#include "map/map_w46_a.h"
#include "actor.h"

extern void enemy_flyer_idle(ActorCtrl *ctrl);
extern void enemy_flyer_on_hit(ActorCtrl *ctrl);
extern void enemy_flyer_on_wake(ActorCtrl *ctrl);
extern void enemy_flyer_pause(ActorCtrl *ctrl);
extern void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);

void map_w46_a_flyer_init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = enemy_flyer_on_hit;
    ctrl->unk_F8 = enemy_flyer_on_wake;
    ctrl->on_update = enemy_flyer_pause;
    ctrl->flags |= 8;
    entity_set_part_flag(ctrl->actor, 4, 2);
    entity_set_part_flag(ctrl->actor, 5, 2);
    entity_w31_d_queue_step_handler(ctrl, enemy_flyer_idle);
}
