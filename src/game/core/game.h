/* Shared core game work structs and global declarations for Eternal Ring. */
#ifndef ER_CORE_GAME_H
#define ER_CORE_GAME_H

#include "common.h"
#include "game/input.h"
#include "game_work.h"
#include "actor.h"

typedef struct {
    u32 pad00; /* 0x000 */
    u16 part_count; /* 0x004 */
    u16 pad06; /* 0x006 */
    u32 pad08[0x54]; /* 0x008 */
    u8 pad158[3]; /* 0x158 */
    u8 tex_shifted; /* 0x15B */
    u32 pad15C[9]; /* 0x15C */
} EntityModelSlot;

extern u32 game_clock_state[];
extern GameWork game_work_state;
extern EntityModelSlot entity_model_slots[0x100];
extern u32 game_frame_counter;
extern char *tex_table_base_ptr;

void func_00103F68(EntityModelSlot *slot);
#endif
