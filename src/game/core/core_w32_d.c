/* Stage reset and spell aura re-initialization helpers (0x00125330 - 0x001254F7). */
#include "common.h"
#include "core/core_w32_d.h"
#include "game/core.h"
#include "game/item.h"
#include "game/map.h"
#include "game/ring.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/script.h"
#include "game/libdev.h"
#include "game/ui.h"
#include "actor.h"
#include "game/effect.h"

void core_w32_d_reset_stage_and_spells(void) {
    s32 saved_timer;

    /* retail called it with no prototype in scope, so as returning int */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(stage_hook_vars, 0x20);
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(stage_hook_floats, 0x20);
    Actor_InitStageControllers(
            stage_control->active_slots, active_actor_slots, stage_actor_model_slots);
    Actor_UpdateRangeCallbacks();
    Ring_UpdateAccessoryFlags();
    stage_init_table[current_stage_id]();
    Script_StartVm(0x7FFF, 0);
    ItemDrop_ResetStage(current_stage_id);
    func_00121720();
    CALL_UNPROTOTYPED(s32, Collision_SetActorFloorHeights, (void))();
    if (player_render_work.aura_timers[AURA_BLESS] != 0) {
        saved_timer = player_render_work.aura_timers[AURA_BLESS];
        effect_w29_b_spawn_spell(Spell_GetParamsInline(spell_entry_table[0x55].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, &spell_entry_table[0x55].attack, 0x100);
        player_render_work.aura_timers[AURA_BLESS] = saved_timer;
    }

    if (player_render_work.aura_timers[AURA_INVISIBLE] != 0) {
        saved_timer = player_render_work.aura_timers[AURA_INVISIBLE];
        effect_w29_b_spawn_spell(Spell_GetParamsInline(spell_entry_table[0x2F].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, &spell_entry_table[0x2F].attack, 0x100);
        player_render_work.aura_timers[AURA_INVISIBLE] = saved_timer;
    }

    if (player_render_work.aura_timers[AURA_PROTECT] != 0) {
        saved_timer = player_render_work.aura_timers[AURA_PROTECT];
        effect_w29_b_spawn_spell(Spell_GetParamsInline(spell_entry_table[0x42].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, &spell_entry_table[0x42].attack, 0x100);
        player_render_work.aura_timers[AURA_PROTECT] = saved_timer;
    }

    if (player_render_work.aura_timers[AURA_ORBITER] != 0) {
        saved_timer = player_render_work.aura_timers[AURA_ORBITER];
        effect_w29_b_spawn_spell(Spell_GetParamsInline(spell_entry_table[0x44].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, &spell_entry_table[0x44].attack, 0x100);
        player_render_work.aura_timers[AURA_ORBITER] = saved_timer;
    }
}

void core_w32_d_noop_a(void) {}

void core_w32_d_noop_b(void) {}
