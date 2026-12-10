/* Player render work initialization and camera vector reset. */
#ifndef ER_CORE_CORE_W43_I_H
#define ER_CORE_CORE_W43_I_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game_work.h"

extern sceVu0FMATRIX identity_matrix;
extern ModelInstance player_actor_data;
extern GameWork game_work_state;

extern void Memory_ZeroWords(void *dst, s32 word_count);
#endif
