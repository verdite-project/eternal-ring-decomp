/*
 * func_001BC318 (0x1BC318): near 293 of 316, same length, about 95 opcodes off
 * (src/game/ring/forge_roll.c). Best attempt so far, kept for reference; not part of
 * the build. Needs game/effect.h, game/item.h and game/libdev.h in the unit.
 */
s32 func_001BC318(EffectOrbSlot **orbs) {
    s32 weight[2][6];
    s32 count[6];
    s32 i;
    s32 j;
    s32 total;
    s32 total_a;
    s32 total_b;
    s32 result;
    s32 first;
    s32 second;
    s32 roll;
    s32 lo;
    s32 hi;
    s32 odd;
    s8 kind;
    MagicInfo *info;

    total_a = 0;
    result = 0;
    total = 0;
    total_b = 0;
    for (j = 0; j < 2; j++) {
        for (i = 5; i >= 0; i--) {
            weight[j][i] = 0;
        }
    }
    for (i = 5; i >= 0; i--) {
        count[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        if (orbs[i]->magic_id != 0) {
            info = &magic_info_table[orbs[i]->magic_id];
            kind = info->unk_00;
            weight[0][kind] += info->unk_01;
            count[kind]++;
            total_a += info->unk_01;
            total += info->unk_01;
        }
    }
    for (i = 3; i < 6; i++) {
        if (orbs[i]->magic_id != 0) {
            info = &magic_info_table[orbs[i]->magic_id];
            kind = info->unk_00;
            weight[1][kind] += info->unk_01;
            count[kind]++;
            total_b += info->unk_01;
            total += info->unk_01;
        }
    }

    if (total == 24) {
        if (count[0] == 6) {
            return 9;
        }
        if (count[1] == 6) {
            return 69;
        }
        if (count[2] == 6) {
            return 49;
        }
        if (count[3] == 6) {
            return 29;
        }
    }
    if (total == 30) {
        if (weight[0][0] + weight[1][0] == total) {
            return 10;
        }
        if (weight[0][1] + weight[1][1] == total) {
            return 70;
        }
        if (weight[0][2] + weight[1][2] == total) {
            return 50;
        }
        if (weight[0][3] + weight[1][3] == total) {
            return 30;
        }
        if (weight[0][4] + weight[1][4] == total) {
            return 86;
        }
        if (weight[0][5] + weight[1][5] == total) {
            return 96;
        }
    }

    roll = rand() % (total_a << 7);
    lo = 0;
    hi = 0;
    for (i = 0; i < 6; i++) {
        hi += weight[0][i] << 7;
        if (roll >= lo && roll < hi) {
            first = i;
            break;
        }
        lo += weight[0][i] << 7;
    }
    if (first == 1) {
        first = 3;
    } else if (first == 3) {
        first = 1;
    }
    roll = rand() % (total_b << 7);
    lo = 0;
    hi = 0;
    for (i = 0; i < 6; i++) {
        hi += weight[1][i] << 7;
        if (roll >= lo && roll < hi) {
            second = i;
            break;
        }
        lo += weight[1][i] << 7;
    }
    odd = 0;
    if (second != 0 && second != 2) {
        odd = second != 4;
    }

    if (first < 4) {
        if (total >= 0 && total < 8) {
            result = craft_roll_variant(3, total - 5) + 1;
        }
        if (total >= 8 && total < 14) {
            result = craft_roll_variant(3, total - 11) + 2;
        }
        if (total >= 14 && total < 20) {
            result = craft_roll_variant(3, total - 17) + 3;
        }
        if (total >= 20) {
            result = 4;
        }
        if (odd) {
            result += 4;
        }
        result += first * 20;
    } else if (first < 6) {
        if (!odd) {
            if (total >= 0 && total < 14) {
                result = craft_roll_variant(3, total - 11) + 1;
            }
            if (total >= 14 && total < 20) {
                result = craft_roll_variant(3, total - 17) + 2;
            }
            if (total >= 20) {
                result = 3;
            }
        } else {
            if (total >= 0 && total < 20) {
                result = craft_roll_variant(3, total - 17) + 4;
            }
            if (total >= 20) {
                result = 5;
            }
        }
        result += 40 + first * 10;
    }
    if (result > 100) {
        result = 127;
    }
    return result;
}
