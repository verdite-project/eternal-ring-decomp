/* Memory card centered prompt box drawing helpers. */
#include "common.h"
#include "save/save_ops.h"
#include "game/item.h"
#include "game/save.h"
#include "game/ui.h"

/* retail calls it with three arguments and without a prototype */
extern void item_act_h_draw_text_fmt_a();

void McSave_DrawPromptBox(const char *text, s32 text_y, s32 char_count) {
    s32 box_x = (0x1E - char_count) * 8;

    item_w44_h_draw_panel_default(box_x, text_y, (char_count + 1) * 0x14 + 0xA, 0, 0xFF);
    item_act_h_draw_text_fmt_a(box_x + 0xE, text_y + 0xA, text);
}

void McSave_DrawColoredPromptBox(const s8 *text, s32 text_y, s32 char_count) {
    s32 box_x = (0x1E - char_count) * 8;

    func_00175DD8(box_x, text_y, 0xFFFFFA, (char_count + 1) * 0x14 + 0xA, 0, 0xFF);
    func_00177858(box_x + 0xE, text_y + 0xA, (s8 *)text);
}
