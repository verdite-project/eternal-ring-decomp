#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/entity.h"
#include "game/enemy.h"
#include "game/math.h"

f32 orb_child_speed = 0.4f;
f32 orb_child_max_speed = 13.5f;
f32 orb_child_turn_min_frames = 3.0f;
f32 orb_child_turn_max_frames = 12.0f;
f32 orb_child_offset_min_frames = 110.0f;
f32 orb_child_offset_max_frames = 140.0f;
f32 orb_child_pursuit_turn_rate = 4.0f;
f32 orb_child_aim_turn_rate = 10.0f;
f32 orb_child_pursuit_min_frames = 180.0f;
f32 orb_child_pursuit_max_frames = 210.0f;
f32 orb_child_cast_delay = 40.0f;
f32 orb_child_brake_factor = 0.75f;

static OrbChildOffset orb_child_offsets[4] = { { -300.0f, -250.0f }, { -300.0f, 0.0f },
    { 300.0f, -250.0f }, { 300.0f, 0.0f } };

static OrbChildOffsetSlot orb_child_offset_slot = ORB_CHILD_OFFSET_UNSET;

static void OrbChild_SetMotion(ActorCtrl *ctrl, ActorEventFn action_fn);
static void OrbChild_WaitForParent(ActorCtrl *ctrl, ModelInstance *target);
static void OrbChild_RunAttackCycle(ActorCtrl *ctrl, ModelInstance *target);
static void OrbChild_PursueTarget(ActorCtrl *ctrl, ModelInstance *target);
static void OrbChild_Brake(ActorCtrl *ctrl, ModelInstance *target);
static void OrbChild_Idle(ActorCtrl *ctrl, ModelInstance *target);
static s32 OrbChild_CheckSpellOwner(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit);
static void OrbChild_Update(ActorCtrl *ctrl, ModelInstance *actor);
static void OrbChild_RecoverFromHit(ActorCtrl *ctrl);
static void OrbChild_ShrinkOnDeath(ActorCtrl *ctrl, ModelInstance *actor);
static void OrbChild_AdvanceOffset(ActorCtrl *ctrl);

void OrbChild_Init(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 offset[4];

    orb_child_offset_slot = (orb_child_offset_slot + 1) & 3;
    ACTOR_WORK(ctrl, ActorWorkLinked)->turn_count = 0;
    actor = ctrl->actor;
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = orb_child_offset_slot;
    OrbChild_AdvanceOffset(ctrl);
    if (entity_act_d_has_parent_id(ctrl, 0x2E)) {
        offset[0] = ACTOR_WORK(ctrl, ActorWorkLinked)->offset_x;
        offset[1] = ACTOR_WORK(ctrl, ActorWorkLinked)->offset_y;
        offset[2] = 0.0f;
        offset[3] = 0.0f;
        Vector_Copy(ctrl->anchor_pos, ctrl->parent->anchor_pos);
        Vector_Copy(actor->rot, ctrl->parent->actor->rot);
        entity_actor_calc_local_delta(actor->pos, ctrl->actor, offset);
        Vector_Add(actor->pos, actor->pos, ctrl->anchor_pos);
    } else if (current_stage_id == 0x17) {
        return;
    }

    ctrl->on_update = OrbChild_Update;
    ctrl->on_check_guard = OrbChild_CheckSpellOwner;
    ctrl->on_hit_b = ctrl->on_hit_a = OrbChild_RecoverFromHit;
    ctrl->on_damage = OrbChild_ShrinkOnDeath;
    ctrl->motion.fields.flags |= 8;
    ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = NULL;
    entity_w44_e_set_forward_velocity(ctrl, 1.0f);
    entity_ai_aim_at_target(ctrl, ctrl->actor, 1.0f);
    entity_w31_d_queue_step_handler(ctrl, OrbChild_WaitForParent);
    OrbChild_SetMotion(ctrl, OrbChild_Idle);
}

static void OrbChild_WaitForParent(ActorCtrl *ctrl, ModelInstance *target) {
    if (entity_act_d_has_parent_id(ctrl, 0x2E) == 0 || ctrl->parent->active != 0) {
        ctrl->motion.fields.flags &= ~4;
        entity_alloc_voice(ctrl, 2, 1, target->pos, 2500.0f);
        entity_w31_d_call_step_handler(ctrl, OrbChild_RunAttackCycle);
    } else {
        ctrl->motion.fields.flags |= 4;
    }
}

