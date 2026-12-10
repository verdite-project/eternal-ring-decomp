/* Saving to and loading from the memory card: the card states, the file calls, the prompts and the
   save data image. */
#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/input.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/save.h"
#include "game/ui.h"
#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/libmc.h"

/* retail calls it with the text alone and no prototype in scope (implicit int) */
extern s32 item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, const char *text);

/* retail called the memory helpers without a prototype in scope (implicit int) */
#define COPY_WORDS CALL_UNPROTOTYPED(s32, Memory_CopyWords, (void *, const void *, s32))

INCLUDE_ASM(func_001C2448);
INCLUDE_ASM(func_001C2B10);
INCLUDE_ASM(func_001C2BB8);
INCLUDE_ASM(func_001C2FC8);

s32 McSave_OpenWriteFile(char *path) {
    return sceMcOpen(mc_save_work.port, mc_save_work.slot, path, 0x203);
}

s32 McSave_OpenReadFile(char *path) {
    return sceMcOpen(mc_save_work.port, mc_save_work.slot, path, 1);
}

s32 McSave_WriteFile(void *buf, s32 size) {
    return sceMcWrite(mc_save_work.mc_fd, buf, size);
}

s32 McSave_ReadFile(void *buf, s32 size) {
    return sceMcRead(mc_save_work.mc_fd, buf, size);
}

s32 McSave_CloseFile(void) {
    return sceMcClose(mc_save_work.mc_fd);
}

INCLUDE_ASM(func_001C3118);
INCLUDE_ASM(func_001C3980);
INCLUDE_ASM(func_001C3CF0);
INCLUDE_ASM(func_001C3EE8);

s32 McSave_FormatCard(void) {
    return sceMcFormat(mc_save_work.port, mc_save_work.slot);
}

INCLUDE_ASM(func_001C4118);

s32 McSave_ShowCardSwitched(void) {
    s32 result = 0;

    CALL_UNPROTOTYPED(s32, item_w44_h_draw_footer_icons, (s32))(1);
    if (mc_save_work.pending_op == 4 && mc_save_work.info_checked != 0) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(56, 100, 460, 12, 255);
            item_act_h_draw_text_fmt_a(156, 110, "MEMORY CARD(PS2) switched.");
            item_act_h_draw_text_fmt_a(226, 122, "Load failed.");
        } else {
            item_w44_h_draw_panel_default(40, 100, 500, 12, 255);
            item_act_h_draw_text_fmt_a(152, 110, "MEMORY CARD(PS2) switched.");
            item_act_h_draw_text_fmt_a(120, 122, "Validity of data not guaranteed.");
        }

        if ((pad_buttons_held & 0x2000) != 0) {
            result = !(pad_buttons_pressed & 0x2000) ? 0 : -2;
        }
    } else {
        item_w44_h_draw_panel_default(64, 100, 460, 12, 255);
        item_act_h_draw_text_fmt_a(164, 110, "MEMORY CARD(PS2) switched.");
        item_act_h_draw_text_fmt_a(244, 122, "Check again.");
        if ((pad_buttons_held & 0x2000) != 0) {
            result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
        }
    }

    return result;
}

