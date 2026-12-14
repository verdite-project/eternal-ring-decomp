/* Scripted SE stop, camera offset clear, and no-op stub opcode handlers. */
#include "common.h"
#include "save/save_menu.h"
#include "game/item.h"
#include "actor.h"

void script_op_stop_actor_se(ScriptCmd *cmd) {
    ActorCtrl *slot = &active_actor_slots[cmd->args[0].value.as_s32];

    if (slot->voice_id[0] < 0x50U) {
        Sound_StopOrFadeSeSlot(slot->voice_id[0], 1);
        slot->voice_id[0] = 0x50U;
    }

    cmd->opcode = 0;
}

void script_op_clear_camera_offset(ScriptCmd *cmd) {
    player_render_work.aura_timer_a = 0;
    player_render_work.aura_timer_b = 0;
    player_render_work.aura_timer_c = 0;
    player_render_work.aura_timer_d = 0;
    cmd->opcode = 0;
}

void script_op_noop_stub(ScriptCmd *cmd) {
    cmd->opcode = 0;
}
