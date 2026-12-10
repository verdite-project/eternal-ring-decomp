#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/entity.h"

void Actor_AttachChild(ActorCtrl *parent, ActorCtrl *child) {
    ActorCtrl *node;

    if (parent->child == NULL) {
        parent->child = child;

        return;
    }

    for (node = parent->child; node->sibling != NULL; node = node->sibling) {
        if (node == child || node->child == child) {
            return;
        }
    }

    if (node != child) {
        node->sibling = child;
    }
}

INCLUDE_ASM(func_00131930);

void Actor_Update(ActorCtrl *ctrl) {
    void *handler;
    ActorEventFn on_update;
    ActorEventFn on_event;

    if (ctrl->spell_mark != 0) {
        if (ctrl->spell_mark != 0xFFFF) {
            ctrl->spell_mark--;
        }

        if (ctrl->spell_mark != 0) {
            return;
        }

        ctrl->mark_expired = 1;
    }

    if (ctrl->part_vals[7] > 0) {
        return;
    }

    if (ctrl->health <= 0 && !(ctrl->flags & 0x40)) {
        ctrl->flags |= 0x40;
        ACTOR_ACTION_BITS(ctrl) |= (u64)0x8000 << 34;
        entity_w31_d_queue_step_handler(ctrl, ctrl->on_damage);
    } else if ((ctrl->unk_60 | ctrl->mark_expired) != 0 &&
               (ACTOR_ACTION_BITS(ctrl) & ((u64)0xC000 << 35)) == ((u64)0x8000 << 35)) {
        if (ctrl->spell_rank != 0 || entity_act_d_is_past_anim_end(ctrl, ctrl->hit_damage) != 0) {
            if (ctrl->unk_60 != 0) {
                handler = ctrl->on_hit_a;
            } else {
                handler = ctrl->on_hit_b;
            }

            if (handler != NULL) {
                entity_w31_d_queue_step_handler(ctrl, handler);
            }
        } else {
            on_event = ctrl->unk_F8;
            if (on_event != NULL) {
                on_event(ctrl, ctrl->actor);
            }
        }
    }

    ctrl->step_timer++;
    if (ctrl->part_vals[4] != 0) {
        ctrl->target_pos = ctrl->target_a;
        ctrl->target_rot = ctrl->cam_rot;
    }

    actor_step_modes[ctrl->step_mode](ctrl, ctrl->actor);
    while (ctrl->actor->rot[0] > PI) {
        ctrl->actor->rot[0] -= TWO_PI;
    }

    on_update = ctrl->on_update;
    while (ctrl->actor->rot[0] < -PI) {
        ctrl->actor->rot[0] += TWO_PI;
    }

    while (ctrl->actor->rot[1] > PI) {
        ctrl->actor->rot[1] -= TWO_PI;
    }

    while (ctrl->actor->rot[1] < -PI) {
        ctrl->actor->rot[1] += TWO_PI;
    }

    while (ctrl->actor->rot[2] > PI) {
        ctrl->actor->rot[2] -= TWO_PI;
    }

    while (ctrl->actor->rot[2] < -PI) {
        ctrl->actor->rot[2] += TWO_PI;
    }

    if (on_update != NULL) {
        on_update(ctrl, ctrl->actor);
    }
}
