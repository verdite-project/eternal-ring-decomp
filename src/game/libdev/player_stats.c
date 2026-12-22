#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "include_asm.h"

void Player_InitStats(void) {
    s32 i;

    game_work_state.exp = 0;
    game_work_state.next_exp = level_exp_table[0];
    game_work_state.level = 1;
    game_work_state.cur_hp = 0x40;
    game_work_state.max_hp = 0x40;
    game_work_state.volume[0] = 0x1B;
    game_work_state.volume[1] = 0x20;
    game_work_state.pressure_level = 8;
    game_work_state.cur_mp = 0;
    game_work_state.max_mp = 0;
    game_work_state.sound_mono = 0;
    game_work_state.gauge_fade = 0;
    game_work_state.rumble_enabled = 1;
    game_work_state.walk_bob = 1;
    game_work_state.pressure_mode = 0;
    game_work_state.ring_window_always = 0;
    for (i = 15; i >= 0; i--) {
        game_work_state.unk_40[i] = 0;
    }

    for (i = 6; i >= 0; i--) {
        game_work_state.elem_levels[i] = 0;
    }

    Player_UpdateElemPower();
    item_act_h_reset_font_state();
}

void Player_UpdateElemPower(void) {
    s16 bonus[16];
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        game_work_state.elem_power[i] = game_work_state.elem_levels[i];
    }

    for (i = 0; i < 10; i++) {
        s16 ring = game_work_state.equipped_rings[i];

        if (ring != 0) {
            Ring_GetElemBonus(ring, bonus);
            for (j = 0; j < 7; j++) {
                game_work_state.elem_power[j] += bonus[j];
            }
        }
    }

    if (player_render_work.accessory_id != 0) {
        s16 accessory = player_render_work.accessory_id;

        /* tested again through the s16 copy, as retail does */
        if (accessory != 0) {
            Accessory_GetElemBonus(accessory, bonus);
            for (j = 0; j < 7; j++) {
                game_work_state.elem_power[j] += bonus[j];
            }
        }

        for (i = 0; i < 8; i++) {
            game_work_state.unk_90[i] = game_work_state.elem_power[i];
        }

        for (i = 0; i < 128; i++) {
            if (ring_owned_counts[i] != 0) {
                game_work_state.ring_seen_bits[i / 32] |= 1 << i;
            }
        }
    }
}

