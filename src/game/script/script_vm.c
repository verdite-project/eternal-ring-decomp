/* The script VM: starting and stepping the VMs, the bytecode loop, operand and variable access
   and the first command handlers. */
#include "common.h"
#include "game/libdev.h"
#include "game/script.h"
#include "game/effect.h"
#include "game/ui.h"

static void Script_FillWords(void *dst, s32 count, s32 value) {
    s32 *word = dst;
    signed remaining = count; /* s32 (the typedef) compiles this loop differently */

    while (remaining-- != 0) {
        *word++ = value;
    }
}

void Script_InitVms(u32 *code) {
    s32 i;

    D_0035C550 = code;
    D_0035C54C = 0;
    for (i = 0; i < 24; i++) {
        script_vm_contexts[i].code = D_0035C550;
        Script_FillWords(script_vm_contexts[i].cmds, sizeof(ScriptCmd) / sizeof(s32), 0);
        script_vm_contexts[i].script_id = 0;
    }

    Script_BindModelTables();
}

s32 Script_StartVm(s32 script_id, ModelInstance *target) {
    u8 reserved[0x50]; /* unused: retail reserves the stack space */
    ScriptVm *vm = NULL;
    u32 i;
    u32 word;
    s32 arg;
    u32 j;

    (void)reserved;
    for (i = 0; i < 24; i++) {
        if (script_vm_contexts[i].script_id == 0) {
            vm = &script_vm_contexts[i];
            break;
        }
    }

    if (vm == NULL) {
        D_001FF990[0] = 1;

        return 0;
    }

    vm->target = target;
    vm->script_id = script_id;
    vm->code = D_0035C550;
    while (1) {
        word = *vm->code;
        arg = word & 0xFFFF;
        if ((word >> 16) == 0x190 && arg == script_id) {
            break;
        }

        vm->code = script_vm_skip_op(vm->code);
    }

    for (j = 0; j < 16; j++) {
        vm->cmds[j].opcode = 0;
    }

    return i;
}

s32 script_vm_is_active(s32 slot_idx) {
    return script_vm_contexts[slot_idx].script_id != 0;
}

s32 Script_FindFreeCommandSlot(ScriptVm *vm) {
    s32 i;
    s32 slot;

    for (i = 0; i < 16; i++) {
        if (vm->cmds[i].opcode == 0) {
            return i;
        }
    }

    slot = 16;
    if (i == slot) {
        script_command_overflow[0] = 1;
        slot = 0;
    }

    return slot;
}

u32 *script_vm_skip_op(u32 *code) {
    u32 word = *code;
    u32 arg = word & 0xFFFF;

    code += 1;
    switch (word >> 16) {
    case 0x190:
    case 0x191:
    case 0x194:
    case 0x195:
    case 0x197:
        break;
    case 0x192:
        code += ((s32)arg >> 8) * 5 + 1;
        break;
    case 0x196:
        code += arg;
        break;
    case 0x19D:
        code += arg + 1;
        break;
    default:
        code += arg * 2;
        break;
    }

    return code;
}

s32 func_001BD028(void) {
    u8 reserved[0x30]; /* unused: retail reserves the stack space */
    ScriptVm *vm;
    s32 i;

    (void)reserved;
    D_0035C54C = 0;
    for (i = 0; i < 24; i++) {
        vm = &script_vm_contexts[i];
        if (vm->script_id != 0) {
            script_vm_current = vm;
            do {
                if (Script_RunVmCommands(vm) != 0) {
                    break;
                }
            } while (save_w41_a_step_vm(vm) != 0);
        }
    }

    return D_0035C54C;
}

s32 func_001BD0C0(void) {
    u8 reserved[0x30]; /* unused: retail reserves the stack space */
    ScriptVm *vm;
    s32 i;

    (void)reserved;
    D_0035C54C = 0;
    for (i = 0; i < 24; i++) {
        vm = &script_vm_contexts[i];
        if (vm->script_id != 0) {
            script_vm_current = vm;
            do {
                if (save_w41_a_update_slots(vm) != 0) {
                    break;
                }
            } while (save_w41_a_step_vm(vm) != 0);
        }
    }

    return D_0035C54C;
}

