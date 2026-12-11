/*
 * func_00164198 (0x164198): near 5 of 34.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "core/game.h"
#include "game/sound.h"

void func_00164120(void) {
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
        SoundDriver_SetSequenceVolume(
                bgm_driver_state->seq_ids[bgm_driver_state->current_slot], bgm_driver_state->volume);
    }
}

void func_00164198(void) {
    s32 slot;
    u8 hour;

    if (bgm_driver_state->mode != 1) {
        slot = 0;
    } else {
        slot = (((u8 *)game_clock_state)[3] - 6 & 0xFF) > 11 ? 2 : 0;
    }
    bgm_driver_state->slot_active[slot] = 1;
    bgm_driver_state->current_slot = slot;
    bgm_driver_state->fade_step = 0;
    func_00164120();
    SoundDriver_PlaySequence(bgm_driver_state->seq_ids[slot], 1);
    func_00164120();
}
