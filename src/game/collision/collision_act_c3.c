/* Boss attached part idle, update, and hit callbacks (part 3: 0x00140918 - 0x00140A1F). */
#include "common.h"
#include "collision/collision_act_c.h"
#include "actor.h"
#include "game/collision.h"

extern s32 entity_act_d_is_past_anim_end(void *ctrl, s16 frame);
extern void entity_act_e_deactivate(void *ctrl);
extern void player_behav_copy_parent_bone(void *ctrl, void *target);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void func_001407F0(ActorCtrl *ctrl_a, ActorCtrl *ctrl_b);

void collision_act_c_part_idle(void) {}

void collision_act_c_part_update(ActorCtrl *ctrl, ModelInstance *actor) {
    ctrl->health = 0x7530;
    player_behav_copy_parent_bone(ctrl, actor);
    if ((ctrl->parent != NULL) && (ACTOR_STATUS_BITS(ctrl->parent) & 0xC00000)) {
        entity_act_e_deactivate(ctrl);
    }

    func_001407F0(ctrl, ctrl->parent);
}

void collision_act_c_part_on_hit(ActorCtrl *ctrl) {
    ActorCtrl *parent;

    entity_w31_d_queue_step_handler(ctrl, collision_act_c_part_idle);
    parent = ctrl->parent;
    if (!(parent->flags & 0x40)) {
        if (entity_act_d_is_past_anim_end(parent, ctrl->hit_damage) != 0) {
            if (ctrl->unk_60 != 0) {
                if (parent->on_hit_a != NULL) {
                    entity_w31_d_queue_step_handler(parent, parent->on_hit_a);
                }
            } else if (parent->on_hit_b != NULL) {
                entity_w31_d_queue_step_handler(parent, parent->on_hit_b);
            }
        }

        parent->hit_damage += ctrl->hit_damage;
    }
}
