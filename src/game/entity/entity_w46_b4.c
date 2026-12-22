/* Hit callback resetting status flags and health (0x00134718 - 0x00134730). */
#include "common.h"
#include "entity/entity_w46_b.h"
#include "actor.h"
#include "game/entity.h"

void entity_w46_b_on_hit_reset_hp(ActorCtrl *ctrl, ModelInstance *actor) {
    ctrl->motion.fields.flags = 0;
    ctrl->health = actor->data->init_hp;
    entity_act_e_dispatch_actor_action(ctrl);
}
