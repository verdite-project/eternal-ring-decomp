#include "common.h"
#include "include_asm.h"
#include "game/sound.h"
#include "game/core.h"

void Sound_ApplyBgmVolume(void) {
    s32 fade;

    if (bgm_driver_state->current_slot != -1) {
        fade = bgm_driver_state->fade_step;
        bgm_driver_state->volume = game_work_state.bgm_volume * 4 - 1;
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

INCLUDE_ASM(func_00164198);