static void OrbChild_RunAttackCycle(ActorCtrl *ctrl, ModelInstance *target) {
    f32 pos[4];
    f32 vertical_offset;
    f32 horizontal_offset;

    switch (ctrl->step_state) {
    case 0:
        OrbChild_SetMotion(ctrl, OrbChild_PursueTarget);
        ctrl->step_timer = 0;
        ctrl->wait_timer = entity_rand_range(
                (s32)orb_child_pursuit_min_frames, (s32)orb_child_pursuit_max_frames);
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        if (ctrl->step_timer > ctrl->wait_timer) {
            OrbChild_SetMotion(ctrl, OrbChild_Brake);
            ctrl->step_state++;
            ctrl->step_timer = 0;
            ctrl->wait_timer = (s32)orb_child_cast_delay;
        }

        break;
    case 2:
        if (ctrl->step_timer > ctrl->wait_timer) {
            Vector_Copy(pos, target->pos);
            pos[1] -= 45.0f;
            vertical_offset = entity_act_h_rand_signed_range_f32(0.0f, 30.0f);
            horizontal_offset = entity_act_h_rand_signed_range_f32(0.0f, 0.0f);
            Actor_SpawnSpellAtTargetOffset(ctrl, 0xAF, 0, pos, vertical_offset, horizontal_offset);
            ctrl->step_state = 0;
        }

        break;
    }
}

static void OrbChild_PursueTarget(ActorCtrl *ctrl, ModelInstance *target) {
    f32 delta[4];
    s32 action_state;
    s32 action_timer;

    Vector_Subtract(delta, ctrl->target_pos, target->pos);
    action_state = ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5];
    action_timer = ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6];
    switch (action_state) {
    case 0:
        entity_ai_aim_at_target(ctrl, target, orb_child_aim_turn_rate);
        if (0.0f < delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) {
            action_state = 1;
        }

        break;
    case 1:
        if (0.0f < delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) {
            entity_ai_aim_at_target(ctrl, target, orb_child_pursuit_turn_rate);
        } else {
            action_timer = 0;
            action_state = 2;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] = entity_rand_range(
                    (s32)orb_child_turn_min_frames, (s32)orb_child_turn_max_frames);
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, orb_child_aim_turn_rate);
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] < action_timer) {
            OrbChild_AdvanceOffset(ctrl);
            action_timer = 0;
            action_state = 3;
            ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] = entity_rand_range(
                    (s32)orb_child_offset_min_frames, (s32)orb_child_offset_max_frames);
        }

        break;
    case 3:
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[4] < action_timer) {
            action_state = 0;
        }

        break;
    }

    entity_w31_d_move_forward_xz_velocity(ctrl, orb_child_speed, orb_child_max_speed);
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = action_state;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = action_timer;
}

static void OrbChild_Brake(ActorCtrl *ctrl, ModelInstance *target) {
    (void)target;
    entity_w31_d_scale_velocity_and_move(ctrl, orb_child_brake_factor);
}

static void OrbChild_Idle(ActorCtrl *ctrl, ModelInstance *target) {
    (void)ctrl;
    (void)target;
}

static void OrbChild_Update(ActorCtrl *ctrl, ModelInstance *actor) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6]++;
    ACTOR_WORK(ctrl, ActorWorkLinked)->link.action(ctrl, actor);
    entity_clamp_arena_pos(actor);
}

static s32 OrbChild_CheckSpellOwner(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit) {
    ActorCtrl *cur;

    (void)hit;
    if (entity_w41_b_has_entity_id(ctrl->parent, 0x2E) == 0) {
        return 1;
    }

    if (spell->owner == ctrl->parent) {
        return 2;
    }

    cur = ctrl->parent->child;
    while (cur != NULL) {
        if (entity_w41_b_has_entity_id(cur, 0x30) != 0 && spell->owner == cur) {
            return 2;
        }

        cur = cur->sibling;
    }

    return 1;
}

static void OrbChild_RecoverFromHit(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = 0x1E;
        ctrl->step_state++;
    }

    ctrl->velocity[1] += 0.5f;
    if (ctrl->step_timer > ctrl->wait_timer) {
        entity_w31_d_queue_step_handler(ctrl, OrbChild_RunAttackCycle);
    }
}

static void OrbChild_ShrinkOnDeath(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 progress;
    f32 scale;

    if (ctrl->step_state == 0) {
        entity_free_voice(ctrl, 0);
        ctrl->step_state++;
    }

    progress = entity_act_d_sin_quarter_turn(ctrl->step_timer, 0x78);
    scale = 1.0f - progress;
    actor->scale[2] = scale;
    actor->scale[1] = scale;
    actor->scale[0] = scale;
    if (0.99f <= progress) {
        entity_act_e_deactivate(ctrl);
    }
}

static void OrbChild_SetMotion(ActorCtrl *ctrl, ActorEventFn action_fn) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->link.action = action_fn;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[6] = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->slot_counts[5] = 0;
}

static void OrbChild_AdvanceOffset(ActorCtrl *ctrl) {
    s32 idx;

    idx = (ACTOR_WORK(ctrl, ActorWorkLinked)->track_target + 1) & 3;
    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = idx;
    ACTOR_WORK(ctrl, ActorWorkLinked)->offset_x = orb_child_offsets[idx].x;
    ACTOR_WORK(ctrl, ActorWorkLinked)->offset_y = orb_child_offsets[idx].y;
}
