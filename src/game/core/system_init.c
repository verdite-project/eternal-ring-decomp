/* Work-buffer clearing and entity slot texture-shift reset. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/item.h"
#include "core/game.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/gfx.h"
#include "game/ring.h"

static void System_UnusedStub(void);

void System_ClearWorkBuffers(void) {
    s32 i;

    Memory_ZeroWords(&game_camera, 0x14);
    Memory_ZeroWords(&game_work_state, 0x140);
    Memory_ZeroWords(&player_render_work, 0x80);
    core_w43_i_init_player_render();
    Memory_ZeroWords(stage_world_flags, 0x640);
    Memory_ZeroWords(stage_field_state_b, 0x190);
    Memory_ZeroWords(stage_entity_spawn_flags, sizeof(StageEntitySpawnFlags) / sizeof(u32));
    Memory_ZeroWords(stage_prop_placements, 0x1400);
    Memory_ZeroWords(stage_actor_placements, 0x1400);
    Memory_ZeroWords(item_drops, 0x600);
    Memory_ZeroWords(item_drop_models, 0x3000);
    Memory_ZeroWords(ring_icon_flags, 4);
    Memory_ZeroWords(item_icon_flags, 0x20);
    Memory_ZeroWords(ring_owned_counts, 0x20);
    Memory_ZeroWords(magic_level_table, 0x10);
    Memory_ZeroWords(memory_work_buf_primary, 0x4800);
    Memory_ZeroWords(&effect_particle_params, 8);
    Memory_ZeroWords(&effect_particle_extra, 8);
    Memory_ZeroWords(active_actor_slots, 0x6000);
    Memory_ZeroWords(menu_spell_slots, 0x5000);
    Memory_ZeroWords(&game_clock_state, 6);
    Player_InitStats();
    Memory_ZeroWords(&item_use_request, 0x10);
    tex_slot_upper_bank = 0;
    for (i = 0; i < 0x100; i++) {
        Model_SyncTextureBank(&entity_model_slots[i]);
        entity_model_slots[i].tex_bank_shifted = 0;
    }
}

static void System_UnusedStub(void) {}
