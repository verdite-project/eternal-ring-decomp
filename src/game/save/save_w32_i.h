/* Scripted math, camera anchor, and clock pause opcodes. */
#ifndef ER_SAVE_SAVE_W32_I_H
#define ER_SAVE_SAVE_W32_I_H

#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/script.h"

extern u8 D_001FFAA3[];

void save_w32_i_clear_active(ScriptCmd *cmd);
void save_w32_i_eval_atan2(ScriptCmd *cmd);
void save_w32_i_project_screen(ScriptCmd *cmd);
void save_w32_i_set_camera_anchor(ScriptCmd *cmd);
void save_w32_i_eval_rand_mod(ScriptCmd *cmd);
void save_w32_i_set_clock_pause(ScriptCmd *cmd);
#endif
