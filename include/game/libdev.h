#ifndef ER_GAME_LIBDEV_H
#define ER_GAME_LIBDEV_H

#include "common.h"

void libdev_noop(void);
void craft_clear_preview(void);
s32 craft_roll_variant(s32 mode, s32 tier);
void player_add_hp(s32 amount);
void player_add_mp(s32 amount);
s32 script_vm_is_active(s32 slot_idx);
u32 *script_vm_skip_op(u32 *code_ptr);
#endif
