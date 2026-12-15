/* Spell target tracking, damage-target setup, and ballistic pitch helpers. */
#include "common.h"
#include "effect/effect_w29_b.h"
#include "sdk/string.h"
#include "actor.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/math.h"
#include "game/collision.h"
#include "sdk/math.h"

s32 effect_w29_b_copy_target_pos(Spell *spell) {
    ActorCtrl *target = spell->target;

    if (target == NULL) {
        return -1;
    }

    Vector_Copy(spell->pos, target->actor->pos);

    return 0;
}

s32 effect_w29_b_copy_target_xz(Spell *spell) {
    ActorCtrl *target = spell->target;

    if (target == NULL) {
        return -1;
    }

    spell->pos[0] = target->actor->pos[0];
    spell->pos[2] = target->actor->pos[2];

    return 0;
}

s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y) {
    f32 floor_y;
    s32 hit;

    hit = Collision_FindStageFloor(pos, &floor_y);
    *out_y = floor_y;
    if (hit == 0 || hit == 2) {
        return 1;
    }

    return 0;
}

void effect_w29_b_init_actor_target(
        ActorAttack *attack, DamageTarget *target, ActorCtrl *actor_slot) {
    if (actor_slot != NULL) {
        ActorData *meta = actor_slot->actor->data;

        target->attack = attack;
        target->resist_table = meta->stats;
        target->status_resist_mask = meta->status_resist_mask;
        target->status_timers = actor_slot->status_timers;
    }
}

void effect_w29_b_init_player_target(ActorAttack *attack, DamageTarget *target) {
    target->attack = attack;
    target->resist_table = game_work_state.elem_power;
    target->status_resist_mask = 0;
    target->status_timers = game_work_state.status_timers;
}

void effect_w29_b_max_actor_mark(ActorCtrl *actor_slot, s32 value) {
    if (actor_slot != NULL && actor_slot->spell_mark <= value) {
        actor_slot->spell_mark = value;
    }
}

void effect_w29_b_set_active_actor_marks(s32 value) {
    s32 count = spell_target_count;

    if (count > 0) {
        ActorCtrl **slot = spell_target_actors;

        do {
            count--;
            (*slot)->spell_mark = value;
            slot++;
        } while (count != 0);
    }
}

void effect_w29_b_max_actor_rank(ActorCtrl *actor_slot, s32 value) {
    if (actor_slot != NULL && actor_slot->spell_rank <= value) {
        actor_slot->spell_rank = value;
    }
}

f32 effect_w29_b_get_actor_resist(ActorCtrl *actor_slot, s32 index) {
    return actor_slot->actor->data->stats[index];
}

s32 effect_w29_b_get_target_bounds(Spell *spell, f32 *out_radius, f32 *out_half_height, f32 scale) {
    ActorCtrl *target = spell->target;
    ModelInstance *actor;
    f32 half_height;
    f32 radius;

    if (target == NULL) {
        return 1;
    }

    actor = target->actor;
    half_height = actor->height * 0.5f;
    radius = actor->radius;
    if (out_half_height != NULL) {
        *out_half_height = half_height * scale;
        *out_radius = radius * scale;
    }

    return 0;
}

f32 effect_w29_b_calc_launch_pitch(Spell *spell) {
    f32 target_pos[4];
    f32 dist_xz;
    f32 delta_y;
    f32 ratio;
    f32 arc_angle;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;
    Vector_Copy(target_pos, effect_camera_spawn_pos);
    target_pos[1] -= D_001FF470[0] * 0.5f;
    dist_xz = Vec_DistanceXZ(target_pos, spell->pos);
    delta_y = target_pos[1] - spell->pos[1];
    if (SPELL_WORK(spell, SpellWorkMove)->move_speed == 0.0f) {
        arc_angle = PI * 0.25f;
    } else {
        ratio = (dist_xz * 0.294f) / (spell->meta->speed * spell->meta->speed);
        if (1.0f < ratio) {
            arc_angle = PI * 0.25f;
        } else {
            arc_angle = asinf(ratio) * 0.5f;
        }
    }

    return arc_angle + atan2f(-delta_y, dist_xz);
}

void effect_w29_b_set_spell_faction(Spell *spell, s32 faction) {
    if (spell != NULL) {
        spell->flags = (spell->flags & ~0x300) | ((faction & 0xFF) << 8);
    }
}
