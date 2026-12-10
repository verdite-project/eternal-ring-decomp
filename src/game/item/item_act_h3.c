/* Formatted text drawing wrappers. */
#include "common.h"
#include "item/item_act_h.h"
#include "sdk/stdio.h"
#include "game/item.h"
#include "game/ui.h"

void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf(item_format_text_buf, D_0035C340, val_a, val_b);
    func_00177858(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf(item_format_text_buf, D_0035C348, val_a, val_b);
    func_00177858(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, const char *text, s32 color) {
    sprintf(item_format_text_buf, D_003559D0, color, text);
    func_00177858(pos_x, pos_y, item_format_text_buf);
}

void item_act_h_draw_text_fmt_d(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b) {
    sprintf(item_format_text_buf, D_003559E0, val_b, val_a);
    func_00177858(pos_x, pos_y, item_format_text_buf);
}
