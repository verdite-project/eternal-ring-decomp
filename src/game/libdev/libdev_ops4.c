#include "common.h"
#include "libdev/libdev_ops.h"
#include "game_work.h"
#include "game/libdev.h"

void player_award_enemy_exp(ActorData *data) {
    GameWork *stats;
    s32 reward;
    s32 diff_bonus;
    s32 gained_exp;

    player_add_mp(data->mp_reward);
    stats = &game_work_state;
    reward = data->exp_reward;
    diff_bonus = (reward - stats->level) * 4;
    if (diff_bonus < 0) {
        diff_bonus = 0;
    }

    gained_exp = (reward * 4 + diff_bonus) * (stats->level + 1) / stats->level;
    if (reward == 10000 && stats->level != 99) {
        gained_exp = stats->next_exp;
    }

    Player_GainExp(gained_exp, 1);
}
