#include "common.h"
#include "game/script.h"
#include "game_work.h"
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

void ScriptOp_ClearAuraTimers(ScriptCmd *cmd) {
    player_render_work.aura_timers[AURA_BLESS] = 0;
    player_render_work.aura_timers[AURA_INVISIBLE] = 0;
    player_render_work.aura_timers[AURA_PROTECT] = 0;
    player_render_work.aura_timers[AURA_ORBITER] = 0;
    cmd->opcode = 0;
}

void script_op_noop_stub(ScriptCmd *cmd) {
    cmd->opcode = 0;
}
