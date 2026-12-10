/* The prompt shown when the memory card has too little free space for a save. */
#include "common.h"
#include "game/save.h"
#include "game/item.h"
#include "game/input.h"

/* retail calls it with the text alone and no prototype in scope (implicit int) */
extern s32 item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, const char *text);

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
