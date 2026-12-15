/* The spells' homing step, the actor the camera aims at, and the hit test against actors and the
   player. */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/collision.h"
#include "game_work.h"

s32 Spell_SteerToTarget(Spell *spell) {
    f32 target[4];

    memset(target, 0, sizeof(target));
    target[3] = 1.0f;
    if (((spell->flags & 0x300) >> 8) == 1 && spell->target == NULL) {
        return 1;
    }

    if (spell->timer < (u32)spell->max_timer) {
        if (((spell->flags & 0x300) >> 8) == 2) {
            Vector_Copy(target, game_camera.pos);
        } else {
            Vector_Copy(target, spell->target->actor->pos);
            target[1] -= spell->target->actor->height * 0.5f;
        }

        Effect_TurnToward(spell->pos, spell->rot, target, PI / (f32)spell->meta->turn_rate);
        if (!(spell->sub_timer & 0x40)) {
            spell->sub_timer |= 0x40;
        }
    }

    return 0;
}

ActorCtrl *Spell_FindAimedActor(f32 *out_dist) {
    f32 target[4];
    f32 pitch;
    f32 yaw;
    f32 pitch_off;
    f32 yaw_off;
    f32 best_dist;
    f32 dist;
    ActorCtrl *actor;
    s32 best;
    s32 i;

    best = -1;
    i = 0;
    memset(target, 0, sizeof(target));
    best_dist = 1e9f;
    target[3] = 1.0f;
    for (; i < spell_target_count; i++) {
        actor = spell_target_actors[i];
        Vector_Copy(target, actor->actor->pos);
        target[1] -= actor->actor->height * 0.5f;
        Effect_AimAngles(game_camera.pos, target, &pitch, &yaw);
        pitch_off = (f32)fabs((f64)(pitch - game_camera.rot[0]));
        pitch_off = (PI < pitch_off) ? TWO_PI - pitch_off : pitch_off;
        yaw_off = (f32)fabs((f64)(yaw - game_camera.rot[1]));
        yaw_off = (PI < yaw_off) ? TWO_PI - yaw_off : yaw_off;
        if (!(PI / 8.0f < pitch_off) && !(PI / 4.0f < yaw_off)) {
            dist = Vec_Distance3D(game_camera.pos, actor->actor->pos) - actor->actor->radius;
            if (dist < best_dist) {
                best_dist = dist;
                best = i;
            }
        }
    }

    if (out_dist != NULL) {
        *out_dist = best_dist;
    }

    if (best == -1) {
        return NULL;
    }

    return spell_target_actors[best];
}

s32 Spell_CheckHits(Spell *spell, s32 hit_flag, f32 scale) {
    ActorCtrl *ctrl;
    s32 owner;
    s32 test_idx;
    s32 faction;
    s32 result;
    s32 hit;
    s32 guard;
    s32 i;

    result = 0;
    test_idx = (hit_flag == 0x80) ? 0 : hit_flag >> 2;
    owner = spell->flags & 0xFF;
    faction = (spell->flags & 0x300) >> 8;
    if (faction == 0) {
        return 0;
    }

    for (i = 0; i < spell_target_count; i++) {
        ctrl = spell_target_actors[i];
        if (effect_w33_c_is_actor_hit(spell, ctrl) != 0) {
            continue;
        }

        hit = spell_actor_hit_tests[test_idx](spell, ctrl);
        if (ctrl->on_alert != NULL && ctrl->sight_range >= COLLISION_DISTANCE) {
            ctrl->on_alert(ctrl, spell, SPELL_HIT_INFO);
        }

        if (hit == 0) {
            continue;
        }

        if (faction != 1 && (faction != 2 || owner == ctrl->bit_index)) {
            continue;
        }

        if (ctrl->on_check_guard != NULL) {
            Vector_Copy(SPELL_HIT_INFO->spell_pos, spell->pos);
            Vector_Copy(SPELL_HIT_INFO->pos, effect_last_spawn_pos);
            SPELL_HIT_INFO->spell_id = spell->spell_id;
            guard = ctrl->on_check_guard(ctrl, spell, SPELL_HIT_INFO);
            if (guard == 0) {
                continue;
            }
        } else {
            guard = 1;
        }

        if (hit_flag == 2) {
            spell->target = ctrl;
        }

        if (guard == 1 && ctrl->status_timers[7] <= 0) {
            effect_w33_c_mark_actor_hit(spell, ctrl);
            if (menu_spell_apply_actor_damage(spell, ctrl, scale) != 0) {
                ctrl->mark_expired |= hit_flag;
                ctrl->unk_63 = spell->spell_id;
            }

            result |= 0x200;
        } else {
            result |= 0x100;
        }

        if (hit_flag == 2) {
            break;
        }
    }

    if (faction == 1 && hit_flag == 2) {
        return result;
    }

    if (effect_w33_c_is_player_hit(spell) != 0) {
        return result;
    }

    player_actor_slot.active = 1;
    if (spell_actor_hit_tests[test_idx](spell, &player_actor_slot) == 0) {
        return result;
    }

    effect_w33_c_mark_player_hit(spell);
    if (menu_spell_apply_player_damage(spell, spell->owner, scale) != 0) {
        player_render_work.spell_hit_flags |= hit_flag;
    }

    result |= 1;
    if (hit_flag == 2) {
        spell->target = &player_actor_slot;
    }

    return result;
}
