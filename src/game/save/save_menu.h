/* Scripted fog, camera, dialog, rumble, and effect event opcode handlers. */
#ifndef ER_SAVE_SAVE_MENU_H
#define ER_SAVE_SAVE_MENU_H

#include "common.h"
#include "game/math.h"
#include "game_work.h"
#include "actor.h"
#include "game/player.h"
#include "game/core.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
    u16 as_u16;
    u8 as_u8;
} ScriptMenuValue;

typedef struct {
    ScriptMenuValue value; /* 0x00 */
    s32 target; /* 0x04 */
} ScriptMenuSlot;

typedef struct {
    s32 active; /* 0x00 */
    s32 pad_04; /* 0x04 */
    ScriptMenuSlot slots[8]; /* 0x08 */
} ScriptMenuCmd;

extern f32 D_001FF310[];

void script_op_set_fog_range(ScriptMenuCmd *cmd);
void script_op_reset_fog_range(ScriptMenuCmd *cmd);
void script_op_apply_camera_anchor(ScriptMenuCmd *cmd);
void script_op_set_actor_motion(ScriptMenuCmd *cmd);
void script_op_trigger_event_12a8c8(ScriptMenuCmd *cmd);
void script_op_trigger_event_121720(ScriptMenuCmd *cmd);
void script_op_start_dialog(ScriptMenuCmd *cmd);
void script_op_set_rumble(ScriptMenuCmd *cmd);
void script_op_stop_actor_se(ScriptMenuCmd *cmd);
void script_op_clear_camera_offset(ScriptMenuCmd *cmd);
void script_op_noop_stub(ScriptMenuCmd *cmd);
void script_op_spawn_effect(ScriptMenuCmd *cmd);
#endif
