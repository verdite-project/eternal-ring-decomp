#include "common.h"
#include "game/core.h"
#include "game/ring.h"
#include "game/ui.h"

void RingCharge_Update(void) {
    u8 ring;
    s32 scale;
    s32 frames;

    if (game_work_state.status_timers[2] > 0) {
        game_work_state.ring_charge = -1;

        return;
    }

    ring = game_work_state.equipped_rings[game_work_state.ring_slot];
    scale = (game_work_state.accessory_flags & ACCESSORY_CLARITY) ? 8 : 10;
    if (ring == 0 || ring == 0x7F) {
        game_work_state.ring_charge = 0;
        game_work_state.ring_charge_count = 0;

        return;
    }

    if (game_work_state.ring_charge <= 0) {
        game_work_state.ring_charge = game_work_state.ring_charge_count = 1;
        frames = spell_entry_table[ring].charge_time;
        frames = frames * scale / 8;
        if (frames <= 10) {
            frames = 10;
        }

        game_work_state.ring_charge_frames = frames;

        return;
    }

    if (game_work_state.cam_anchor_flag_b == 0) {
        game_work_state.ring_charge_count++;
    }

    if (game_work_state.ring_charge_count >= game_work_state.ring_charge_frames) {
        game_work_state.ring_charge_count = game_work_state.ring_charge_frames;
    }

    game_work_state.ring_charge =
            game_work_state.ring_charge_count * 100 / game_work_state.ring_charge_frames;
    if (game_work_state.ring_charge == 0) {
        game_work_state.ring_charge = 1;
    }
}
