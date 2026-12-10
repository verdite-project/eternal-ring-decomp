#include "common.h"
#include "core/game.h"
#include "game/sound.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"

void Sound_FreeStageBgm(void) {
    s32 failed = 0;
    s32 i;
    s32 none; /* the -1 is loaded before the loop counter only through a local */

    SoundDriver_StopSequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]);
    for (i = 3; i >= 0; i--) {
        if (bgm_driver_state->seq_ids[i] != -1) {
            failed += SoundDriver_FreeSequence(bgm_driver_state->seq_ids[i]);
        }
    }

    failed += SoundDriver_FreeVoice(bgm_driver_state->voice_ids[0]);
    bgm_driver_state->current_slot = -1;
    bgm_driver_state->volume = 0;
    for (i = 3; i >= 0; i--) {
        bgm_driver_state->voice_ids[i] = 0;
    }

    none = -1;
    for (i = 3; i >= 0; i--) {
        bgm_driver_state->seq_ids[i] = none;
    }

    for (i = 3; i >= 0; i--) {
        bgm_driver_state->slot_active[i] = 0;
    }

    bgm_driver_state->fade_step = 0;
    if (failed != 0) {
        game_work_state.bgm_free_failed = 1;
    }

    FlushCache(0);
    sceGsSyncV(0);
}
