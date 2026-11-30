/* Memory card centered prompt box drawing helpers. */
#include "common.h"
#include "save/save_ops.h"

extern void item_w44_h_draw_panel_default(s32 x, s32 y, s32 width, s32 style, s32 alpha);
extern void func_00175DD8(s32 x, s32 y, s32 color, s32 width, s32 style, s32 alpha);
extern void item_act_h_draw_text_fmt_a(); /* match: 3-arg wrapper leaves $a3 untouched */
extern void func_00177858(s32 x, s32 y, s8 *text);

void McSave_DrawPromptBox(const s8 *text, s32 text_y, s32 char_count) {
    s32 box_x = (0x1E - char_count) * 8;

    item_w44_h_draw_panel_default(box_x, text_y, (char_count + 1) * 0x14 + 0xA, 0, 0xFF);
    item_act_h_draw_text_fmt_a(box_x + 0xE, text_y + 0xA, text);
}

void McSave_DrawColoredPromptBox(const s8 *text, s32 text_y, s32 char_count) {
    s32 box_x = (0x1E - char_count) * 8;

    func_00175DD8(box_x, text_y, 0xFFFFFA, (char_count + 1) * 0x14 + 0xA, 0, 0xFF);
    func_00177858(box_x + 0xE, text_y + 0xA, (s8 *)text);
}
