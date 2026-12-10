#include "item/item_ops.h"
#include "game/item.h"
#include "game/sound.h"

void Sound_StepAndPollBgm(void) {
    Sound_UpdateBgm();
    SoundDriver_Remote(1, 0x81020, D_01B7BA00);
    Sound_UpdateSeVoices();
    SoundDriver_FlushCommands();
    bgm_driver_state->bgm_counter++;
}
