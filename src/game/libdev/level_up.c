#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/ui.h"

/* Experience and levelling up: max HP and MP and the element levels grow with each level. */

void Player_GainExp(s32 exp_gain, s32 play_se) {
    s32 shown;
    s32 level;
    s32 hp_gain;
    s32 mp_gain;
    s32 i;

    if (game_work_state.accessory_flags & ACCESSORY_RING_OF_INSIGHT) {
        game_work_state.exp += exp_gain * 12 / 10;
    } else {
        game_work_state.exp += exp_gain;
    }

    shown = 0;
    while (exp_gain >= game_work_state.next_exp) {
        exp_gain -= game_work_state.next_exp;
        game_work_state.next_exp = level_exp_table[game_work_state.level];
        if (game_work_state.level < 99) {
            level = ++game_work_state.level;
            if (level == 2) {
                game_work_state.max_hp += 4;
                game_work_state.max_mp += 36;
                for (i = 0; i < 7; i++) {
                    game_work_state.elem_levels[i] += 2;
                }
            } else if (level >= 91) {
                for (i = 0; i < 7; i++) {
                    game_work_state.elem_levels[i] += 2;
                }

                game_work_state.max_hp++;
                if (game_work_state.max_hp >= 999) {
                    game_work_state.max_hp = 999;
                }
            } else {
                hp_gain = level % 5 + level / 2;
                if (level >= 41) {
                    hp_gain = hp_gain * (99 - level) / 112;
                }

                mp_gain = level % 6 + level * 2 / 3;
                if (level >= 41) {
                    mp_gain = mp_gain * (99 - level) / 180;
                }

                game_work_state.max_hp += hp_gain;
                if (game_work_state.max_hp >= 999) {
                    game_work_state.max_hp = 999;
                }

                game_work_state.max_mp += mp_gain;
                if (game_work_state.max_mp >= 999) {
                    game_work_state.max_mp = 999;
                }

                if (game_work_state.level % 2 == 0) {
                    game_work_state.elem_levels[0]++;
                }

                if (game_work_state.level % 2 == 1) {
                    game_work_state.elem_levels[1]++;
                }

                if (game_work_state.level % 2 == 0) {
                    game_work_state.elem_levels[2]++;
                }

                if (game_work_state.level % 2 == 1) {
                    game_work_state.elem_levels[3]++;
                }

                if (game_work_state.level % 2 == 0) {
                    game_work_state.elem_levels[4]++;
                }

                if (game_work_state.level % 2 == 1) {
                    game_work_state.elem_levels[5]++;
                }

                if (game_work_state.level % 2 == 0) {
                    game_work_state.elem_levels[6]++;
                }
            }

            Player_UpdateElemPower();
            if (play_se != 0 && shown == 0) {
                HudMessage_Add("Level up!", 0x883);
                shown = 1;
            }
        }
    }

    game_work_state.next_exp -= exp_gain;
}
