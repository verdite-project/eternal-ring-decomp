/* Work-buffer clearing and entity slot texture-shift reset. */
#include "core/system_init.h"
#include "core/game.h"

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void func_00103F68(EntityModelSlot *slot);
extern void core_w43_i_init_player_render(void);
extern void func_001BAF58(void);

static void System_UnusedStub(void);

void System_ClearWorkBuffers(void) {
    s32 i;

    Memory_ZeroWords(game_camera, 0x14);
    Memory_ZeroWords(&game_work_state, 0x140);
    Memory_ZeroWords(&player_render_work, 0x80);
    core_w43_i_init_player_render();
    Memory_ZeroWords(stage_world_flags, 0x640);
    Memory_ZeroWords(stage_field_state_b, 0x190);
    Memory_ZeroWords(stage_entity_spawn_flags, 0x320);
    Memory_ZeroWords(stage_prop_placements, 0x1400);
    Memory_ZeroWords(stage_actor_placements, 0x1400);
    Memory_ZeroWords(D_00210F30, 0x600);
    Memory_ZeroWords(D_00212730, 0x3000);
    Memory_ZeroWords(ring_icon_flags, 4);
    Memory_ZeroWords(item_icon_flags, 0x20);
    Memory_ZeroWords(ring_owned_counts, 0x20);
    Memory_ZeroWords(magic_level_table, 0x10);
    Memory_ZeroWords(memory_work_buf_primary, 0x4800);
    Memory_ZeroWords(effect_particle_params, 8);
    Memory_ZeroWords(effect_particle_extra, 8);
    Memory_ZeroWords(active_actor_slots, 0x6000);
    Memory_ZeroWords(menu_spell_slots, 0x5000);
    Memory_ZeroWords(game_clock_state, 6);
    func_001BAF58();
    Memory_ZeroWords(D_00210370, 0x10);
    D_0035B8E4 = 0;
    for (i = 0; i < 0x100; i++) {
        func_00103F68(&entity_model_slots[i]);
        entity_model_slots[i].tex_shifted = 0;
    }
}

static void System_UnusedStub(void) {
}
