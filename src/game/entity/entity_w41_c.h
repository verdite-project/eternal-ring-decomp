/* Player HP, MP, and elemental level recovery helpers. */
#ifndef ER_ENTITY_ENTITY_W41_C_H
#define ER_ENTITY_ENTITY_W41_C_H

#include "common.h"
#include "game_work.h"

extern GameWork game_work_state;

extern void func_001BB030(s16 *level_ptr);
void entity_w41_c_add_hp(s32 amount);
void entity_w41_c_add_mp(s32 amount);
void entity_w41_c_add_element_exp(s32 elem_idx, s32 amount);
#endif
