#include "common.h"
#include "sound/sound_ops_a.h"
#include "game/sound.h"

s32 sound_ops_a_remote_stream_cmd(void) {
    return SoundDriver_Remote(1, 0x30B0);
}
