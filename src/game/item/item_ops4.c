#include "item/item_ops.h"
#include "game/item.h"
#include "game/sound.h"

void Sound_BeginBgmFadeOut(void) {
    if (bgm_driver_state->current_slot != -1) {
        bgm_driver_state->fade_step = 1;
    }

    Sound_ApplyBgmVolume();
}