void Ring_GetElemBonus(s32 ring_id, s16 *bonus) {
    s32 i;

    for (i = 6; i >= 0; i--) {
        bonus[i] = 0;
    }

    for (i = 0; i < 7; i++) {
        bonus[i] = spell_entry_table[ring_id].attack.elements.power[i] / 2;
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

void Damage_CalcAgainstActor(void) {
    s32 damage[8];
    s32 resist[8];
    s32 attack_stat[8];
    s32 defense_stat[8];
    s32 i;
    s32 elem;
    s32 dist;
    s32 power; /* also the damage margin and the status chance: one register in retail */
    s32 stat; /* also the damage total: one register in retail */
    s32 scale;
    s32 negative;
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

    for (i = 0; i < 8; i++) {
        attack_stat[i] = spell_damage_attacker_buf.resist_table[i];
        if (elem == i) {
            attack_stat[i] = attack_stat[i] * 106 / 100;
        }

        dist = abs(elem - i);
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

    /* eight passes over the seven powers: the last one reads hit_se, as retail does */
    for (i = 0; i < 8; i++) {
        power = spell_damage_attacker_buf.attack->elements.power[i];
        negative = 0;
        scale = 0x1000;
        if (power == 0) {
            damage[i] = 0;
            continue;
        }

        stat = attack_stat[i];
        if (power < 0) {
            negative = 1;
            power = abs(power);
        }

        if (stat < 0) {
            scale = stat * 8 + 0x1000;
            stat = abs(stat);
        }

        stat = stat * scale * 9 / 500 + scale;
        damage[i] = power * stat;
        if (negative) {
            damage[i] = -damage[i] / 4;
        }
    }

    for (i = 0; i < 8; i++) {
        stat = defense_stat[i];
        negative = 0;
        if (stat < 0) {
            negative = 1;
            stat = abs(stat);
        }

        value = stat << 12;
        stat = (s32)sqrtf(value * sqrtf(value)) * 8;
        if (negative) {
            stat = -stat;
        }

        resist[i] = stat;
    }

    stat = 0;
    for (i = 0; i < 7; i++) {
        power = damage[i] - resist[i];
        if (power < 0) {
            power /= 2;
        }

        if (power > 0 && damage[i] != 0) {
            stat += power;
        }
    }

    stat /= 0x1000;
    craft_preview_result.damage = (stat < 0) ? 0 : stat;
    if (spell_damage_target_buf.status_timers[7] == 0) {
        for (i = 0; i < 8; i++) {
            if (!((spell_damage_target_buf.status_resist_mask >> i) & 1)) {
                power = spell_damage_attacker_buf.attack->status[i].chance;
                if (power != 0 && rand() % 256 <= power - 1) {
                    craft_preview_result.event_flags |= 1 << i;
                    spell_damage_target_buf.status_timers[i] =
                            spell_damage_attacker_buf.attack->status[i].duration;
                }
            }
        }
    }
}

void Damage_CalcAgainstPlayer(void) {
    s32 damage[8];
    s32 resist[8];
    s32 attack_stat[8];
    s32 defense_stat[8];
    s32 i;
    s32 elem;
    s32 dist;
    s32 power; /* also the damage margin and the status chance: one register in retail */
    s32 stat; /* also the damage total: one register in retail */
    s32 scale;
    s32 negative;
    f32 value;
    u8 hour;

    craft_clear_preview();
    if (player_render_work.aura_timers[AURA_BLESS] > 0) {
        return;
    }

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

    for (i = 0; i < 8; i++) {
        attack_stat[i] = spell_damage_attacker_buf.resist_table[i];
        if (elem == i) {
            attack_stat[i] = attack_stat[i] * 106 / 100;
        }

        dist = abs(elem - i);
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

    /* eight passes over the seven powers: the last one reads hit_se, as retail does */
    for (i = 0; i < 8; i++) {
        if (player_render_work.aura_timers[AURA_ORBITER] > 0 && i == 6) {
            damage[i] = 0;
            continue;
        }

        power = spell_damage_attacker_buf.attack->elements.power[i];
        negative = 0;
        scale = 0x1000;
        if (power == 0) {
            damage[i] = 0;
            continue;
        }

        stat = attack_stat[i];
        if (power < 0) {
            negative = 1;
            power = abs(power);
        }

        if (stat < 0) {
            scale = stat * 8 + 0x1000;
            stat = abs(stat);
        }

        stat = stat * scale * 9 / 500 + scale;
        damage[i] = power * stat;
        if (negative) {
            damage[i] = -damage[i] / 4;
        }
    }

    for (i = 0; i < 8; i++) {
        stat = defense_stat[i];
        negative = 0;
        if (stat < 0) {
            negative = 1;
            stat = abs(stat);
        }

        value = stat << 12;
        stat = (s32)sqrtf(value * sqrtf(value)) * 16;
        if (negative) {
            stat = -stat;
        }

        resist[i] = stat;
    }

    stat = 0;
    for (i = 0; i < 7; i++) {
        power = damage[i] - resist[i];
        if (power < 0) {
            power /= 2;
        }

        if (power > 0 && damage[i] != 0) {
            stat += power;
        }
    }

    stat /= 0x1000;
    craft_preview_result.damage = (stat < 1) ? 1 : stat;
    if (player_render_work.aura_timers[AURA_PROTECT] > 0 ||
            player_render_work.aura_timers[AURA_BLESS] > 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        power = spell_damage_attacker_buf.attack->status[i].chance;
        if (power != 0 && rand() % 256 <= power - 1) {
            craft_preview_result.event_flags |= 1 << i;
            spell_damage_target_buf.status_timers[i] =
                    spell_damage_attacker_buf.attack->status[i].duration;
            Stage_PushOverlayQueue(i);
        }
    }
}

s32 Spell_CalcHealPower(s16 *stats, s16 *elem_power) {
    s32 power[16];
    s32 i;
    s32 level; /* also the sum: one register in retail */
    s32 value;
    s32 scale;
    s32 negative;

    craft_clear_preview();
    for (i = 0; i < 8; i++) {
        value = elem_power[i];
        negative = 0;
        scale = 0x1000;
        if (value == 0) {
            power[i] = 0;
            continue;
        }

        if (value < 0) {
            negative = 1;
            value = abs(value);
        }

        level = stats[i];
        if (level < 0) {
            scale = level * 8 + 0x1000;
            level = abs(level);
        }

        level = level * scale * 9 / 500 + scale;
        power[i] = value * level;
        if (negative) {
            power[i] = -power[i] / 4;
        }
    }

    level = 0;
    for (i = 0; i < 7; i++) {
        value = power[i];
        if (value < 0) {
            value /= 2;
        }

        if (value > 0 && power[i] != 0) {
            level += value;
        }
    }

    level /= 0x1000;

    return (level > -1) ? level : 0;
}
