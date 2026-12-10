#ifndef ER_GAME_LIBDEV_H
#define ER_GAME_LIBDEV_H

#include "common.h"
#include "actor.h"

void libdev_noop(void);
void craft_clear_preview(void);
s32 craft_roll_variant(s32 mode, s32 tier);
void player_add_hp(s32 amount);
void player_add_mp(s32 amount);
s32 script_vm_is_active(s32 slot_idx);
u32 *script_vm_skip_op(u32 *code_ptr);
void func_001BAF58(void);
void func_001BB030(s16 *level_ptr);
void func_001BBD78(s32 sound_id);
void func_001BB2C8(void);
void func_001BB750(void);
void func_001BBF40(s32 exp_gain, s32 play_se);
s32 actor_update_range_flag(ActorCtrl *slot);
void player_award_enemy_exp(ActorData *data);
#endif
