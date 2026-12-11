/*
 * func_001BB2C8 (0x1BB2C8): needs records.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "game/core.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"
#include "include_asm.h"

void Player_InitStats(void) {
    s32 i;

    game_work_state.exp = 0;
    game_work_state.next_exp = level_exp_table[0];
    game_work_state.level = 1;
    game_work_state.cur_hp = 0x40;
    game_work_state.max_hp = 0x40;
    game_work_state.bgm_volume = 0x1B;
    game_work_state.unk_1D = 0x20;
    game_work_state.unk_74 = 8;
    game_work_state.cur_mp = 0;
    game_work_state.max_mp = 0;
    game_work_state.unk_1E = 0;
    game_work_state.unk_75 = 0;
    game_work_state.rumble_enabled = 1;
    game_work_state.unk_70 = 1;
    game_work_state.pressure_mode = 0;
    game_work_state.unk_72 = 0;
    for (i = 15; i >= 0; i--) {
        game_work_state.unk_40[i] = 0;
    }

    for (i = 6; i >= 0; i--) {
        game_work_state.elem_levels[i] = 0;
    }

    func_001BB030();
    item_act_h_reset_font_state();
}

INCLUDE_ASM(func_001BB030);

void Ring_GetElemBonus(s32 ring_id, s16 *bonus) {
    s32 i;

    for (i = 6; i >= 0; i--) {
        bonus[i] = 0;
    }

    for (i = 0; i < 7; i++) {
        bonus[i] = spell_entry_table[ring_id].elem_power[i] / 2;
    }
}

void Accessory_GetElemBonus(s32 accessory_id, s16 *bonus) {
    s32 i;

    for (i = 6; i >= 0; i--) {
        bonus[i] = 0;
    }

    for (i = 0; i < 7; i++) {
        bonus[i] = ring_info_table[accessory_id].elem_power[i] / 2;
    }
}

void func_001BB2C8(void) {
    s32 damage[8];
    s32 resist[8];
    s32 attack_stat[8];
    s32 defense_stat[8];
    ActorAttack *attack;
    s32 i;
    s32 elem;
    s32 dist;
    s32 power;
    s32 stat;
    s32 scale;
    s32 negative;
    s32 diff;
    s32 total;
    s32 root;
    f32 value;
    u8 hour;

    craft_clear_preview();
    hour = game_clock_state.hour;
    if (hour < 2 || hour >= 22) {
        elem = 5;
    }

    if (hour >= 2 && hour < 6) {
        elem = 3;
    }

    if (hour >= 6 && hour < 10) {
        elem = 2;
    }

    if (hour >= 10 && hour < 14) {
        elem = 4;
    }

    if (hour >= 14 && hour < 18) {
        elem = 0;
    }

    if (hour >= 18 && hour < 22) {
        elem = 1;
    }

    (void)&elem;
    for (i = 0; i < 8; i++) {
        attack_stat[i] = spell_damage_attacker_buf.resist_table[i];
        if (elem == i) {
            attack_stat[i] = attack_stat[i] * 106 / 100;
        }

        dist = ABS(elem - i);

        if (dist == 3) {
            attack_stat[i] = attack_stat[i] * 97 / 100;
        }

        defense_stat[i] = spell_damage_target_buf.resist_table[i];
        if (elem == i) {
            defense_stat[i] = defense_stat[i] * 106 / 100;
        }

        if (dist == 3) {
            defense_stat[i] = defense_stat[i] * 97 / 100;
        }
    }

    attack = spell_damage_attacker_buf.attack;
    for (i = 0; i < 8; i++) {
        power = attack->power[i];
        negative = 0;
        scale = 0x1000;
        if (power == 0) {
            damage[i] = 0;
            continue;
        }

        stat = attack_stat[i];
        if (power < 0) {
            negative = 1;
            power = ABS(power);
        }

        if (stat < 0) {
            scale = stat * 8 + 0x1000;
            stat = ABS(stat);
        }

        damage[i] = power * (stat * scale * 9 / 500 + scale);
        if (negative) {
            damage[i] = -damage[i] / 4;
        }
    }

    for (i = 0; i < 8; i++) {
        stat = defense_stat[i];
        negative = 0;
        if (stat < 0) {
            negative = 1;
            stat = ABS(stat);
        }

        value = stat << 12;
        root = (s32)sqrtf(value * sqrtf(value)) * 8;
        resist[i] = negative ? -root : root;
    }

    total = 0;
    for (i = 0; i < 7; i++) {
        diff = damage[i] - resist[i];
        if (diff < 0) {
            diff /= 2;
        }

        if (diff > 0 && damage[i] != 0) {
            total += diff;
        }
    }

    total /= 0x1000;
    craft_preview_result.damage = (total < 0) ? 0 : total;
    if (spell_damage_target_buf.status_timers[7] == 0) {
        for (i = 0; i < 8; i++) {
            if (!((spell_damage_target_buf.guard_rate >> i) & 1)) {
                power = spell_damage_attacker_buf.attack->status[i].chance;
                if (power != 0 && rand() % 256 < power) {
                    craft_preview_result.event_flags |= 1 << i;
                    spell_damage_target_buf.status_timers[i] =
                            spell_damage_attacker_buf.attack->status[i].value;
                }
            }
        }
    }
}
INCLUDE_ASM(func_001BB750);