s32 Script_RunVmCommands(ScriptVm *vm) {
    ScriptCmd *slot;
    s32 *active_ptr;
    s32 count;
    s32 i;

    slot = vm->cmds;
    count = 0;
    active_ptr = &slot->opcode;
    i = 15;
    do {
        s32 opcode = *active_ptr;

        if (opcode != 0) {
            if (opcode & 0x8000) {
                count++;
            } else {
                if (opcode >= 0xC8) {
                    D_0034CE30[opcode - 0xC8](slot);
                } else if (opcode >= 0x64) {
                    D_0034CCA0[opcode - 0x64](slot);
                } else {
                    D_0034CA10[opcode](slot);
                }

                count++;
            }
        }

        slot++;
        i--;
        active_ptr += sizeof(ScriptCmd) / sizeof(s32);
    } while (i >= 0);

    return count;
}

s32 save_w41_a_update_slots(ScriptVm *script) {
    ScriptCmd *slot;
    s32 *active_ptr;
    s32 i;
    s32 mask;

    slot = script->cmds;
    mask = 0x7FFFF;
    D_0035C54C = 0;
    active_ptr = &slot->opcode;
    i = 15;
    do {
        s32 opcode = *active_ptr;

        if (opcode != 0) {
            if (opcode & 0x8000) {
                s32 idx = opcode & mask;

                if (idx >= 0xC8) {
                    D_0034CE30[opcode - 0xC8](slot);
                } else if (idx >= 0x64) {
                    D_0034CCA0[opcode - 0x64](slot);
                } else {
                    D_0034CA10[opcode](slot);
                }
            }

            D_0035C54C += 1;
        }

        slot++;
        i--;
        active_ptr += sizeof(ScriptCmd) / sizeof(s32);
    } while (i >= 0);

    return D_0035C54C;
}

s32 save_w41_a_step_vm(ScriptVm *script) {
    s32 result = 0;
    s32 cont = 0;
    s32 running = 1;
    u32 *code = script->code;
    u32 word;
    s32 arg;
    s32 offset;

    do {
        word = *code;
        arg = word & 0xFFFF;
        switch (word >> 16) {
        case 0x191:
            running = 0;
            script->script_id = 0;
            break;
        case 0x194:
            cont = 1;
            code += 1;
            break;
        case 0x190:
            code += 1;
            break;
        case 0x195:
            running = 0;
            cont = 0;
            code += 1;
            break;
        case 0x192:
            offset = Script_EvalCondition(script, code);
            code = script->code;
            if (offset != 0) {
                code += offset;
            }

            break;
        case 0x197:
            code += 1;
            code += (s16)arg;
            break;
        case 0x196:
            code = Script_EvalAssignment(script, code);
            break;
        case 0x19D:
            running = cont;
            result = 1;
            code = func_001BDFA0(code, arg);
            script->cmds[Script_FindFreeCommandSlot(script)].opcode = 4;
            break;
        default:
            running = cont;
            code = Script_IssueCommand(script, code);
            result = 1;
            break;
        }
    } while (running);

    script->code = code;

    return result;
}

s32 Script_EvalCondition(ScriptVm *script, u32 *code) {
    s32 results[32];
    ScriptArg lhs;
    ScriptArg rhs;
    s32 i;
    u32 op;
    s32 count;
    s32 mode;
    s32 offset;
    s32 result;

    i = 0;
    count = SCRIPT_CODE_BYTE(code, 1);
    mode = SCRIPT_CODE_BYTE(code, 0);
    code++;
    offset = *code;
    code++;
    for (; i < count; i++) {
        Script_ReadOperand(script, code, &lhs);
        code += 2;
        op = *code;
        code++;
        Script_ReadOperand(script, code, &rhs);
        code += 2;
        if (lhs.type == 6 || rhs.type == 6) {
            f32 a = lhs.value.as_f32;
            f32 b = rhs.value.as_f32;

            switch (op) {
            case 0:
                results[i] = a == b;
                break;
            case 1:
                results[i] = a != b;
                break;
            case 2:
                results[i] = a > b;
                break;
            case 3:
                results[i] = a < b;
                break;
            case 4:
                results[i] = a >= b;
                break;
            case 5:
                results[i] = a <= b;
                break;
            }
        } else {
            switch (op) {
            case 0:
                results[i] = lhs.value.as_s32 == rhs.value.as_s32;
                break;
            case 1:
                results[i] = lhs.value.as_s32 != rhs.value.as_s32;
                break;
            case 2:
                results[i] = lhs.value.as_s32 > rhs.value.as_s32;
                break;
            case 3:
                results[i] = lhs.value.as_s32 < rhs.value.as_s32;
                break;
            case 4:
                results[i] = lhs.value.as_s32 >= rhs.value.as_s32;
                break;
            case 5:
                results[i] = lhs.value.as_s32 <= rhs.value.as_s32;
                break;
            }
        }
    }

    result = results[0];
    if (count != 1) {
        if (mode == 0) {
            for (i = 1; i < count; i++) {
                result = result || results[i];
            }
        } else {
            for (i = 1; i < count; i++) {
                result = result && results[i];
            }
        }
    }

    script->code = code;

    return (result == 0) ? offset : 0;
}

