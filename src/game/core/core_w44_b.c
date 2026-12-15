/* Stage model, texture table, and spell slot archive initialization (0x00100E00 - 0x00100EC0). */
#include "common.h"
#include "core/core_w44_b.h"
#include "game/core.h"
#include "game/item.h"
#include "game/gfx.h"
#include "game/ring.h"
#include "game/ui.h"

void core_w44_b_init_stage_resources(void) {
    s32 slot_idx;
    RingDef *entry;

    if (player_render_work.accessory_id != 0) {
        item_w29_c_load_stage_data(equipped_model_buf, player_render_work.accessory_id);
        item_w29_c_init_stage_model(
                &equipped_weapon_model, equipped_model_buf, player_render_work.accessory_id);
    }

    Texture_UploadTable(tex_table_base_ptr, 1);
    for (slot_idx = 0; slot_idx < 5; slot_idx++) {
        entry = &spell_entry_table[game_work_state.equipped_rings[slot_idx]];
        if (entry->load_flag > 0) {
            CdArchive_ReadEntry(entry->spell_idx + 0x5DC, stage_asset_buf_a, 1, 1);
            Texture_CaptureTableToSlot(stage_asset_buf_a, slot_idx);
        }
    }
}
