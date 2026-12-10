#include "item/item_ops.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/item.h"
#include "game/sound.h"

void Sound_FreeExtraVoiceAndReset(void) {
    s32 freed;

    freed = SoundDriver_FreeVoice(bgm_driver_state->se_voice);
    Sound_ClearSeVoiceSlots();
    if (freed != 0) {
        game_work_state.sound_free_failed = 1;
    }

    FlushCache(0);
    sceGsSyncV(0);
    Sound_StopStream();
    sceGsSyncV(0);
}

void Sound_FadeOutAndStopAll(void) {
    if (bgm_driver_state->current_slot != -1 && bgm_driver_state->fade_step == 0) {
        bgm_driver_state->fade_step = 1;
    }

    Sound_ForceFadeAllSeVoices();
    Sound_StopStream();
}