static inline s32 Script_FloatBitsInline(f32 value) {
    ScriptValue bits;

    bits.as_f32 = value;

    return bits.as_s32;
}

u32 *Script_EvalAssignment(ScriptVm *script, u32 *code) {
    ScriptArg dest;
    ScriptArg target;
    ScriptArg operand;
    s32 running;
    s32 op;
    s32 odd;
    s32 is_float;
    s32 ivalue;
    f32 fvalue;
    u32 word;
    s32 packed;
    s32 param;
    s32 kind;
    u32 shift;

    odd = 0;
    code++;
    op = 0xFF;
    dest.type = code[0];
    running = 1;
    dest.value.as_s32 = code[1];
    Script_ReadOperand(script, code, &target);
    code += 2;
    is_float = target.type == 6;
    do {
        if (!odd) {
            Script_ReadOperand(script, code, &operand);
            code += 2;
            if (!is_float) {
                switch (op) {
                case 0xFF:
                    ivalue = operand.value.as_s32;
                    break;
                case 0:
                    ivalue += operand.value.as_s32;
                    break;
                case 1:
                    ivalue -= operand.value.as_s32;
                    break;
                case 2:
                    ivalue *= operand.value.as_s32;
                    break;
                case 3:
                    ivalue /= operand.value.as_s32;
                    break;
                case 4:
                    ivalue %= operand.value.as_s32;
                    break;
                case 5:
                    ivalue <<= operand.value.as_s32;
                    break;
                case 6:
                    ivalue >>= operand.value.as_s32;
                    break;
                case 7:
                    ivalue &= operand.value.as_s32;
                    break;
                case 8:
                    ivalue |= operand.value.as_s32;
                    break;
                }
            } else {
                switch (op) {
                case 0xFF:
                    fvalue = operand.value.as_f32;
                    break;
                case 0:
                    fvalue += operand.value.as_f32;
                    break;
                case 1:
                    fvalue -= operand.value.as_f32;
                    break;
                case 2:
                    fvalue *= operand.value.as_f32;
                    break;
                case 3:
                    fvalue /= operand.value.as_f32;
                    break;
                }
            }

            op = 0xFF;
        } else {
            word = *code;
            switch (word & 0xFF) {
            case 0xFF:
                code++;
                running = 0;
                break;
            case 4:
                op = word >> 8;
                code++;
                break;
            }
        }

        odd ^= 1;
    } while (running);

    target.value.as_s32 = is_float ? Script_FloatBitsInline(fvalue) : ivalue;
    packed = dest.type;
    param = dest.value.as_s32;
    kind = packed & 0xFF;
    shift = (u32)packed >> 8;
    switch (kind) {
    case 1:
        save_w41_a_write_table_var(&target, shift, param);
        break;
    case 2:
        save_w41_a_write_local_var(&target, script, shift, param);
        break;
    case 3:
        save_w41_a_write_global_var(&target, shift, param);
        break;
    }

    return code;
}

void Script_ReadOperand(ScriptVm *vm, u32 *operand, ScriptArg *out) {
    u8 reserved[0x50]; /* unused: retail reserves the stack space */
    u32 word = operand[0];
    s32 value = operand[1];
    s64 kind = word & 0xFF; /* 64-bit: retail sign-extends the jump table index */
    u32 op = word >> 16;
    u32 packed = word >> 8;

    (void)reserved;
    switch (kind) {
    case 1:
        save_w41_a_read_table_var(out, packed, value);
        break;
    case 2:
        save_w41_a_read_local_var(out, vm, packed, value);
        break;
    case 3:
        save_w41_a_read_global_var(out, packed, value);
        break;
    case 0:
        out->type = op;
        out->value.as_s32 = value;
        break;
    case 17:
    case 18:
    case 19:
        out->type = word;
        out->value.as_s32 = value;
        break;
    default:
        D_001FF992[0] = 1;
        break;
    }
}

