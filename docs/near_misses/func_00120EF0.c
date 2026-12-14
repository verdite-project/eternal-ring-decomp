/*
 * func_00120EF0 (0x120EF0): near 268 of 337 (67 after aligning; the draft is 334 long).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it). Needs func_00121438.headers.diff.
 */
#include "game/effect.h"
#include "game/libdev.h"
#include "game/math.h"
#include "sdk/math.h"

extern u8 *D_0035B8CC;

/* the hit record an actor's guard callback reads: the blade point now and one frame back, and the swing kind */
typedef struct SwingGuardHit {
    f32 point[4];
    f32 prev_point[4];
    u16 kind;
} SwingGuardHit;
#define SWING_GUARD_HIT ((SwingGuardHit *)0x70000000)

void func_00120EF0(ModelInstance *weapon, s32 mode) {
    f32 tip[4];
    f32 base[4];
    f32 dir[4];
    f32 origin[4];
    ActorAttack attack;
    ActorCtrl *ctrl;
    ModelInstance *actor;
    u8 *bits;
    f32 length;
    s32 row;
    s32 count;
    s32 i;
    s32 shift;
    s32 result;
    s32 prev_row;
    PlayerRenderWork *prw;
    PlayerRenderWork *damage_prw;

    row = weapon->anim_bank->frame_timer * 32;
    Vector_Copy(tip, D_0035B8CC + row + player_render_work.model_data[2] * 16);
    Vector_Copy(origin, tip);
    Vector_Copy(base, D_0035B8CC + row + (1 - player_render_work.model_data[2]) * 16);
    Vector_Subtract(dir, game_camera.pos, tip);
    Vector_Subtract(dir, game_camera.pos, base);
    Vector_Subtract(dir, base, tip);
    length = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]) * 1.4f;
    sceVu0Normalize(dir, dir);
    count = stage_control->active_slots;
    prev_row = row - 32;
    ctrl = active_actor_slots;
    for (i = 0; i < count; i++, ctrl++) {
        result = 1;
        if (ctrl->entity_id == 0) {
            continue;
        }
        if (ctrl->health <= 0) {
            continue;
        }
        actor = ctrl->actor;
        if (actor->flags & 1) {
            continue;
        }
        if (actor->flags & 2) {
            continue;
        }
        if (actor->flags & 0x20) {
            continue;
        }
        if (actor->flags & 4) {
            continue;
        }
        if ((actor->info->unk_34 & 1) != game_work_state.alt_tex_table_active) {
            continue;
        }
        prw = &player_render_work;
        bits = &prw->swing_hit_bits[i / 8];
        shift = i % 8;
        if ((*bits >> shift) & 1) {
            continue;
        }
        COLLISION_RESULT->hit = 0;
        Collision_TestSegmentCylinder(actor->pos, origin, dir, actor->radius, actor->height, length);
        if (COLLISION_RESULT->hit == 0) {
            continue;
        }
        *bits |= 1 << shift;
        length = COLLISION_DISTANCE;
        if (ctrl->on_default_mode != NULL) {
            Vector_Copy(SWING_GUARD_HIT->point, D_0035B8CC + row + (1 - prw->model_data[2]) * 16);
            Vector_Copy(SWING_GUARD_HIT->prev_point,
                    D_0035B8CC + prev_row + (1 - prw->model_data[2]) * 16);
            SWING_GUARD_HIT->kind = prw->model_data[0];
            result = ((s32(*)(ActorCtrl *, SwingGuardHit *))ctrl->on_default_mode)(ctrl, SWING_GUARD_HIT);
            if (result == 0) {
                continue;
            }
        }
        if (result != 2) {
            damage_prw = &player_render_work;
            if (game_work_state.mode_flags & 4) {
                attack = *(ActorAttack *)(damage_prw->model_data + 0xC);
                attack.power[0] += attack.power[6] / 2;
            } else {
                attack = *(ActorAttack *)(damage_prw->model_data + 0xC);
            }
            damage_prw = &player_render_work;
            ctrl->unk_60 |= 1;
            ctrl->unk_62 |= damage_prw->model_data[0];
            spell_damage_attacker_buf.attack = &attack;
            spell_damage_attacker_buf.status_timers = game_work_state.status_timers;
            spell_damage_target_buf.status_timers = ctrl->part_vals;
            spell_damage_attacker_buf.resist_table = game_work_state.elem_power;
            spell_damage_target_buf.attack = ctrl->actor->data->attacks;
            spell_damage_target_buf.resist_table = ctrl->actor->data->stats;
            spell_damage_target_buf.guard_rate = ctrl->actor->data->unk_1E4;
            Damage_CalcAgainstActor();
            ctrl->hit_damage += craft_preview_result.damage;
            ctrl->player_damage += craft_preview_result.damage;
            if (game_work_state.mode_flags & 4) {
                if (ctrl->entity_id == 5) {
                    (*(s32 *)&ctrl->work[8])++;
                }
            }
        }
        if (ctrl->part_vals[7] == 0 && ctrl->entity_id != 5) {
            effect_w29_b_spawn_spell(2, COLLISION_RESULT->point, COLLISION_RESULT->point,
                    (s32)&game_work_state.player_attack, 0x100);
        }
    }
}
