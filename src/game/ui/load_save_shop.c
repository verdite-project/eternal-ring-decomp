/* The load and save screens of the menu and the gem shop. */
#include "common.h"
#include "include_asm.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game_work.h"

void LoadMenu_PickCard(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x50];
    s32 slide;
    s32 choice;

    (void)unused;
    ring_menu_work.step++;
    if (ring_menu_work.step < 9) {
        func_00166CD0();
        if (D_0035C4D0 != 2) {
            slide = (8 - ring_menu_work.step) * 2;
            StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
            StatusPanel_DrawClock(0x288 - (slide * 0xF8) / 16, 0x14);
            StatusPanel_DrawElementPowers(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        } else {
            ring_menu_work.step = 8;
        }

        return;
    }

    if (ring_menu_work.step == 9) {
        ListMenu_Open(6, ring_menu_work.card_port_sel);
    }

    if (ring_menu_work.equip_slots[0] == 0) {
        func_00166CD0();
        func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x10A, 0xA, "Load Data");
        choice = ListMenu_Update(6, 0);
        if (choice == 0) {
            ring_clear_menu_selection();
            if (D_0035C4D0 == 0) {
                ring_menu_work.state = 1;
            } else {
                ring_menu_work.result = -1;
            }
        } else if (choice & 0x100) {
            ring_menu_work.card_port_sel = choice & 0xFF;
            mc_menu_port = choice & 0xFF;
            ring_menu_work.equip_slots[0] = 1;
            item_act_a_set_cursor_target(0x294, 0x70, 0xC);
        }
    } else {
        func_00166CD0();
        func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x10A, 0xA, "Load Data");
        ring_clear_menu_selection();
        ring_menu_work.state = 0x15;
        item_w44_h_clear_icon_flag();
    }
}

void LoadMenu_Run(void) {
    s32 result;

    if (ring_menu_work.equip_slots[0] > 0) {
        ring_menu_work.equip_slots[0]++;
        if (ring_menu_work.equip_slots[0] >= 9) {
            ring_clear_menu_selection();
            ring_menu_work.result = -2;
        }

        return;
    }

    func_00166CD0();
    func_001683B0(0x24, 8, 0x80, 0x1D8, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x8C, 0xA, "Load Data - ");
    if (mc_menu_port == 0) {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x11C, 0xA, "MEMORY CARD Slot 1");
    }

    if (mc_menu_port == 1) {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x11C, 0xA, "MEMORY CARD Slot 2");
    }

    if (ring_menu_work.step == 0) {
        McSave_InitWork(mc_menu_port, 1);
        ListMenu_Open(0x11, 0);
    }

    ring_menu_work.step++;
    result = McSave_UpdateScreen();
    switch (result) {
    case 0:
        break;
    case 1:
        ring_menu_work.equip_slots[0] = result;
        break;
    case -1:
        ring_clear_menu_selection();
        ring_menu_work.state = 0x14;
        item_w44_h_set_icon_flag();
        break;
    }
}

void SaveMenu_PickCard(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x50];
    s32 choice;

    (void)unused;
    if (ring_menu_work.step == 0) {
        ListMenu_Open(6, ring_menu_work.card_port_sel);
        CdArchive_ReadEntry(game_work_state.dialog_id + 0x4B0, stage_asset_buf_c, 1, 0);
    }

    ring_menu_work.step++;
    if (ring_menu_work.equip_slots[0] == 0) {
        func_00166CD0();
        MenuBar_DrawStyled(0xB0, 8, 0x80, 0xC0, 2);
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x10A, 0xA, "Save Data");
        choice = ListMenu_Update(6, 0);
        if (choice == 0) {
            ring_clear_menu_selection();
            if (D_0035C4D0 == 0) {
                ring_menu_work.state = 1;
            } else {
                ring_menu_work.result = -1;
            }
        } else if (choice & 0x100) {
            ring_menu_work.card_port_sel = choice & 0xFF;
            mc_menu_port = choice & 0xFF;
            ring_menu_work.equip_slots[0] = 1;
            item_act_a_set_cursor_target(0x294, 0x70, 0xC);
        }
    } else {
        func_00166CD0();
        MenuBar_DrawStyled(0xB0, 8, 0x80, 0xC0, 2);
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x10A, 0xA, "Save Data");
        McSave_DrawAccessIcon(0x18, 0xB8, 0);
        if (D_001F6BBC[0] == game_work_state.dialog_id + 0x4B0 + 1) {
            ring_clear_menu_selection();
            ring_menu_work.state = 0x17;
        }

        item_w44_h_clear_icon_flag();
    }
}