void save_w41_a_read_table_var(ScriptArg *out, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *table = script_var_tables[packed & 0xFF];
    u8 *addr = table + offset;

    switch (type) {
    case 0:
        out->value.as_s32 = SCRIPT_VAR(addr, s8);
        break;
    case 1:
        out->value.as_s32 = SCRIPT_VAR(addr, u8);
        break;
    case 2:
        out->value.as_s32 = SCRIPT_VAR(addr, s16);
        break;
    case 3:
        out->value.as_s32 = SCRIPT_VAR(addr, u16);
        break;
    case 4:
    case 5:
    case 6:
        out->value.as_s32 = SCRIPT_VAR(addr, s32);
        break;
    }

    out->type = type;
}

void save_w41_a_read_global_var(ScriptArg *out, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &D_01B1EEB0[offset];

    if (offset >= 0x3FD) {
        D_001FF99A[0] = 1;
    }

    switch (type) {
    case 0:
        out->value.as_s32 = SCRIPT_VAR(addr, s8);
        break;
    case 1:
        out->value.as_s32 = SCRIPT_VAR(addr, u8);
        break;
    case 2:
        out->value.as_s32 = SCRIPT_VAR(addr, s16);
        break;
    case 3:
        out->value.as_s32 = SCRIPT_VAR(addr, u16);
        break;
    case 4:
    case 5:
    case 6:
        out->value.as_s32 = SCRIPT_VAR(addr, s32);
        break;
    }

    out->type = type;
}

void save_w41_a_read_local_var(ScriptArg *out, ScriptVm *script, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script->local_vars[offset];

    if (offset >= 0x1FD) {
        D_001FF99B[0] = 1;
    }

    switch (type) {
    case 0:
        out->value.as_s32 = SCRIPT_VAR(addr, s8);
        break;
    case 1:
        out->value.as_s32 = SCRIPT_VAR(addr, u8);
        break;
    case 2:
        out->value.as_s32 = SCRIPT_VAR(addr, s16);
        break;
    case 3:
        out->value.as_s32 = SCRIPT_VAR(addr, u16);
        break;
    case 4:
    case 5:
    case 6:
        out->value.as_s32 = SCRIPT_VAR(addr, s32);
        break;
    }

    out->type = type;
}

void save_w41_a_write_table_var(ScriptArg *src, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *table = script_var_tables[packed & 0xFF];
    u8 *addr = table + offset;

    switch (type) {
    case 0:
    case 1:
        SCRIPT_VAR(addr, u8) = src->value.as_s32;
        break;
    case 2:
    case 3:
        SCRIPT_VAR(addr, u16) = src->value.as_s32;
        break;
    case 4:
    case 5:
    case 6:
        SCRIPT_VAR(addr, s32) = src->value.as_s32;
        break;
    }
}

void save_w41_a_write_global_var(ScriptArg *src, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &D_01B1EEB0[offset];

    if (offset >= 0x3FD) {
        D_001FF99A[0] = 1;
    }

    switch (type) {
    case 0:
    case 1:
        SCRIPT_VAR(addr, u8) = src->value.as_s32;
        break;
    case 2:
    case 3:
        SCRIPT_VAR(addr, u16) = src->value.as_s32;
        break;
    case 4:
    case 5:
    case 6:
        SCRIPT_VAR(addr, s32) = src->value.as_s32;
        break;
    }
}

void save_w41_a_write_cur_local_var(ScriptArg *src, u32 packed, s32 offset) {
    u8 *addr = &script_vm_current->local_vars[offset];
    u32 type = (packed >> 8) & 0xFFFF;

    if (offset >= 0x1FD) {
        D_001FF99B[0] = 1;
    }

    switch (type) {
    case 0:
    case 1:
        SCRIPT_VAR(addr, u8) = src->value.as_s32;
        break;
    case 2:
    case 3:
        SCRIPT_VAR(addr, u16) = src->value.as_s32;
        break;
    case 4:
    case 5:
    case 6:
        SCRIPT_VAR(addr, s32) = src->value.as_s32;
        break;
    }
}

void save_w41_a_write_local_var(ScriptArg *src, ScriptVm *script, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script->local_vars[offset];

    if (offset >= 0x1FD) {
        D_001FF99B[0] = 1;
    }

    switch (type) {
    case 0:
    case 1:
        SCRIPT_VAR(addr, u8) = src->value.as_s32;
        break;
    case 2:
    case 3:
        SCRIPT_VAR(addr, u16) = src->value.as_s32;
        break;
    case 4:
    case 5:
    case 6:
        SCRIPT_VAR(addr, s32) = src->value.as_s32;
        break;
    }
}

