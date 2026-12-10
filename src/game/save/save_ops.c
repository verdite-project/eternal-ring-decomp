/* Memory card save/load error prompt dialogs. */
#include "common.h"
#include "core/game.h"
#include "save/save_ops.h"
#include "game/item.h"
#include "game/save.h"
#include "include_asm.h"

/* retail calls it with the text alone and no prototype in scope (implicit int) */
extern s32 item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, const char *text);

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
    McSave_DrawPromptBox("Format failed.", 0x64, 0xD);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowLoadFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Load Data failed.", 0x64, 0xF);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoSavedData(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("No saved data.", 0x64, 0xF);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowInsertCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Please insert MEMORY CARD(PS2)", 0x64, 0x13);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("No MEMORY CARD(PS2) detected.", 0x64, 0x14);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}
