/* The stage main loop's load, start and model draw pass. */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game/script.h"

INCLUDE_ASM(func_00116450);

void Stage_BeginPlay(void) {
    ModelInstance *slot;
    ModelInstance *linked;
    StagePlacement *entry;
    u16 count;
    s32 n;
    s32 i;
    f32 eye;

    memory_arena->tail_base = Stage_LoadLightAndFog(memory_arena->tail_base);
    stage_control = memory_arena->stage_header;
    stage_model_slots = memory_arena->model_slots;
    stage_prop_model_slots = memory_arena->prop_slots;
    stage_actor_model_slots = memory_arena->actor_slots;
    stage_item_model_slots = memory_arena->item_slots;
    stage_linked_model_slots = memory_arena->linked_slots;
    stage_actor_linked_slots = memory_arena->actor_linked_slots;
    Script_InitVms(memory_arena->script_code);
    Vector_Copy(game_camera.pos, save_camera_anchor.vec0);
    Vector_Copy(game_camera.rot, save_camera_anchor.vec1);
    eye = game_camera.pos[1] + player_render_work.height;
    player_render_work.eye_height_offset = eye;
    player_render_work.floor_height = eye;
    count = stage_control->slot_count;
    slot = stage_model_slots;
    if (count != 0) {
        n = count;
        linked = stage_linked_model_slots;
        do {
            slot->linked_model = linked;
            n--;
            linked++;
            slot++;
        } while (n != 0);
    }

    count = stage_control->prop_count;
    slot = stage_prop_model_slots;
    if (count != 0) {
        n = count;
        do {
            if (slot->info->placement_index != 0) {
                entry = &stage_prop_placements[slot->info->placement_index];
                if (entry->active != 0) {
                    Vector_Copy(slot->pos, entry->pos);
                    Vector_Copy(slot->rot, entry->rot);
                } else {
                    entry->active = 1;
                }
            }

            n--;
            slot++;
        } while (n != 0);
    }

    count = stage_control->active_slots;
    slot = stage_actor_model_slots;
    if (count != 0) {
        i = 0;
        n = count;
        do {
            slot->linked_model = &stage_actor_linked_slots[i];
            if (slot->info->placement_index != 0) {
                entry = &stage_actor_placements[slot->info->placement_index];
                if (entry->active != 0) {
                    Vector_Copy(slot->pos, entry->pos);
                    Vector_Copy(slot->rot, entry->rot);
                } else {
                    entry->active = 1;
                }
            }

            i++;
            n--;
            slot++;
        } while (n != 0);
    }
}

INCLUDE_ASM(func_00117630);
