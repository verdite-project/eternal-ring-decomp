/*
 * func_00119318 (0x119318): near 7 of 79.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00119318.headers.diff.
 * The file holds more than this function (a whole unit or its neighbours).
 */
/* The stage scene: the frame draw, the stage colours and matrices, the model slot arrays and the
   texture table switch. */
#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"

INCLUDE_ASM(func_00117FC0);
INCLUDE_ASM(func_00118FF8);
ModelInstance *func_00119318(ModelInstance *base) {
    ModelInstance *end;
    ModelInstance *slot;
    ModelInstance *linked;
    s32 n;
    s32 count;

    end = base;
    memory_arena->model_slots = end;
    end += memory_arena->stage_header->slot_count;
    memory_arena->prop_slots = end;
    end += memory_arena->stage_header->prop_count;
    memory_arena->actor_slots = end;
    end += memory_arena->stage_header->active_slots;
    memory_arena->item_slots = end;
    end += memory_arena->stage_header->item_count;
    memory_arena->linked_slots = end;
    end += memory_arena->stage_header->slot_count;
    memory_arena->actor_linked_slots = end;
    end += memory_arena->stage_header->active_slots;
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->model_slots,
            memory_arena->stage_header->slot_count * (sizeof(ModelInstance) / 4));
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->prop_slots,
            memory_arena->stage_header->prop_count * (sizeof(ModelInstance) / 4));
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->actor_slots,
            memory_arena->stage_header->active_slots * (sizeof(ModelInstance) / 4));
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->item_slots,
            memory_arena->stage_header->active_slots * (sizeof(ModelInstance) / 4));
    n = memory_arena->stage_header->slot_count;
    if (n != 0) {
        linked = memory_arena->linked_slots;
        slot = memory_arena->model_slots;
        do {
            slot->linked_model = linked;
            n--;
            linked++;
            slot++;
        } while (n != 0);
    }
    return end;
}

/* Retail called the VRAM store without a prototype in scope. */
void Stage_SelectTextureTable(s32 table) {
    if (table == 1) {
        Texture_UploadTableAll(memory_arena->tex_table);
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        game_work_state.alt_tex_table_active = 0;
    } else {
        Texture_UploadTableAll(memory_arena->alt_tex_table);
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        game_work_state.alt_tex_table_active = 1;
    }
}
