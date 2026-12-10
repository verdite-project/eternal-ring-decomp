#include "script/event_ops.h"
#include "game/item.h"
#include "game/script.h"

void script_op_stop_effect(ScriptCmd *cmd) {
    Sound_StopStream();
    cmd->opcode = 0;
}

ModelInstance *script_get_target_entity(s32 kind, s32 index) {
    switch (kind) {
    case 0:
        return &stage_model_slots[index];
    case 1:
        return &stage_prop_model_slots[index];
    case 2:
        return &stage_actor_model_slots[index];
    case 3:
        return &stage_item_model_slots[index];
    case -1:
        return (ModelInstance *)script_vm_current->target;
    }
}
