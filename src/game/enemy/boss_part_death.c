#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void BossPart_KillParent(ActorCtrl *ctrl) {
    ActorCtrl *parent;

    parent = ctrl->parent;
    if (!(parent->motion.fields.flags & 0x40)) {
        parent->motion.fields.flags |= 0x40;
        parent->sub_flag_b = 1;
        entity_w31_d_queue_step_handler(parent, parent->on_damage);
        entity_act_e_deactivate(ctrl);
    }
}
