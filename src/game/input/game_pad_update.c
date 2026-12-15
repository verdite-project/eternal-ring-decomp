#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/input.h"

void GamePad_Update(void) {
    s32 mode;
    s32 power;

    mode = Pad_GetMode(0, 0);
    player_render_work.pad_mode = mode;
    if (game_work_state.ring_menu_open_timer == 0) {
        if (game_work_state.pressure_mode != 0) {
            if (mode == PAD_MODE_DIGITAL) {
                Pad_RequestAnalog(0, 0, 0);
            } else if (mode == PAD_MODE_ANALOG) {
                Pad_RequestPressure(0, 0);
            }
        } else if (mode == PAD_MODE_PRESSURE) {
            Pad_RequestAnalog(0, 0, 0);
        }
    }

    Memory_CopyWords(&pad_report, Pad_GetReport(0, 0), sizeof(PadReport) / sizeof(u32));
    if (player_render_work.pad_mode == PAD_MODE_NONE) {
        Memory_ZeroWords(&pad_report, sizeof(PadReport) / sizeof(u32));
    }

    if (player_render_work.rumble_timer != 0) {
        power = player_render_work.rumble_power / (0x21 - player_render_work.rumble_timer);
        if (power >= 0xFF) {
            power = 0xFF;
        }

        if (player_render_work.rumble_timer >= 2) {
            if (game_work_state.rumble_enabled != 0) {
                Pad_SetRumble(0, 0, (u8)power);
            } else {
                Pad_SetRumble(0, 0, 0);
            }
        } else {
            Pad_SetRumble(0, 0, 0);
        }

        player_render_work.rumble_timer--;
    }

    game_work_state.prev_pressure_mode = game_work_state.pressure_mode;
}
