#include "common.h"
#include "include_asm.h"
#include "game/sound.h"
#include "game/core.h"

void Sound_UpdateBgm(void) {
    s32 mode;
    s32 next;
    s32 slot;

    if (bgm_driver_state->current_slot == -1) {
        return;
    }

    if (bgm_driver_state->fade_step > 0) {
        bgm_driver_state->fade_step++;
        Sound_ApplyBgmVolume();
    }

    if (SoundDriver_IsSequencePlaying(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]) !=
            0) {
        return;
    }

    mode = bgm_driver_state->mode;
    if (mode == 1) {
        slot = bgm_driver_state->current_slot;
        next = slot;
        if (slot == 1) {
            next = 2;
        }

        if (slot == 3) {
            next = 0;
        }

        if (slot == 0 && game_clock_state.hour >= 18) {
            next = 1;
        }

        if (slot == 2 && game_clock_state.hour >= 6 && game_clock_state.hour <= 18) {
            next = 3;
        }

        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
        bgm_driver_state->current_slot = next;
        bgm_driver_state->slot_active[next] = 1;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        Sound_ApplyBgmVolume();
    } else if (mode == 2) {
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
        bgm_driver_state->current_slot++;
        if (bgm_driver_state->current_slot == 2) {
            bgm_driver_state->current_slot = 1;
        }

        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        Sound_ApplyBgmVolume();
    } else if (mode == 0) {
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        Sound_ApplyBgmVolume();
    }
}

void Sound_StepBgmSlot(s32 step) {
    s32 mode;

    if (SoundDriver_IsSequencePlaying(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]) !=
            0) {
        SoundDriver_StopSequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]);
        mode = bgm_driver_state->mode;
        if (mode == 1) {
            bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
            bgm_driver_state->current_slot += step;
            if (bgm_driver_state->current_slot == 4) {
                bgm_driver_state->current_slot = 0;
            }

            if (bgm_driver_state->current_slot < 0) {
                bgm_driver_state->current_slot = 3;
            }

            bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
            bgm_driver_state->fade_step = 0;
            SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        } else if (mode == 2) {
            bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
            bgm_driver_state->current_slot = bgm_driver_state->current_slot == 0;
            bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
            bgm_driver_state->fade_step = 0;
            SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        } else if (mode == 0) {
            bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
            bgm_driver_state->fade_step = 0;
            SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        }
    }
}
