#ifndef ER_ITEM_ITEM_OPS_H
#define ER_ITEM_ITEM_OPS_H

#include "common.h"
#include "core/display.h"
#include "core/game.h"
#include "game/sound.h"

extern s32 D_00330940[][128];
extern s32 D_00340940[];
extern u8 D_01B7BA00[];

extern s32 item_w29_c_load_se_voice_bank(void);
extern void save_card_b_cd_seek_last(s32 offset);
void Sound_QueueBgmPack(s32 bgm_id, BgmPackHeader *pack_header);
#endif
