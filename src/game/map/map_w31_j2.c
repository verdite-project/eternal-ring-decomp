/* Stalker orb tracking and sentry scout initialization (0x00142860 - 0x00142A68). */
#include "common.h"
#include "map/map_w31_j.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

extern void *entity_actor_spawn_local_effect(void *actor, s8 effect_id, f32 *local_pos);
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 entity_id);
extern void func_00142A68(void *ctrl, void *target);
extern void map_w48_b_sentry_track(void *ctrl, void *actor);
extern void map_w48_b_sentry_on_hit(ActorCtrl *ctrl);
extern void sentry_scout_idle(ActorCtrl *ctrl);
extern void sentry_scout_on_death(ActorCtrl *ctrl, void *target);
extern void sentry_scout_update(ActorCtrl *ctrl, void *target);
extern void sentry_scout_wait(ActorCtrl *ctrl);

void map_w31_j_stalker_update_orb(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 world_offset[4];
    MapW31JOrbEffect *orb;

    if (ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx == NULL) {
        effect_particle_params.fade = 0x1B;
        orb = entity_actor_spawn_local_effect(actor, 0x2B, (f32 *)9);
        if (orb == NULL) {
            return;
        }

        ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx = orb;
        ACTOR_WORK(ctrl, ActorWorkOrb)->orb_pos = orb->sub->pos;
    }

    entity_w31_a_update_actor_matrices(actor);
    Vector_ApplyMatrix(world_offset, actor->bones[11].mat, D_0032FEC0);
    Vector_Add(ACTOR_WORK(ctrl, ActorWorkOrb)->orb_pos, world_offset, actor->bones[11].mat[3]);
}

void map_w31_j_stalker_clear_orb(ActorCtrl *ctrl) {
    MapW31JOrbEffect *orb;

    orb = ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx;
    if (orb != NULL) {
        ACTOR_WORK(ctrl, ActorWorkOrb)->orb_fx = NULL;
        orb->stop_flag = 1;
        ACTOR_WORK(ctrl, ActorWorkOrb)->orb_pos = NULL;
    }
}

void map_w31_j_sentry_init(ActorCtrl *ctrl) {
    if (entity_w41_b_has_entity_id(ctrl->child, 0xE) != 0) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->track_target = 1;
    } else {
        ACTOR_WORK(ctrl, ActorWorkCombat)->track_target = 0;
    }

    ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown = 0;
    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x = 0;
    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_z = 0;
    if (ACTOR_WORK(ctrl, ActorWorkCombat)->track_target != 0) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->on_defend =
                ACTOR_WORK(ctrl, ActorWorkCombat)->on_attack =
                        (MapW31JSentryFn)map_w48_b_sentry_track;
        ctrl->on_hit_b = ctrl->on_hit_a = map_w48_b_sentry_on_hit;
        ctrl->on_damage = sentry_scout_on_death;
    } else {
        ACTOR_WORK(ctrl, ActorWorkCombat)->on_attack = (MapW31JSentryFn)sentry_scout_idle;
        ACTOR_WORK(ctrl, ActorWorkCombat)->on_defend = (MapW31JSentryFn)sentry_scout_wait;
        ctrl->on_hit_b = ctrl->on_hit_a = map_w48_b_sentry_on_hit;
    }

    ctrl->on_update = sentry_scout_update;
    ctrl->flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, map_w31_j_sentry_action);
}

void map_w31_j_sentry_action(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkCombat)->track_target != 0) {
        entity_w31_d_call_step_handler(ctrl, map_w48_b_sentry_track);

        return;
    }

    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    entity_w41_b_set_band_step_handler(ctrl, func_00142A68, func_00142A68,
            ACTOR_WORK(ctrl, ActorWorkCombat)->on_attack,
            ACTOR_WORK(ctrl, ActorWorkCombat)->on_defend, NULL);
}
