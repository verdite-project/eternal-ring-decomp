/* Script event opcode handlers and shared script VM types. */
#ifndef ER_SCRIPT_EVENT_OPS_H
#define ER_SCRIPT_EVENT_OPS_H

#include "common.h"
#include "core/game.h"
#include "actor.h"
#include "game/script.h"

typedef struct {
    s32 state; /* 0x00 */
    s32 busy; /* 0x04 */
    s32 pad_08[2]; /* 0x08 */
} ScriptExternalState;

extern u8 D_001FFAA4[];
extern ScriptExternalState D_0034B6E0;
extern ModelInstance *stage_model_slots;
extern ModelInstance *stage_prop_model_slots;
extern ModelInstance *stage_actor_model_slots;

void script_op_nop(ScriptCmd *cmd);
void script_op_wait(ScriptCmd *cmd);
void script_op_run_async_task(ScriptCmd *cmd);
void script_op_reset_state(ScriptCmd *cmd);
void script_op_set_pair(ScriptCmd *cmd);
void script_op_set_packed_pair(ScriptCmd *cmd);
void script_op_get_packed_pair(ScriptCmd *cmd);
void script_op_query_range_a(ScriptCmd *cmd);
void script_op_query_range_b(ScriptCmd *cmd);
void script_op_clear_flags(ScriptCmd *cmd);
void script_op_set_range_params(ScriptCmd *cmd);
void script_op_trigger_action_a(ScriptCmd *cmd);
void script_op_trigger_action_b(ScriptCmd *cmd);
void script_op_stop_effect(ScriptCmd *cmd);
void script_op_stop(ScriptCmd *cmd);
void script_op_set_entity_state(ScriptCmd *cmd);
void script_op_wait_entity_done(ScriptCmd *cmd);
void script_op_enable_flag(ScriptCmd *cmd);
void script_op_disable_flag(ScriptCmd *cmd);
void script_op_fade_color_lerp(ScriptCmd *cmd);
void script_op_set_camera_params(ScriptCmd *cmd);
void script_op_wait_input_mask(ScriptCmd *cmd);
void script_op_set_entity_sub_flag(ScriptCmd *cmd);
void script_op_move_entity_to(ScriptCmd *cmd);
#endif
