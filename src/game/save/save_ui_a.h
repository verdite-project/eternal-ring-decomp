/* Scripted camera look-at, acceleration/sign math, and random opcodes. */
#ifndef ER_SAVE_SAVE_UI_A_H
#define ER_SAVE_SAVE_UI_A_H

#include "common.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveUiAValue;

typedef struct {
    SaveUiAValue value; /* 0x00 */
    s32 target; /* 0x04 */
} SaveUiASlot;

typedef struct {
    s32 active; /* 0x00 */
    s32 dst_type; /* 0x04 */
    SaveUiASlot slots[15]; /* 0x08 */
    f32 extra_value; /* 0x80 */
    s32 state_flags; /* 0x84 */
    s32 timer; /* 0x88 */
    s32 duration; /* 0x8C */
    s32 pad_90; /* 0x90 */
    f32 step_pitch; /* 0x94 */
    f32 step_yaw; /* 0x98 */
    f32 target_pitch; /* 0x9C */
    f32 target_yaw; /* 0xA0 */
} SaveUiACmd;

extern void save_w32_j_write_target_f32(s32 *dst, f64 value);
void save_ui_a_set_random_unit(SaveUiACmd *cmd);
#endif
