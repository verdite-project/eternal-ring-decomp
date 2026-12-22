/* Scripted event trigger and dialog start opcode handlers. */
#include "common.h"
#include "save/save_menu.h"
#include "game/item.h"
#include "game/ui.h"
#include "game/collision.h"
#include "game/entity.h"

void script_op_trigger_event_12a8c8(ScriptCmd *cmd) {
    Inventory_AddItem(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    cmd->opcode = 0;
}

void script_op_trigger_event_121720(ScriptCmd *cmd) {
    func_00121720();
    cmd->opcode = 0;
}

void script_op_start_dialog(ScriptCmd *cmd) {
    if (player_combat_flag[0] == 0 && game_work_state.ring_menu_open_timer == 0) {
        RingSelectBar_Hide();
        game_work_state.ring_menu_open_timer = 1;
        game_work_state.dialog_trigger = 1;
        game_work_state.dialog_id = cmd->args[0].value.as_u16;
    }

    cmd->opcode = 0;
}
