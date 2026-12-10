/* Shared core game work structs and global declarations for Eternal Ring. */
#ifndef ER_CORE_GAME_H
#define ER_CORE_GAME_H

#include "common.h"
#include "game/input.h"
#include "game_work.h"
#include "actor.h"

/* the in-game clock (game_clock_state, 6 words, saved whole) */
typedef struct {
    u8 pad_00[3];
    u8 hour; /* 0 to 23 */
    u32 unk_04;
    u32 frames; /* counted up by TimeOfDay_Tick */
    u32 unk_0C[3];
} GameClock;

extern GameClock game_clock_state;
extern GameWork game_work_state;
extern u32 game_frame_counter;
extern char *tex_table_base_ptr;
#endif
