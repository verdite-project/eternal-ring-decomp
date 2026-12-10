#include "item/item_ops.h"
#include "game/item.h"
#include "game/sound.h"

void Sound_StepAndPollBgm(void) {
    func_00163CA8();
    SoundDriver_Remote(1, 0x81020, D_01B7BA00);
    func_001649F8();
    SoundDriver_FlushCommands();
    bgm_driver_state->bgm_counter++;
}
