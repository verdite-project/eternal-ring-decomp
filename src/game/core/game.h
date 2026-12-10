/* Shared core game work structs and global declarations for Eternal Ring. */
#ifndef ER_CORE_GAME_H
#define ER_CORE_GAME_H

#include "common.h"
#include "input/pad.h"
#include "game_work.h"
#include "actor.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} SplitWord;

typedef struct {
    f32 camera_matrix[4][4]; /* 0x000 */
    u8 pad40[0x30]; /* 0x040 */
    f32 fog_scroll_delta[3]; /* 0x070 */
    u8 pad7C[0x12C]; /* 0x07C */
    s32 pad_mode; /* 0x1A8 */
    u8 pad1AC[0x0C]; /* 0x1AC */
    s16 rumble_power; /* 0x1B8 */
    s16 rumble_timer; /* 0x1BA */
    s16 overlay_timer; /* 0x1BC */
    u16 pad1BE; /* 0x1BE */
} RenderWorkState;

typedef struct {
    u32 pad00; /* 0x000 */
    u16 part_count; /* 0x004 */
    u16 pad06; /* 0x006 */
    u32 pad08[0x54]; /* 0x008 */
    u8 pad158[3]; /* 0x158 */
    u8 tex_shifted; /* 0x15B */
    u32 pad15C[9]; /* 0x15C */
} EntityModelSlot;

extern PadReport pad_report;
extern u32 game_clock_state[];
extern RenderWorkState player_render_work;
extern GameWork game_work_state;
extern EntityModelSlot entity_model_slots[0x100];
extern u32 game_frame_counter;
extern SplitWord pad_buttons_held;
extern char *tex_table_base_ptr;

void func_00103F68(EntityModelSlot *slot);
#endif