void SaveMenu_Run(void) {
    s32 result;

    func_00166CD0();
    MenuBar_DrawStyled(0x24, 8, 0x80, 0x1D8, 2);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x8C, 0xA, "Save Data - ");
    if (mc_menu_port == 0) {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x11C, 0xA, "MEMORY CARD Slot 1");
    }

    if (mc_menu_port == 1) {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x11C, 0xA, "MEMORY CARD Slot 2");
    }

    if (ring_menu_work.step == 0) {
        McSave_InitWork(mc_menu_port, 0);
        ListMenu_Open(0x11, 0);
    }

    ring_menu_work.step++;
    result = McSave_UpdateScreen();
    switch (result) {
    case 0:
        break;
    case 1:
        ring_clear_menu_selection();
        ring_menu_work.result = -1;
        break;
    case -1:
        ring_clear_menu_selection();
        ring_menu_work.state = 0x16;
        item_w44_h_set_icon_flag();
        break;
    }
}

void *ShopMenu_Init(s32 shop_idx, void *buffer) {
    EffectOrbSlot *slot;
    u8 *bytes;
    s32 i;

    shop_menu_idx = shop_idx;
    ring_menu_work.frame_count = 0;
    ring_menu_work.step = 0;
    ring_menu_work.result = 0;
    menu_cursor_drawn_x = -0x80;
    menu_cursor_drawn_y = ring_menu_work.page_index * 16 + 0x70;
    menu_cursor_x = -0x80;
    item_cursor_interp.duration = 0;
    D_0035C4E8 = 1;
    item_tex_state = &D_002103B0;
    menu_cursor_y = ring_menu_work.page_index * 16 + 0x70;
    for (i = 5; i >= 0; i--) {
        D_01ADE978[i] = &D_00210BB0[i];
    }

    item_tex_state->state = 0;
    item_tex_state->fade_timer = 0;
    item_tex_state->frame_count = 0;
    item_tex_state->unk_04 = 0;
    item_tex_state->upload_active = 0;
    item_tex_state->backdrop_alpha = 0;
    for (i = 0; i < 6; i++) {
        slot = D_01ADE978[i];
        slot->unk_30 = 0;
        slot->magic_id = 0;
    }

    item_act_c_clear_ring_slots();
    D_0035C4D4 = 0;
    for (i = 0; i < 64; i++) {
        D_0035C4D4 += magic_level_table[i];
    }

    ring_menu_buffer = buffer;
    bytes = buffer;
    for (i = 0; (u32)i < sizeof(RingMenuBuffer); i++) {
        *bytes++ = 0;
    }

    ring_menu_list_entries = ring_menu_buffer->list_items;
    Player_UpdateElemPower();
    ring_build_shop_list(shop_idx);
    ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
    ring_menu_buffer->name_list.prev_selected = 999;
    ring_menu_buffer->name_list.pos_x = 0x20;
    ring_menu_buffer->name_list.pos_y = 0x60;
    ring_menu_buffer->name_list.width = 0x200;
    ring_menu_buffer->name_list.height = 0x44;
    ring_menu_buffer->name_list.page_rows = 5;
    ring_menu_buffer->name_list.icon_id = 1;
    ring_menu_buffer->name_list.flags = 0x104;
    ring_menu_buffer->name_list.selected = 0;
    item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    item_act_g_reset_cd_req();

    return buffer + 0x20000;
}

INCLUDE_ASM(func_001750F0);
