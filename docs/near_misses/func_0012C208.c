/*
 * func_0012C208 (0x12C208): near 5 of 55.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/sound.h"

s16 func_0012C208(ActorCtrl *ctrl, s32 attack_idx) {
    ActorData *data;

    data = ctrl->actor->data;
    spell_damage_attacker_buf.attack = &data->attacks[attack_idx];
    spell_damage_attacker_buf.resist_table = data->stats;
    spell_damage_attacker_buf.extra_data = ctrl->part_vals;
    spell_damage_target_buf.attack = &game_work_state.player_attack;
    spell_damage_target_buf.resist_table = game_work_state.unk_20;
    spell_damage_target_buf.guard_rate = 0;
    spell_damage_target_buf.extra_data = game_work_state.unk_272;
    spell_damage_target_buf.unk_10 = 0x10;
    Damage_CalcAgainstPlayer();
    game_work_state.unk_20E += craft_preview_result.damage;
    if (craft_preview_result.damage != 0) {
        sound_ops_a_play_se_simple(ctrl->actor->data->attacks[attack_idx].hit_se, 0x7F);
    }
    return craft_preview_result.damage;
}
