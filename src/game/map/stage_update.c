#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/input.h"
#include "game/item.h"
#include "game/map.h"
#include "game/script.h"
#include "include_asm.h"

INCLUDE_ASM(func_00126250);

void Stage_Update(void) {
    u8 unused[0x20]; /* unused frame space, as in retail */
    ModelInstance *model;

    (void)unused;
    stage_update_table[current_stage_id]();
    if (game_work_state.unk_26C == 0) {
        if (item_use_request.pending != 0) {
            func_0012AA70(item_use_request.item_id);
            item_use_request.pending = 0;
            item_use_request.item_id = 0;
        }

        if (game_work_state.clock_pause_b == 0) {
            if ((pad_buttons_held & 1) && (pad_buttons_pressed & 1) &&
                    game_work_state.active_item != 0) {
                func_0012AA70(game_work_state.active_item);
            }

            if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                if (player_render_work.unk_160 != 0xFF) {
                    model = player_render_work.unk_F8;
                    if (model->info->unk_6C != 0) {
                        Script_StartVm(model->info->unk_6C, model);
                    } else {
                        player_render_work.unk_162 = 0;
                        game_work_state.clock_pause_b = 1;
                        game_work_state.cam_anchor_flag_b = 2;
                    }
                } else {
                    model = player_render_work.unk_F8;
                    if (model != NULL && model->info->unk_6C != 0) {
                        Script_StartVm(model->info->unk_6C, model);
                    }
                }
            }
        }
    }

    if (stage_control->unk_121 != 0) {
        D_002059F0.scale[0] = 640.0f;
        D_002059F0.scale[1] = 640.0f;
        D_002059F0.rot[2] = (game_camera.rot[1] + PI) * 0.25f +
                            (f32)(game_frame_counter & 0x7FFF) * PI * (1.0f / 32768.0f);
    }
}