u32 *Script_IssueCommand(ScriptVm *vm, u32 *code) {
    u32 word = *code++;
    s32 count = word & 0xFFFF;
    u32 opcode = word >> 16;
    s32 slot = Script_FindFreeCommandSlot(vm);
    s32 i;

    vm->cmds[slot].opcode = opcode;
    for (i = 0; i < count; i++) {
        Script_ReadOperand(vm, code, &vm->cmds[slot].args[i]);
        code += 2;
    }

    Script_FillWords(&vm->cmds[slot].step, 8, 0);

    return code;
}

u32 *func_001BDFA0(u32 *code, s32 arg) {
    MessageWindow *ext = &message_window;
    u16 count;
    u32 *dst;
    s32 n;

    (void)arg;
    count = SCRIPT_CODE_HALF(code, 0);
    ext->entry_count = count;
    ext->state = (ext->state == 3) ? 3 : 1;
    code++;
    ext->style = SCRIPT_CODE_HALF(code, 1);
    ext->hold_frames = SCRIPT_CODE_HALF(code, 0);
    code++;
    if (count != 0) {
        dst = ext->entries;
        n = count;
        do {
            *dst++ = *code++;
        } while (--n != 0);
    }

    return code;
}

void save_w32_j_write_target_s32(ScriptArg *target, s32 value) {
    ScriptArg write_buf;
    s32 packed = target->type;
    s32 param = target->value.as_s32;
    s32 kind = packed & 0xFF;
    s32 shift = packed >> 8;

    write_buf.value.as_s32 = value;
    switch (kind) {
    case 17:
        save_w41_a_write_table_var(&write_buf, shift, param);
        break;
    case 18:
        save_w41_a_write_cur_local_var(&write_buf, shift, param);
        break;
    case 19:
        save_w41_a_write_global_var(&write_buf, shift, param);
        break;
    default:
        D_001FF993[0] = 1;
        break;
    }
}

void save_w32_j_write_target_f32(ScriptArg *target, f32 value) {
    ScriptValue conv;
    ScriptArg write_buf;
    s32 packed;
    s32 param;
    s32 kind;
    s32 shift;

    conv.as_f32 = value;
    packed = target->type;
    param = target->value.as_s32;
    write_buf.value.as_s32 = conv.as_s32;
    kind = packed & 0xFF;
    shift = packed >> 8;
    switch (kind) {
    case 17:
        save_w41_a_write_table_var(&write_buf, shift, param);
        break;
    case 18:
        save_w41_a_write_cur_local_var(&write_buf, shift, param);
        break;
    case 19:
        save_w41_a_write_global_var(&write_buf, shift, param);
        break;
    default:
        D_001FF994[0] = 1;
        break;
    }
}

void script_op_nop(ScriptCmd *cmd) {
    (void)cmd;
}

void script_op_wait(ScriptCmd *cmd) {
    cmd->args[0].value.as_s32 -= 1;
    if (cmd->args[0].value.as_s32 <= 0) {
        cmd->opcode = 0;
    }
}

void script_op_run_async_task(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        cmd->step = 1;
        cmd->state = Script_StartVm(cmd->args[0].value.as_s32, 0);
        if (cmd->args[1].value.as_s32 == 1) {
            cmd->opcode = 0;
        }
    } else if (script_vm_is_active(cmd->state) == 0) {
        cmd->opcode = 0;
    }
}

void script_op_reset_state(ScriptCmd *cmd) {
    message_window.state = 0;
    message_window.entry_count = 0;
    Hud_ClearOverlays();
    cmd->opcode = 0;
}

void func_001BE218(ScriptCmd *cmd) {
    if (message_window.entry_count == 0) {
        if (message_window.state == 0) {
            cmd->opcode = 0;
        }

        if (message_window.state == 3) {
            cmd->opcode = 0;
        }
    }
}

void ScriptOp_StopAllVms(ScriptCmd *cmd) {
    s32 i;
    s32 j;

    for (i = 0; i < 24; i++) {
        script_vm_contexts[i].script_id = 0;
        for (j = 0; j < 16; j++) {
            script_vm_contexts[i].cmds[j].opcode = 0;
        }
    }

    cmd->opcode = 0;
}
