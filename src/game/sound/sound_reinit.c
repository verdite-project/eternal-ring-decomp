#include "common.h"
#include "game/item.h"
#include "game/sound.h"

void Sound_InitAudioNoReverb(void) {
    SoundDriver_Init();
    SoundDriver_Remote(1, 0x100, 0xA, 0x800);
    Sound_InitSePointers();
    CALL_UNPROTOTYPED(s32, Sound_ClearSeVoiceSlots, (void))();
    bgm_driver_state_buf.current_slot = -1;
    bgm_driver_state = &bgm_driver_state_buf;
    SoundDriver_EnableOutput();
    voice_stream_located = 0;
}
