#ifndef ER_SOUND_SOUND_W47_E_H
#define ER_SOUND_SOUND_W47_E_H

#include "common.h"
#include "game/item.h"

typedef struct {
    u8 category; /* 0x00 */
    u8 pad_01[3]; /* 0x01 */
} SoundW47EItemCategoryEntry;

extern SoundW47EItemCategoryEntry D_00348140[];
#endif
