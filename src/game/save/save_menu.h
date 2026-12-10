/* Scripted fog, camera, dialog, rumble, and effect event opcode handlers. */
#ifndef ER_SAVE_SAVE_MENU_H
#define ER_SAVE_SAVE_MENU_H

#include "common.h"
#include "game/math.h"
#include "game_work.h"
#include "actor.h"
#include "game/player.h"
#include "game/core.h"
#include "game/script.h"

extern f32 D_001FF310[];

void script_op_set_fog_range(ScriptCmd *cmd);
void script_op_reset_fog_range(ScriptCmd *cmd);
void script_op_apply_camera_anchor(ScriptCmd *cmd);
void script_op_set_actor_motion(ScriptCmd *cmd);
void script_op_trigger_event_12a8c8(ScriptCmd *cmd);
void script_op_trigger_event_121720(ScriptCmd *cmd);
void script_op_start_dialog(ScriptCmd *cmd);
void script_op_set_rumble(ScriptCmd *cmd);
void script_op_stop_actor_se(ScriptCmd *cmd);
void script_op_clear_camera_offset(ScriptCmd *cmd);
void script_op_noop_stub(ScriptCmd *cmd);
void script_op_spawn_effect(ScriptCmd *cmd);
#endif
