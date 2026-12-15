#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/effect.h"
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

void Actor_InitCtrl(ActorCtrl *ctrl, ModelInstance *actor, s32 entity_id) {
    ActorData *data;
    ActorInfo *info;
    s32 i;
    f32 zero;

    data = actor->data;
    info = actor->info;
    actor->ctrl = ctrl;
    for (i = 0; i < actor->part_count; i++) {
        actor->bones[i].skip_anim = 0;
        actor->bones[i].keyframe_idx = 0;
        actor->bones[i].anim_id = 0;
        actor->bones[i].frame_timer = 0;
        actor->bones[i].channel_mask = 1;
    }

    for (i = 0; (u32)i < sizeof(actor->channel_anims); i++) {
        actor->channel_anims[i] = 0xFF;
    }

    actor->anim_flags = 1;
    actor->loop_mask = 1;
    if (data->tune_scale != 0.0f) {
        actor->tune_scale = data->tune_scale;
    }

    ctrl->active = 1;
    ctrl->entity_id = entity_id;
    ctrl->actor = actor;
    ctrl->motion.fields.flags = 0;
    for (i = 0; (u32)i < sizeof(ctrl->voice_id); i++) {
        ctrl->voice_id[i] = 0x50;
    }

    for (i = 0; (u32)i < 10; i++) {
        ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[i][0] = 0x7F;
        ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[i][1] = 0x3C;
    }

    Memory_ZeroWords(ctrl->work, 2);
    Memory_ZeroWords(ctrl->work + 8, 8);
    Memory_ZeroWords(ctrl->work + 40, 8);
    ctrl->wait_timer = 0;
    ctrl->gravity = 0.9f;
    ctrl->sub_flag_a = 1;
    ctrl->sub_flag_b = 0;
    ctrl->unk_76_2 = 1;
    ctrl->push_scale = 1.0f;
    ctrl->sight_range = 0.0f;
    ctrl->on_update = entity_act_c_step_ctrl;
    ctrl->on_damage = effect_burst_trigger;
    ctrl->motion.fields.step_mode = 0;
    ctrl->step_timer = 0;
    ctrl->step_state = 0;
    ctrl->spell_mark = 0;
    ctrl->step_fn = NULL;
    ctrl->prev_step_fn = NULL;
    ctrl->on_hit_a = NULL;
    ctrl->on_hit_b = NULL;
    ctrl->on_weapon_hit = NULL;
    ctrl->on_check_guard = NULL;
    ctrl->on_in_range = NULL;
    ctrl->unk_E0 = NULL;
    ctrl->unk_F8 = NULL;
    ACTOR_AUX(ctrl, ActorAuxEvent)->event_fn = NULL;
    ctrl->on_alert = NULL;
    zero = ctrl->sight_range;
    if (actor->radius == zero) {
        actor->radius = data->radius;
    }

    if (actor->height == zero) {
        actor->height = data->height;
    }

    if (data->unk_08 & 2) {
        ctrl->motion.fields.flags &= ~2;
    } else {
        ctrl->motion.fields.flags |= 2;
    }

    if (data->unk_08 & 1) {
        ctrl->motion.fields.flags &= ~1;
    } else {
        ctrl->motion.fields.flags |= 1;
    }

    ACTOR_WORK(ctrl, ActorWorkSpawnY)->spawn_y = info->pos[1];
    Vector_Copy(actor->pos, info->pos);
    Vector_Copy(actor->rot, info->rot);
    Vector_Copy(actor->scale, info->base_scale);
    actor->scale[3] = 0.0f;
    Vector_Copy(ctrl->anchor_pos, ctrl->actor->pos);
    ctrl->velocity[0] = 0.0f;
    ctrl->velocity[1] = 0.0f;
    ctrl->velocity[2] = 0.0f;
    ctrl->velocity[3] = 0.0f;
    ctrl->health = data->init_hp;
    ctrl->target_range = entity_target_ranges[entity_id];
    if (0.001f <= info->far_threshold) {
        ctrl->target_range.thresholds[3] = info->far_threshold;
    }

    ctrl->target_a[0] = 0.0f;
    ctrl->target_a[1] = 0.0f;
    ctrl->target_a[2] = 0.0f;
    ctrl->target_a[3] = 0.0f;
    ctrl->cam_rot[0] = 0.0f;
    ctrl->cam_rot[1] = 0.0f;
    ctrl->cam_rot[2] = 0.0f;
    ctrl->cam_rot[3] = 0.0f;
    ctrl->target_pos = game_camera.pos;
    ctrl->target_rot = game_camera.rot;
    entity_w31_d_queue_step_handler(ctrl, entity_start_steps[ctrl->entity_id]);
}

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

    if (ctrl->status_timers[7] > 0) {
        return;
    }

    if (ctrl->health <= 0 && !(ctrl->motion.fields.flags & 0x40)) {
        ctrl->motion.fields.flags |= 0x40;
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
    if (ctrl->status_timers[4] != 0) {
        ctrl->target_pos = ctrl->target_a;
        ctrl->target_rot = ctrl->cam_rot;
    }

    actor_step_modes[ctrl->motion.fields.step_mode](ctrl, ctrl->actor);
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
