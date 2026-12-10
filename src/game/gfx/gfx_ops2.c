/* Stage subflag updates, model color resets, and prop slot tagging. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include "core/memory.h"

void gfx_trigger_scene_subflag_group(void) {
    GfxWorldFlags *world;

    world = (GfxWorldFlags *)stage_world_flags;
    if (world->trigger_flag != 0) {
        D_001FFAA9[0] = 1;
        world->trigger_flag = 0;
    }

    ((GfxModelSlot *)stage_actor_model_slots)[0].sub_flag->flags_5a |= 2;
    ((GfxModelSlot *)stage_actor_model_slots)[1].sub_flag->flags_5a |= 2;
    ((GfxModelSlot *)stage_actor_model_slots)[2].sub_flag->flags_5a |= 2;
    ((GfxModelSlot *)stage_actor_model_slots)[3].sub_flag->flags_5a |= 2;
}

void gfx_reset_all_model_colors(void) {
    GfxVec4 color = D_003543A0;
    GfxModelSlot *slot;
    s32 count;
    u8 *alloc_ptr;

    count = 0x181;
    slot = (GfxModelSlot *)stage_model_slots;
    do {
        func_00115700(slot, slot->omd_packet_end, &color);
        count -= 1;
        slot += 1;
    } while (count >= 0);

    alloc_ptr =
            func_001139C8(memory_arena->primary_base, &((GfxModelSlot *)stage_model_slots)[0x182]);
    memory_arena->primary_base = alloc_ptr;
    memory_arena->primary_base =
            func_001139C8(alloc_ptr, &((GfxModelSlot *)stage_model_slots)[0x184]);
}

void gfx_set_primary_subflag(void) {
    ((GfxModelSlot *)stage_actor_model_slots)[0].sub_flag->flags_5a |= 2;
}

void gfx_alloc_stage_slot_14700(void) {
    memory_arena->primary_base =
            func_001139C8(memory_arena->primary_base, &((GfxModelSlot *)stage_model_slots)[0xDA]);
}

void gfx_mark_special_prop_models(void) {
    u16 active;
    s32 remaining;
    GfxModelSlot *slot;

    active = stage_control->active_slots;
    slot = (GfxModelSlot *)stage_actor_model_slots;
    if (active != 0) {
        remaining = active;
        do {
            u16 model_type = slot->model_type;

            if ((model_type == 0x2B) || (model_type == 0x2D) || (model_type == 0x34)) {
                slot->flags |= 0x80;
            }

            remaining -= 1;
            slot += 1;
        } while (remaining != 0);
    }
}

void gfx_hide_stage_prop_parts(void) {
    GfxModelSlot *slot;
    s32 idx;

    slot = (GfxModelSlot *)stage_actor_model_slots;
    for (idx = 0; idx < (s32)slot->part_count; idx++) {
        slot->part_nodes[idx].flag_79 = 1;
    }
}
