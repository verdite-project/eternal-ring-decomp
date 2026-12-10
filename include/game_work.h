#ifndef ER_GAME_WORK_H
#define ER_GAME_WORK_H

#include "common.h"

/* The game's persistent state block (game_work_state): the player's stats, options and
   story flags. */
typedef struct {
    s16 level;
    u8 pad_02[2];
    s16 cur_hp;
    s16 max_hp;
    s16 cur_mp;
    s16 max_mp;
    s32 exp;
    u8 pad_10[8];
    s32 next_exp;
    u8 pad_1C;
    u8 unk_1D;
    u8 pad_1E[0x12];
    s16 elem_levels[8];
    u8 pad_40[0x31];
    s8 rumble_enabled;
    u8 pad_72;
    s8 pressure_mode;
    u8 pad_74[2];
    u8 prev_pressure_mode;
    u8 pad_77[0x191];
    u8 boot_flags[4];
    u8 pad_20C[2];
    u16 unk_20E;
    u8 pad_210[3];
    s8 clock_pause_a;
    s8 clock_pause_b;
    u8 pad_215[5];
    u8 cam_anchor_flag_a;
    u8 cam_anchor_flag_b;
    u8 unk_21C;
    u8 unk_21D;
    u8 unk_21E;
    u8 pad_21F[0x4D];
    s8 unk_26C;
    u8 pad_26D[0x17];
    s8 dialog_trigger;
    u8 pad_285[3];
    u32 mode_flags;
    u8 pad_28C[2];
    u16 dialog_id;
    u8 pad_290[4];
    u8 overlay_queue[4];
    u8 pad_298[0x268];
} GameWork;
#endif
