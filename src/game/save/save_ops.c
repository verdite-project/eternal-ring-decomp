/* Memory card save/load error prompt dialogs. */
#include "common.h"
#include "core/game.h"
#include "save/save_ops.h"
#include "game/item.h"
#include "game/save.h"
#include "include_asm.h"

INCLUDE_ASM(func_001C4240);
INCLUDE_ASM(func_001C4390);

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
    McSave_DrawPromptBox(D_003567F0, 0x64, 0x13);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox(D_00356810, 0x64, 0x14);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}
