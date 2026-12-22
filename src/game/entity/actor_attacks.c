#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/math.h"
#include "game/core.h"
#include "game/entity.h"
#include "game/effect.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/sound.h"

s32 Actor_IsPointBehindXZ(ModelInstance *actor, f32 *point) {
    f32 delta[4];

    Vector_Subtract(delta, actor->pos, point);

    return (actor->world_mat[2][0] * delta[0] + actor->world_mat[2][2] * delta[2]) > 0.0f;
}

s32 Actor_CanPursueTarget(ActorCtrl *ctrl) {
    f32 clamped_pos[4];
    s32 clamped;
    ModelInstance *actor = ctrl->actor;

    clamped = entity_w36_h_clamp_pos_xz_box(clamped_pos, ctrl, ctrl->target_pos);
    clamped |= entity_w47_d_clamp_pos_radius(NULL, ctrl, clamped_pos);
    if (clamped == 0) {
        return 1;
    }

    return Actor_IsPointBehindXZ(actor, ctrl->anchor_pos) != 0;
}

s32 Actor_AttackPlayer(ActorCtrl *ctrl, s32 attack_index) {
    ActorData *data;

    data = ctrl->actor->data;
    spell_damage_target_buf.attack = &game_work_state.player_attack;
    spell_damage_target_buf.resist_table = game_work_state.elem_power;
    spell_damage_target_buf.status_resist_mask = 0;
    spell_damage_target_buf.status_timers = game_work_state.status_timers;
    spell_damage_target_buf.unk_10 = 0x10;
    spell_damage_attacker_buf.attack = &data->attacks[attack_index];
    spell_damage_attacker_buf.resist_table = data->stats;
    spell_damage_attacker_buf.status_timers = ctrl->status_timers;
    Damage_CalcAgainstPlayer();
    game_work_state.pending_damage += craft_preview_result.damage;
    if (craft_preview_result.damage != 0) {
        sound_ops_a_play_se_simple(
                ctrl->actor->data->attacks[attack_index].elements.actor.hit_se, 0x7F);
    }

    return craft_preview_result.damage;
}

s32 Actor_HasTaggedBoneInFrameRange(
        ModelInstance *actor, u32 tag_kind, s32 min_frame, s32 max_frame) {
    s16 *entry = actor->data->sfx_ids;
    Bone *bones = actor->bones;
    s32 remaining = 32;

    do {
        u16 tag = *entry;

        if ((tag >> 13) == tag_kind) {
            s32 bone_idx = tag & 0xFF;

            if (bone_idx < actor->part_count) {
                u16 frame = bones[bone_idx].frame_timer;

                if (frame >= min_frame && frame <= max_frame) {
                    return 1;
                }
            }
        }

        remaining--;
        entry++;
    } while (remaining > 0);

    return 0;
}

static ActorSpellFlags spawn_flags = { 0x200 };

Spell *Actor_SpawnSpell(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *rot) {
    SpellParams *params;
    Spell *spell;
    ModelInstance *actor;
    /* Addressing the control fields separately preserves the byte store before the word load. */
    ActorSpellControl *flags = &spawn_flags.control;

    if (ctrl->status_timers[2] != 0) {
        return NULL;
    }

    actor = ctrl->actor;
    params = &spell_def_table[effect_id];
    flags->bit_index = ctrl->bit_index;
    spell = effect_w29_b_spawn_spell(
            params->spell_id, pos, rot, &actor->data->attacks[attack_idx], spawn_flags.word);
    if (spell != NULL) {
        spell->meta = params;
    }

    return spell;
}

void *Actor_SpawnSpellAtTargetOffset(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *spawn_pos,
        f32 offset_y, f32 offset_xz) {
    f32 aim_pos[4];
    f32 rot[4];
    f32 dir[4];
    f32 pi_val = HALF_PI;

    aim_pos[0] = ctrl->target_pos[0] + offset_xz * cosf(pi_val - ctrl->target_rot[1]);
    aim_pos[2] = ctrl->target_pos[2] + offset_xz * sinf(pi_val - ctrl->target_rot[1]);
    aim_pos[1] = ctrl->target_pos[1] + offset_y;
    Vector_Subtract(dir, aim_pos, spawn_pos);
    entity_w45_e_dir_to_wrapped_angles(rot, dir);
    rot[2] = rot[3] = 0.0f;

    return Actor_SpawnSpell(ctrl, effect_id, attack_idx, spawn_pos, rot);
}

void *Actor_SpawnSpellInDirection(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir) {
    f32 rot[4];

    entity_w45_e_dir_to_wrapped_angles(rot, dir);
    rot[2] = rot[3] = 0.0f;

    return Actor_SpawnSpell(ctrl, effect_id, attack_idx, pos, rot);
}
