/* Fills the save data image from the game state, the reverse of SaveData_UnpackBuffer. */
#include "common.h"
#include "game/save.h"
#include "game/core.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/item.h"
#include "game_work.h"
#include "sdk/eekernel.h"

/* retail called the memory helpers without a prototype in scope (implicit int) */
#define COPY_WORDS CALL_UNPROTOTYPED(s32, Memory_CopyWords, (void *, const void *, s32))

void SaveData_PackBuffer(void) {
    void *buf = stage_asset_buf_a;
    SavePackBuffer *pack = buf;

    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(pack, 0x3A00);
    core_w44_d_sync_slot_transforms();
    Vector_Copy(save_camera_anchor.vec0, game_camera.pos);
    Vector_Copy(save_camera_anchor.vec1, game_camera.rot);
    save_camera_anchor.active_flag = current_stage_id;
    COPY_WORDS(pack->clock_state, &game_clock_state, 6);
    COPY_WORDS(pack->render_work, &player_render_work, 0x80);
    COPY_WORDS(pack->game_work, &game_work_state, 0x140);
    COPY_WORDS(pack->field_state_a, stage_world_flags, 0x640);
    COPY_WORDS(pack->field_state_b, stage_field_state_b, 0x190);
    COPY_WORDS(pack->field_state_c, stage_entity_spawn_flags, 0x320);
    COPY_WORDS(pack->camera_anchor, &save_camera_anchor, 0x10);
    COPY_WORDS(pack->map_state_a, stage_prop_placements, 0x1400);
    COPY_WORDS(pack->map_state_b, stage_actor_placements, 0x1400);
    COPY_WORDS(pack->item_flags_a, ring_icon_flags, 4);
    COPY_WORDS(pack->item_flags_b, item_icon_flags, 0x20);
    COPY_WORDS(pack->ring_counts, ring_owned_counts, 0x20);
    COPY_WORDS(pack->magic_levels, magic_level_table, 0x10);
    pack->valid = 1;
    FlushCache(0);
}
