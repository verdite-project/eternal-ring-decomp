/* Stage reset and spell aura re-initialization helpers (0x00125330 - 0x001254F7). */
#include "common.h"
#include "core/core_w32_d.h"
#include "game/core.h"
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
    entity_w49_c_init_controllers(
            stage_control->active_slots, active_actor_slots, stage_actor_model_slots);
    Actor_UpdateRangeCallbacks();
    Ring_UpdateAccessoryFlags();
    stage_init_table[current_stage_id]();
    Script_StartVm(0x7FFF, 0);
    func_0012A320(current_stage_id);
    func_00121720();
    CALL_UNPROTOTYPED(s32, func_001220A0, (void))();
    if (player_render_work.aura_timer_a != 0) {
        saved_timer = player_render_work.aura_timer_a;
        effect_w29_b_spawn_spell(SPELL_DEF(spell_entry_table[0x55].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, (s32)spell_entry_table[0x55].elem_power, 0x100);
        player_render_work.aura_timer_a = saved_timer;
    }

    if (player_render_work.aura_timer_b != 0) {
        saved_timer = player_render_work.aura_timer_b;
        effect_w29_b_spawn_spell(SPELL_DEF(spell_entry_table[0x2F].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, (s32)spell_entry_table[0x2F].elem_power, 0x100);
        player_render_work.aura_timer_b = saved_timer;
    }

    if (player_render_work.aura_timer_c != 0) {
        saved_timer = player_render_work.aura_timer_c;
        effect_w29_b_spawn_spell(SPELL_DEF(spell_entry_table[0x42].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, (s32)spell_entry_table[0x42].elem_power, 0x100);
        player_render_work.aura_timer_c = saved_timer;
    }

    if (player_render_work.aura_timer_d != 0) {
        saved_timer = player_render_work.aura_timer_d;
        effect_w29_b_spawn_spell(SPELL_DEF(spell_entry_table[0x44].spell_idx)->spell_id,
                game_camera.pos, game_camera.rot, (s32)spell_entry_table[0x44].elem_power, 0x100);
        player_render_work.aura_timer_d = saved_timer;
    }
}

void core_w32_d_noop_a(void) {}

void core_w32_d_noop_b(void) {}
