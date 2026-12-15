/* Formatted text drawing wrappers. */
#include "common.h"
#include "item/item_act_h.h"
#include "sdk/stdio.h"
#include "game/item.h"
#include "game/ui.h"

void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf(item_format_text_buf, D_0035C340, val_a, val_b);
    Hud_DrawText(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf(item_format_text_buf, D_0035C348, val_a, val_b);
    Hud_DrawText(pos_x, pos_y, item_format_text_buf);
}

void Hud_DrawSmallTextWithColor(s32 pos_x, s32 pos_y, const char *text, s32 color) {
    sprintf(item_format_text_buf, "\1\2_%3x%s", color, text);
    Hud_DrawText(pos_x, pos_y, item_format_text_buf);
}

void Hud_DrawSmallTextWithAlpha(s32 pos_x, s32 pos_y, const char *text, s32 alpha) {
    sprintf(item_format_text_buf, "@%1d\1\2%s", alpha, text);
    Hud_DrawText(pos_x, pos_y, item_format_text_buf);
}
