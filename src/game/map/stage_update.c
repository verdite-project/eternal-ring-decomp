#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/input.h"
#include "game/item.h"
#include "game/map.h"
#include "game/script.h"

void Stage_InitOrbActorFlags(void) {
    s32 i;

    stage_actor_model_slots[0].flags |= 0x2;
    for (i = 2; i < 15; i++) {
        stage_actor_model_slots[i].flags |= 0x2;
    }

    /* Keeping the second flag pass separate preserves the order of the final stores. */
    stage_actor_model_slots[9].flags |= 0x2;
    stage_actor_model_slots[10].flags |= 0x2;
    stage_actor_model_slots[11].flags |= 0x2;
    stage_actor_model_slots[12].flags |= 0x2;
    stage_actor_model_slots[13].flags |= 0x2;
    stage_actor_model_slots[14].flags |= 0x2;
    stage_actor_model_slots[9].flags |= 0x1;
    stage_actor_model_slots[0].flags |= 0x80;
    stage_actor_model_slots[2].flags |= 0x80;
    stage_actor_model_slots[3].flags |= 0x80;
    stage_actor_model_slots[4].flags |= 0x80;
    stage_actor_model_slots[5].flags |= 0x80;
    stage_actor_model_slots[6].flags |= 0x80;
    stage_actor_model_slots[7].flags |= 0x80;
    stage_actor_model_slots[8].flags |= 0x80;
    stage_actor_model_slots[9].flags |= 0x80;
    stage_actor_model_slots[10].flags |= 0x80;
    stage_actor_model_slots[11].flags |= 0x80;
    stage_actor_model_slots[12].flags |= 0x80;
    stage_actor_model_slots[13].flags |= 0x80;
    stage_actor_model_slots[14].flags |= 0x80;
}

void Stage_Update(void) {
    u8 unused[0x20]; /* unused frame space, as in retail */
    ModelInstance *model;

    (void)unused;
    stage_update_table[current_stage_id]();
    if (game_work_state.ring_menu_open_timer == 0) {
        if (item_use_request.pending != 0) {
            Item_Use(item_use_request.item_id);
            item_use_request.pending = 0;
            item_use_request.item_id = 0;
        }

        if (game_work_state.clock_pause_b == 0) {
            if ((pad_buttons_held & 1) && (pad_buttons_pressed & 1) &&
                    game_work_state.active_item != 0) {
                Item_Use(game_work_state.active_item);
            }

            if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                if (player_render_work.pickup_index != 0xFF) {
                    model = player_render_work.interaction_target;
                    if (model->info->interaction_script_id != 0) {
                        Script_StartVm(model->info->interaction_script_id, model);
                    } else {
                        player_render_work.pickup_frame = 0;
                        game_work_state.clock_pause_b = 1;
                        game_work_state.cam_anchor_flag_b = 2;
                    }
                } else {
                    model = player_render_work.interaction_target;
                    if (model != NULL && model->info->interaction_script_id != 0) {
                        Script_StartVm(model->info->interaction_script_id, model);
                    }
                }
            }
        }
    }

    if (stage_control->settings.unk_A1 != 0) {
        D_002059F0.scale[0] = 640.0f;
        D_002059F0.scale[1] = 640.0f;
        D_002059F0.rot[2] = (game_camera.rot[1] + PI) * 0.25f +
                            (f32)(game_frame_counter & 0x7FFF) * PI * (1.0f / 32768.0f);
    }
}
