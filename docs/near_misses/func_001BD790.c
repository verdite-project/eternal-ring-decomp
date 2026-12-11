/*
 * func_001BD790 (0x1BD790): near 144.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
u32 *func_001BD790(ScriptVm *script, u32 *code) {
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
                case 0xFF:
                    ivalue = operand.value.as_s32;
                    break;
                }
            } else {
                switch (op) {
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
                case 0xFF:
                    fvalue = operand.value.as_f32;
                    break;
                }
            }
            op = 0xFF;
        } else {
            word = *code;
            switch (word & 0xFF) {
            case 4:
                op = word >> 8;
                code++;
                break;
            case 0xFF:
                code++;
                running = 0;
                break;
            }
        }
        odd ^= 1;
    } while (running);
    if (is_float) {
        target.value.as_f32 = fvalue;
    } else {
        target.value.as_s32 = ivalue;
    }
    switch (dest.type & 0xFF) {
    case 1:
        save_w41_a_write_table_var(&target, (u32)dest.type >> 8, dest.value.as_s32);
        break;
    case 2:
        save_w41_a_write_local_var(&target, script, (u32)dest.type >> 8, dest.value.as_s32);
        break;
    case 3:
        save_w41_a_write_global_var(&target, (u32)dest.type >> 8, dest.value.as_s32);
        break;
    }
    return code;
}
