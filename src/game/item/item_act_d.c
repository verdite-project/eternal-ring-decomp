/* Item menu slot reset and tab prompt drawing. */
#include "common.h"
#include "item/item_act_d.h"

void item_act_d_reset_menu_slots(void) {
    ItemActDSlot **slot_ptr;
    ItemActDSlot *slot;
    s32 i;

    item_tex_state->unk_04 = 0;
    item_tex_state->timer = 0;
    slot_ptr = D_01ADE978;
    for (i = 5; i >= 0; i--) {
        slot = *slot_ptr++;
        slot->unk_30 = 0;
        slot->active = 0;
    }
}

void item_act_d_draw_page_tabs(s32 page, s32 show_all) {
    switch (page) {
        case 0:
            effect_emit_a_draw_element_icon(1, 0x110, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(0, 0x174, 0xC6, 0x80, 0x80);
            item_act_h_draw_text_fmt_b(0x90, 0xBC, D_00355170);
            item_act_h_draw_text_fmt_b(0x130, 0xC9, D_0035C2A0);
            item_act_h_draw_text_fmt_b(0x194, 0xC9, D_00355180, 0x668);
            break;
        case 1:
            effect_emit_a_draw_element_icon(1, 0x98, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(2, 0xE8, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(3, 0x138, 0xC6, 0x80, (show_all == 0) ? 0x30 : 0x80);
            effect_emit_a_draw_element_icon(0, 0x198, 0xC6, 0x80, 0x80);
            item_act_h_draw_text_fmt_b(0x90, 0xBC, D_00355190);
            item_act_h_draw_text_fmt_b(0xB8, 0xC9, D_0035C2A0);
            item_act_h_draw_text_fmt_b(0x108, 0xC9, D_003551A8);
            item_act_h_draw_text_fmt_b(0x158, 0xC9, (show_all == 0) ? D_003551B8 : D_003551C8);
            item_act_h_draw_text_fmt_b(0x1B8, 0xC9, D_00355180);
            break;
        case 2:
            effect_emit_a_draw_element_icon(1, 0x110, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(0, 0x174, 0xC6, 0x80, 0x80);
            item_act_h_draw_text_fmt_b(0x90, 0xBC, D_003551D8);
            item_act_h_draw_text_fmt_b(0x130, 0xC9, D_0035C2A0);
            item_act_h_draw_text_fmt_b(0x194, 0xC9, D_00355180, 0x668);
            break;
    }
}
