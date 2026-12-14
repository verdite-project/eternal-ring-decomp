#include "common.h"
#include "include_asm.h"
#include "game/sound.h"
#include "game/core.h"

void Sound_ApplyBgmVolume(void) {
    s32 fade;

    if (bgm_driver_state->current_slot != -1) {
        fade = bgm_driver_state->fade_step;
        bgm_driver_state->volume = game_work_state.volume[0] * 4 - 1;
        if (fade != 0) {
            bgm_driver_state->volume = bgm_driver_state->volume - fade * 4;
        }

        if (bgm_driver_state->volume <= 0) {
            bgm_driver_state->volume = 1;
        }

        SoundDriver_SetSequenceVolume(bgm_driver_state->seq_ids[bgm_driver_state->current_slot],
                bgm_driver_state->volume);
    }
}

void func_00164198(void) {
    s32 slot;
    u32 last_day_hour;

    if (bgm_driver_state->mode != 1) {
        slot = 0;
    } else {
        /* hours counted from 6:00; past the twelfth the night track plays */
        last_day_hour = 11;
        slot = (game_clock_state.hour - 6 & 0xFF) > last_day_hour ? 2 : 0;
    }

    bgm_driver_state->slot_active[slot] = 1;
    bgm_driver_state->current_slot = slot;
    bgm_driver_state->fade_step = 0;
    Sound_ApplyBgmVolume();
    SoundDriver_PlaySequence(bgm_driver_state->seq_ids[slot], 1);
    Sound_ApplyBgmVolume();
}
