#include "script/event_ops.h"
#include "game/item.h"
#include "game/script.h"

void script_op_stop_effect(ScriptOpContext *cmd) {
    Sound_StopStream();
    cmd->active = 0;
}

s32 script_get_target_entity(s32 kind, s32 index) {
    switch (kind) {
    case 0:
        return (s32)&stage_model_slots[index];
    case 1:
        return (s32)&stage_prop_model_slots[index];
    case 2:
        return (s32)&stage_actor_model_slots[index];
    case 3:
        return (s32)&stage_item_model_slots[index];
    case -1:
        return D_0035C380->target;
    }
}
