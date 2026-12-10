/* Script variable target writers for s32 and f32 values. */
#include "common.h"
#include "game/script.h"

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
