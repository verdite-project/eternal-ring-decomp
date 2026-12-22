#include "common.h"
#include "sdk/stdlib.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"

s32 RingForge_RollFromTrios(EffectOrbSlot **orbs) {
    s32 weight[2][6];
    s32 count[6];
    s32 i;
    s32 total;
    s32 total_a;
    s32 total_b;
    s32 result;
    /* Each trio must have positive total weight over kinds 0 through 5. With nonnegative
     * weights the six intervals cover every roll. Retail gives neither pick a default. */
    struct {
        s32 kind;
    } first, second;
    s32 index;
    s32 lower;
    s32 upper;
    s32 odd;

    total_a = 0;
    result = 0;
    total = 0;
    total_b = 0;
    for (i = 0; i < 2; i++) {
        for (index = 0; index < 6; index++) {
            weight[i][index] = 0;
        }
    }

    for (index = 0; index < 6; index++) {
        count[index] = 0;
    }

    for (i = 0; i < 3; i++) {
        index = orbs[i]->magic_id;
        if (index != 0) {
            lower = (s8)magic_info_table[index].unk_00;
            weight[0][lower] += magic_info_table[index].level;
            total += magic_info_table[index].level;
            total_a += magic_info_table[index].level;
            count[lower]++;
        }
    }

    for (i = 0; i < 3; i++) {
        index = orbs[i + 3]->magic_id;
        if (index != 0) {
            lower = (s8)magic_info_table[index].unk_00;
            weight[1][lower] += magic_info_table[index].level;
            total += magic_info_table[index].level;
            total_b += magic_info_table[index].level;
            count[lower]++;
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

    index = rand() % (total_a << 7);
    lower = 0;
    upper = 0;
    for (i = 0; i < 6; i++) {
        upper += weight[0][i] << 7;
        if (index >= lower && index < upper) {
            first.kind = i;
            break;
        }

        lower += weight[0][i] << 7;
    }

    if (first.kind == 1) {
        first.kind = 3;
    } else if (first.kind == 3) {
        first.kind = 1;
    }

    index = rand() % (total_b << 7);
    lower = 0;
    upper = 0;
    for (i = 0; i < 6; i++) {
        upper += weight[1][i] << 7;
        if (index >= lower && index < upper) {
            second.kind = i;
            break;
        }

        lower += weight[1][i] << 7;
    }

    odd = 0;
    if (second.kind != 0 && second.kind != 2) {
        odd = second.kind != 4;
    }

    if (first.kind < 4) {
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

        result += first.kind * 20;
    } else if (first.kind < 6) {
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

        result += 40 + first.kind * 10;
    }

    if (result > 100) {
        result = 127;
    }

    return result;
}

/* The pooled roll needs the same weight and kind bounds, with one positive total. */
s32 RingForge_RollFromPool(EffectOrbSlot **orbs) {
    s32 weight[6];
    s32 i;
    s32 total;
    s32 result;
    s32 first;
    s32 second;
    s32 index;
    s32 lower;
    s32 upper;

    first = 0;
    second = 0;
    total = 0;
    result = 0;
    for (index = 0; index < 6; index++) {
        weight[index] = 0;
    }

    for (i = 0; i < 6; i++) {
        index = orbs[i]->magic_id;
        if (index != 0) {
            lower = (s8)magic_info_table[index].unk_00;
            weight[lower] += magic_info_table[index].level;
            total += magic_info_table[index].level;
        }
    }

    index = rand() % (total << 7);
    lower = 0;
    upper = 0;
    for (i = 0; i < 6; i++) {
        upper += weight[i] << 7;
        if (index >= lower && index < upper) {
            first = i;
            break;
        }

        lower += weight[i] << 7;
    }

    index = rand() % (total << 7);
    lower = 0;
    upper = 0;
    for (i = 0; i < 6; i++) {
        upper += weight[i] << 7;
        if (index >= lower && index < upper) {
            second = i;
            break;
        }

        lower += weight[i] << 7;
    }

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

            if (total >= 15) {
                result = 13;
            }

            result += second * 20;
        } else {
            if (total >= 0 && total < 9) {
                result = craft_roll_variant(3, total - 6) + 7;
            }

            if (total >= 9 && total < 15) {
                result = craft_roll_variant(3, total - 12) + 8;
            }

            if (total >= 15) {
                result = 9;
            }

            result += 40 + second * 10;
        }
    } else if (first < 4 && second >= 4) {
        result = first * 20;
        goto mixed;
    } else if (first >= 4 && second < 4) {
        result = second * 20;
mixed:
        result += 16;
    } else if (first >= 4 && second >= 4) {
        if (total >= 0 && total < 9) {
            result = craft_roll_variant(3, total - 6) + 7;
        }

        if (total >= 9 && total < 15) {
            result = craft_roll_variant(3, total - 12) + 8;
        }

        if (total >= 15) {
            result = 9;
        }

        result += 40 + first * 10;
    } else {
        index = first * 16;
        switch (index | second) {
        case 0x01:
            result = 17;
            break;
        case 0x02:
            result = 14;
            break;
        case 0x03:
            result = 15;
            break;
        case 0x10:
            result = 37;
            break;
        case 0x13:
            result = 35;
            break;
        case 0x12:
            result = 34;
            break;
        case 0x20:
            result = 54;
            break;
        case 0x23:
            result = 57;
            break;
        case 0x21:
            result = 55;
            break;
        case 0x30:
            result = 74;
            break;
        case 0x32:
            result = 77;
            break;
        case 0x31:
            result = 75;
            break;
        default:
            result = 127;
            break;
        }
    }

    if (result >= 101) {
        result = 127;
    }

    return result;
}
