/* Script VM slot dispatch and bytecode step loop. */
#include "common.h"
#include "save/save_w41_a.h"
#include "include_asm.h"

s32 save_w41_a_update_slots(SaveW41AScriptVm *script) {
    SaveW41ACmdSlot *slot;
    s32 *active_ptr;
    s32 i;
    s32 mask;

    slot = script->slots;
    mask = 0x7FFFF;
    D_0035C54C = 0;
    active_ptr = &slot->active;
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
        active_ptr += sizeof(SaveW41ACmdSlot) / sizeof(s32);
    } while (i >= 0);
    return D_0035C54C;
}

s32 save_w41_a_step_vm(SaveW41AScriptVm *script) {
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
                script->active = 0;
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
                offset = func_001BD4C0(script, code);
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
                code = func_001BD790(script, code);
                break;
            case 0x19D:
                running = cont;
                result = 1;
                code = func_001BDFA0(code, arg);
                script->slots[func_001BCF68(script)].active = 4;
                break;
            default:
                running = cont;
                code = func_001BDEE8(script, code);
                result = 1;
                break;
        }
    } while (running);
    script->code = code;
    return result;
}

INCLUDE_ASM(func_001BD4C0);
INCLUDE_ASM(func_001BD790);
INCLUDE_ASM(func_001BDAC0);

void save_w41_a_read_table_var(SaveW41AValuePair *out, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = D_0034CBA0[packed & 0xFF] + offset;

    switch (type) {
        case 0:
            out->value.as_s32 = *(s8 *)addr;
            break;
        case 1:
            out->value.as_s32 = *(u8 *)addr;
            break;
        case 2:
            out->value.as_s32 = *(s16 *)addr;
            break;
        case 3:
            out->value.as_s32 = *(u16 *)addr;
            break;
        case 4:
        case 5:
        case 6:
            out->value.as_s32 = *(s32 *)addr;
            break;
    }
    out->type = type;
}

void save_w41_a_read_global_var(SaveW41AValuePair *out, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &D_01B1EEB0[offset];

    if (offset >= 0x3FD) {
        D_001FF99A[0] = 1;
    }
    switch (type) {
        case 0:
            out->value.as_s32 = *(s8 *)addr;
            break;
        case 1:
            out->value.as_s32 = *(u8 *)addr;
            break;
        case 2:
            out->value.as_s32 = *(s16 *)addr;
            break;
        case 3:
            out->value.as_s32 = *(u16 *)addr;
            break;
        case 4:
        case 5:
        case 6:
            out->value.as_s32 = *(s32 *)addr;
            break;
    }
    out->type = type;
}

void save_w41_a_read_local_var(SaveW41AValuePair *out, SaveW41AScriptVm *script, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script->local_vars[offset];

    if (offset >= 0x1FD) {
        D_001FF99B[0] = 1;
    }
    switch (type) {
        case 0:
            out->value.as_s32 = *(s8 *)addr;
            break;
        case 1:
            out->value.as_s32 = *(u8 *)addr;
            break;
        case 2:
            out->value.as_s32 = *(s16 *)addr;
            break;
        case 3:
            out->value.as_s32 = *(u16 *)addr;
            break;
        case 4:
        case 5:
        case 6:
            out->value.as_s32 = *(s32 *)addr;
            break;
    }
    out->type = type;
}

void save_w41_a_write_table_var(SaveW41AValuePair *src, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = D_0034CBA0[packed & 0xFF] + offset;

    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}

void save_w41_a_write_global_var(SaveW41AValuePair *src, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &D_01B1EEB0[offset];

    if (offset >= 0x3FD) {
        D_001FF99A[0] = 1;
    }
    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}

void save_w41_a_write_cur_local_var(SaveW41AValuePair *src, u32 packed, s32 offset) {
    u8 *addr = &D_0035C380->local_vars[offset];
    u32 type = (packed >> 8) & 0xFFFF;

    if (offset >= 0x1FD) {
        D_001FF99B[0] = 1;
    }
    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}

void save_w41_a_write_local_var(SaveW41AValuePair *src, SaveW41AScriptVm *script, u32 packed, s32 offset) {
    u32 type = (packed >> 8) & 0xFFFF;
    u8 *addr = &script->local_vars[offset];

    if (offset >= 0x1FD) {
        D_001FF99B[0] = 1;
    }
    switch (type) {
        case 0:
        case 1:
            *(u8 *)addr = src->value.as_s32;
            break;
        case 2:
        case 3:
            *(u16 *)addr = src->value.as_s32;
            break;
        case 4:
        case 5:
        case 6:
            *(s32 *)addr = src->value.as_s32;
            break;
    }
}
