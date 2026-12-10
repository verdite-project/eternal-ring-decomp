/* Shared core game work structs and global declarations for Eternal Ring. */
#ifndef ER_CORE_GAME_H
#define ER_CORE_GAME_H

#include "common.h"
#include "game/input.h"
#include "game_work.h"
#include "actor.h"

extern u32 game_clock_state[];
extern GameWork game_work_state;
extern u32 game_frame_counter;
extern char *tex_table_base_ptr;

void func_00103F68(ModelInstance *slot);
#endif
