/* Scripted math, camera anchor, and clock pause opcodes. */
#ifndef ER_SAVE_SAVE_W32_I_H
#define ER_SAVE_SAVE_W32_I_H

#include "common.h"
#include "game_work.h"
#include "game/core.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
    u8 as_u8;
} SaveW32IValue;

typedef struct {
    SaveW32IValue value; /* 0x00 */
    s32 target; /* 0x04 */
} SaveW32ISlot;

typedef struct {
    s32 active; /* 0x00 */
    s32 pad_04; /* 0x04 */
    SaveW32ISlot slots[7]; /* 0x08 */
} SaveW32ICmd;

extern u8 D_001FFAA3[];

extern void save_w32_j_write_target_s32(s32 *target, s32 value);
extern void save_w32_j_write_target_f32(s32 *dst, f64 value);
void save_w32_i_clear_active(SaveW32ICmd *cmd);
void save_w32_i_eval_atan2(SaveW32ICmd *cmd);
void save_w32_i_project_screen(SaveW32ICmd *cmd);
void save_w32_i_set_camera_anchor(SaveW32ICmd *cmd);
void save_w32_i_eval_rand_mod(SaveW32ICmd *cmd);
void save_w32_i_set_clock_pause(SaveW32ICmd *cmd);
#endif
