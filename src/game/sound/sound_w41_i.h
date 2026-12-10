#ifndef ER_SOUND_SOUND_W41_I_H
#define ER_SOUND_SOUND_W41_I_H

#include "common.h"
#include "game/sound.h"

typedef struct {
    u8 bytes[4]; /* 0x00 */
} SoundW41IBgmTag;

extern SoundW41IBgmTag D_0035C1C0[];
extern s32 bgm_iop_header_addr;
extern s32 bgm_iop_sample_addr;
#endif
