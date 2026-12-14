/*
 * func_001BC810 (0x1BC810): near 205 of 244 (src/game/ring/forge_roll.c).
 * Best attempt so far, kept for reference; not part of the build.
 * Needs game/effect.h, game/item.h and game/libdev.h in the unit.
 */
s32 func_001BC810(EffectOrbSlot **orbs) {
    s32 weight[6];
    s32 i;
    s32 total;
    s32 result;
    s32 first;
    s32 second;
    s32 roll;
    s32 lo;
    s32 hi;
    MagicInfo *info;

    first = 0;
    second = 0;
    total = 0;
    result = 0;
    for (i = 5; i >= 0; i--) {
        weight[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        if (orbs[i]->magic_id != 0) {
            info = &magic_info_table[orbs[i]->magic_id];
            weight[(s8)info->unk_00] += info->unk_01;
            total += info->unk_01;
        }
    }

    roll = rand() % (total << 7);
    i = 0;
    lo = 0;
    hi = weight[0] << 7;
    while (roll < lo || roll >= hi) {
        lo += weight[i] << 7;
        i++;
        if (i >= 6) {
            goto first_done;
        }
        hi += weight[i] << 7;
    }
    first = i;
first_done:
    roll = rand() % (total << 7);
    i = 0;
    lo = 0;
    hi = weight[0] << 7;
    while (roll < lo || roll >= hi) {
        lo += weight[i] << 7;
        i++;
        if (i >= 6) {
            goto second_done;
        }
        hi += weight[i] << 7;
    }
    second = i;
second_done:

    if (first == 1) {
        first = 3;
    } else if (first == 3) {
        first = 1;
    }
    if (second == 1) {
        second = 3;
    } else if (second == 3) {
        second = 1;
    }

    if (first == second) {
        if (second < 4) {
            if (total >= 0 && total < 9) {
                result = craft_roll_variant(3, total - 6) + 11;
            }
            if (total >= 9 && total < 15) {
                result = craft_roll_variant(3, total - 12) + 12;
            }
            result = ((total >= 15) ? 13 : result) + second * 20;
        } else {
            if (total >= 0 && total < 9) {
                result = craft_roll_variant(3, total - 6) + 7;
            }
            if (total >= 9 && total < 15) {
                result = craft_roll_variant(3, total - 12) + 8;
            }
            result = ((total >= 15) ? 9 : result) + 40 + second * 10;
        }
    } else if (first < 4) {
        if (second < 4) {
            switch (first * 16 | second) {
            case 1:
                result = 17;
                break;
            case 2:
                result = 14;
                break;
            case 3:
                result = 15;
                break;
            case 16:
                result = 37;
                break;
            case 18:
                result = 34;
                break;
            case 19:
                result = 35;
                break;
            case 32:
                result = 54;
                break;
            case 33:
                result = 55;
                break;
            case 35:
                result = 57;
                break;
            case 48:
                result = 74;
                break;
            case 49:
                result = 75;
                break;
            case 50:
                result = 77;
                break;
            default:
                result = 127;
                break;
            }
        } else {
            result = first * 20 + 16;
        }
    } else if (second < 4) {
        result = second * 20 + 16;
    } else {
        if (total >= 0 && total < 9) {
            result = craft_roll_variant(3, total - 6) + 7;
        }
        if (total >= 9 && total < 15) {
            result = craft_roll_variant(3, total - 12) + 8;
        }
        result = ((total >= 15) ? 9 : result) + 40 + first * 10;
    }
    if (result >= 101) {
        result = 127;
    }
    return result;
}