s32 McSave_ShowCardRemoved(void) {
    s32 result = 0;

    CALL_UNPROTOTYPED(s32, item_w44_h_draw_footer_icons, (s32))(1);
    if (mc_save_work.pending_op == 0) {
        if (mc_save_work.card_type == 1 || mc_save_work.card_type == 3) {
            McSave_DrawPromptBox("Please insert MEMORY CARD(PS2)", 100, 20);
        } else {
            McSave_DrawPromptBox("No MEMORY CARD(PS2) detected.", 100, 17);
        }
    } else if (mc_save_work.pending_op == 4 && mc_save_work.info_checked != 0) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(72, 100, 440, 12, 255);
            item_act_h_draw_text_fmt_a(162, 110, "MEMORY CARD(PS2) removed.");
            item_act_h_draw_text_fmt_a(232, 122, "Load failed.");
        } else {
            item_w44_h_draw_panel_default(40, 100, 500, 12, 255);
            item_act_h_draw_text_fmt_a(152, 110, "MEMORY CARD(PS2) removed.");
            item_act_h_draw_text_fmt_a(120, 122, "Validity of data not guaranteed.");
        }
    } else {
        McSave_DrawPromptBox("MEMORY CARD(PS2) removed.", 100, 18);
    }

    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowFormatFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Format failed.", 100, 13);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowLoadFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Load Data failed.", 100, 15);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoSavedData(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("No saved data.", 100, 15);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowInsertCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Please insert MEMORY CARD(PS2)", 100, 19);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("No MEMORY CARD(PS2) detected.", 100, 20);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoSpace(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    item_w44_h_draw_panel_default(80, 100, 420, 12, 255);
    item_act_h_draw_text_fmt_a(160, 110, "Not enough space for save.");
    item_act_h_draw_text_fmt_a(200, 122, "Min. 100KB needed.");
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

void McSave_DrawPromptBox(const char *text, s32 text_y, s32 char_count) {
    s32 box_x = (30 - char_count) * 8;

    item_w44_h_draw_panel_default(box_x, text_y, (char_count + 1) * 20 + 10, 0, 255);
    item_act_h_draw_text_fmt_a(box_x + 14, text_y + 10, text);
}

void McSave_DrawColoredPromptBox(const char *text, s32 text_y, s32 char_count) {
    s32 box_x = (30 - char_count) * 8;

    func_00175DD8(box_x, text_y, 0xFFFFFA, (char_count + 1) * 20 + 10, 0, 255);
    func_00177858(box_x + 14, text_y + 10, text);
}

void SaveData_PackBuffer(void) {
    void *buf = stage_asset_buf_a;
    SavePackBuffer *pack = buf;

    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(pack, 0x3A00);
    core_w44_d_sync_slot_transforms();
    Vector_Copy(save_camera_anchor.vec0, game_camera.pos);
    Vector_Copy(save_camera_anchor.vec1, game_camera.rot);
    save_camera_anchor.active_flag = current_stage_id;
    COPY_WORDS(pack->clock_state, &game_clock_state, 6);
    COPY_WORDS(pack->render_work, &player_render_work, 0x80);
    COPY_WORDS(pack->game_work, &game_work_state, 0x140);
    COPY_WORDS(pack->field_state_a, stage_world_flags, 0x640);
    COPY_WORDS(pack->field_state_b, stage_field_state_b, 0x190);
    COPY_WORDS(pack->field_state_c, stage_entity_spawn_flags, 0x320);
    COPY_WORDS(pack->camera_anchor, &save_camera_anchor, 0x10);
    COPY_WORDS(pack->map_state_a, stage_prop_placements, 0x1400);
    COPY_WORDS(pack->map_state_b, stage_actor_placements, 0x1400);
    COPY_WORDS(pack->item_flags_a, ring_icon_flags, 4);
    COPY_WORDS(pack->item_flags_b, item_icon_flags, 0x20);
    COPY_WORDS(pack->ring_counts, ring_owned_counts, 0x20);
    COPY_WORDS(pack->magic_levels, magic_level_table, 0x10);
    pack->valid = 1;
    FlushCache(0);
}

s32 SaveData_UnpackBuffer(void) {
    void *buf = stage_asset_buf_a;
    SavePackBuffer *pack = buf;

    if (pack->valid != 1) {
        return 1;
    }

    COPY_WORDS(&game_clock_state, pack->clock_state, 6);
    COPY_WORDS(&player_render_work, pack->render_work, 0x80);
    COPY_WORDS(&game_work_state, pack->game_work, 0x140);
    COPY_WORDS(stage_world_flags, pack->field_state_a, 0x640);
    COPY_WORDS(stage_field_state_b, pack->field_state_b, 0x190);
    COPY_WORDS(stage_entity_spawn_flags, pack->field_state_c, 0x320);
    COPY_WORDS(&save_camera_anchor, pack->camera_anchor, 0x10);
    COPY_WORDS(stage_prop_placements, pack->map_state_a, 0x1400);
    COPY_WORDS(stage_actor_placements, pack->map_state_b, 0x1400);
    COPY_WORDS(ring_icon_flags, pack->item_flags_a, 4);
    COPY_WORDS(item_icon_flags, pack->item_flags_b, 0x20);
    COPY_WORDS(ring_owned_counts, pack->ring_counts, 0x20);
    COPY_WORDS(magic_level_table, pack->magic_levels, 0x10);
    game_work_state.dialog_trigger = 0;
    game_work_state.unk_26C = 0;
    game_work_state.clock_pause_b = 0;

    return 0;
}

INCLUDE_ASM(func_001C4B40);
