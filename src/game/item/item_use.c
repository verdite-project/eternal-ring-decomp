#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/item.h"
#include "game/player.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/entity.h"
#include "sdk/stdlib.h"

void Item_Use(s32 item_id) {
    ItemInfo *info;
    ModelInstance *model;
    s32 i;
    s32 roll;

    if (player_render_work.unk_1BC != 0) {
        return;
    }

    info = &item_info_table[item_id];
    Memory_CopyWords(&item_used_info, info, 0x20);
    if (info->consume_mode == 0) {
        if (--item_icon_flags[item_id] <= 0) {
            item_icon_flags[item_id] = 0;
            if (item_id == game_work_state.active_item) {
                game_work_state.active_item = 0;
            }
        }
    } else if (info->consume_mode != 1) {
        roll = rand() % 256;
        if (roll < item_info_table[item_id].consume_chance) {
            if (--item_icon_flags[item_id] <= 0) {
                item_icon_flags[item_id] = 0;
            }
        }
    }

    model = player_render_work.interaction_target;
    if (model != NULL) {
        if (model->info->flags.fields.script_id != 0) {
            Script_StartVm(model->info->flags.fields.script_id, model);
        } else {
            Script_StartVm(0x7FFE, model);
        }
    } else {
        Script_StartVm(0x7FFE, NULL);
    }

    switch (info->use_kind) {
    case 0x33:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x204, 0x40007F);
            entity_w41_c_add_hp(info->amount);
        }

        break;
    case 0x34:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x204, 0x3E007F);
            entity_w41_c_add_hp(info->amount);
        }

        break;
    case 0x35:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x204, 0x3C007F);
            entity_w41_c_add_hp(info->amount);
        }

        break;
    case 0x36:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x204, 0x4A007F);
            entity_w41_c_add_mp(info->amount);
        }

        break;
    case 0x37:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x204, 0x48007F);
            entity_w41_c_add_mp(info->amount);
        }

        break;
    case 0x38:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x204, 0x46007F);
            entity_w41_c_add_mp(info->amount);
        }

        break;
    case 0x39:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x40007F);
            entity_w41_c_add_hp(info->amount);
            entity_w41_c_add_mp(info->amount2);
        }

        break;
    case 0x3A:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x3C007F);
            game_work_state.cur_hp = game_work_state.max_hp;
            game_work_state.cur_mp = game_work_state.max_mp;
        }

        break;
    case 0x3B:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x3E007F);
            D_001FFB06[0] = 0;
        }

        break;
    case 0x3C:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x3E007F);
            D_001FFB08[0] = 0;
        }

        break;
    case 0x3D:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x3E007F);
            D_001FFB02[0] = 0;
        }

        break;
    case 0x3E:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x3E007F);
            D_001FFB04[0] = 0;
        }

        break;
    case 0x3F:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x32007F);
            player_render_work.unk_1BE = info->amount;
        }

        break;
    case 0x40:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            entity_w41_c_add_element_exp(0, info->amount);
        }

        break;
    case 0x41:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            entity_w41_c_add_element_exp(1, info->amount);
        }

        break;
    case 0x42:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            entity_w41_c_add_element_exp(2, info->amount);
        }

        break;
    case 0x43:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            entity_w41_c_add_element_exp(3, info->amount);
        }

        break;
    case 0x44:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            entity_w41_c_add_element_exp(4, info->amount);
        }

        break;
    case 0x45:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            entity_w41_c_add_element_exp(5, info->amount);
        }

        break;
    case 0x46:
        if (player_render_work.unk_1BC == 0) {
            player_render_work.unk_1BC = 0x2A;
            sound_ops_a_play_se_simple(0x214, 0x38007F);
            for (i = 0; i < 7; i++) {
                entity_w41_c_add_element_exp(i, info->amount);
            }
        }

        break;
    }
}
