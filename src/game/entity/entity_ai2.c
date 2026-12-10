/* Entity sentinel AI spawn wait, idle/attack, pursue, and update handlers. */
#include "common.h"
#include "entity/entity_ai.h"
#include "math/vu0.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

// match: caller passes s32 args and ignores return value to match original codegen
extern void *entity_w30_e_spawn_aimed_spell_at_offset(
        ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 unk_a, f32 unk_b);
// match: caller passes target pos and volume ignored by entity_alloc_voice
extern u8 entity_alloc_voice(ActorCtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 entity_act_d_has_parent_id(ActorCtrl *ctrl, s32 entity_id);

void entity_sentinel_spawn_wait(ActorCtrl *ctrl, ModelInstance *target) {
    if (entity_act_d_has_parent_id(ctrl, 0x2E) == 0 || ctrl->parent->active != 0) {
        ctrl->flags &= ~4;
        entity_alloc_voice(ctrl, 2, 1, target->pos, 2500.0f);
        entity_w31_d_call_step_handler(ctrl, entity_sentinel_idle_or_attack);
    } else {
        ctrl->flags |= 4;
    }
}

void entity_sentinel_idle_or_attack(ActorCtrl *ctrl, ModelInstance *target) {
    f32 pos[4];
    f32 fx_a;
    f32 fx_b;

    switch (ctrl->step_state) {
    case 0:
        entity_ai_set_sub_action(ctrl, entity_sentinel_pursue_action);
        ctrl->step_timer = 0;
        ctrl->wait_timer = entity_rand_range((s32)D_0035C05C, (s32)D_0035C060);
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        if (ctrl->step_timer > ctrl->wait_timer) {
            entity_ai_set_sub_action(ctrl, (EntityAiSubActionFn)entity_sentinel_stop_move);
            ctrl->step_state++;
            ctrl->step_timer = 0;
            ctrl->wait_timer = (s32)D_0035C064;
        }

        break;
    case 2:
        if (ctrl->step_timer > ctrl->wait_timer) {
            Vector_Copy(pos, target->pos);
            pos[1] -= 45.0f;
            fx_a = entity_act_h_rand_signed_range_f32(0.0f, 30.0f);
            fx_b = entity_act_h_rand_signed_range_f32(0.0f, 0.0f);
            entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0xAF, 0, pos, fx_a, fx_b);
            ctrl->step_state = 0;
        }

        break;
    }
}

void entity_sentinel_pursue_action(ActorCtrl *ctrl, ModelInstance *target) {
    f32 delta[4];
    s32 action_state;
    s32 action_timer;

    Vector_Subtract(delta, ctrl->target_pos, target->pos);
    action_state = ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5];
    action_timer = ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6];
    switch (action_state) {
    case 0:
        entity_ai_aim_at_target(ctrl, target, D_0035C058);
        if (0.0f < delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) {
            action_state = 1;
        }

        break;
    case 1:
        if (0.0f < delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) {
            entity_ai_aim_at_target(ctrl, target, D_0035C054);
        } else {
            action_timer = 0;
            action_state = 2;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] =
                    entity_rand_range((s32)D_0035C044, (s32)D_0035C048);
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, D_0035C058);
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] < action_timer) {
            entity_sentinel_advance_offset(ctrl);
            action_timer = 0;
            action_state = 3;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] =
                    entity_rand_range((s32)D_0035C04C, (s32)D_0035C050);
        }

        break;
    case 3:
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] < action_timer) {
            action_state = 0;
        }

        break;
    }

    entity_w31_d_move_forward_xz_velocity(ctrl, D_0035C03C, D_0035C040);
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = action_state;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = action_timer;
}

void entity_sentinel_stop_move(ActorCtrl *ctrl) {
    entity_w31_d_scale_velocity_and_move(ctrl, D_0035C068);
}

void entity_sentinel_nop(void) {}

void entity_sentinel_update(ActorCtrl *ctrl, ModelInstance *actor) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6]++;
    ((EntityAiSubActionFn)ACTOR_WORK(ctrl, ActorWorkLinked)->sub_action)(ctrl, actor);
    entity_clamp_arena_pos(actor);
}
