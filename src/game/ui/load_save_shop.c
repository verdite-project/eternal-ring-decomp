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
#include "sdk/stdio.h"
#include "game/input.h"

/* retail calls it with the text alone and no prototype in scope (implicit int) */
extern s32 item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, const char *text);
/* retail calls it with the text alone and no prototype in scope (implicit int) */
extern s32 item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text);

void LoadMenu_PickCard(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x50];
    s32 slide;
    s32 choice;

    (void)unused;
    ring_menu_work.step++;
    if (ring_menu_work.step < 9) {
        Menu_DrawScreenBorder();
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
        Menu_DrawScreenBorder();
        MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x10A, 0xA, "Load Data");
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
        Menu_DrawScreenBorder();
        MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x10A, 0xA, "Load Data");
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

    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0x24, 8, 0x80, 0x1D8, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x8C, 0xA, "Load Data - ");
    if (mc_menu_port == 0) {
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x11C, 0xA, "MEMORY CARD Slot 1");
    }

    if (mc_menu_port == 1) {
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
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
        Menu_DrawScreenBorder();
        MenuBar_DrawStyled(0xB0, 8, 0x80, 0xC0, 2);
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x10A, 0xA, "Save Data");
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
        Menu_DrawScreenBorder();
        MenuBar_DrawStyled(0xB0, 8, 0x80, 0xC0, 2);
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x10A, 0xA, "Save Data");
        McSave_DrawAccessIcon(0x18, 0xB8, 0);
        if (cd_archive_state.last_completed == game_work_state.dialog_id + 0x4B0 + 1) {
            ring_clear_menu_selection();
            ring_menu_work.state = 0x17;
        }

        item_w44_h_clear_icon_flag();
    }
}

void SaveMenu_Run(void) {
    s32 result;

    Menu_DrawScreenBorder();
    MenuBar_DrawStyled(0x24, 8, 0x80, 0x1D8, 2);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x8C, 0xA, "Save Data - ");
    if (mc_menu_port == 0) {
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x11C, 0xA, "MEMORY CARD Slot 1");
    }

    if (mc_menu_port == 1) {
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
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
        forge_orb_slots[i] = &forge_orb_storage[i];
    }

    item_tex_state->state = 0;
    item_tex_state->fade_timer = 0;
    item_tex_state->frame_count = 0;
    item_tex_state->gem_cursor = 0;
    item_tex_state->upload_active = 0;
    item_tex_state->backdrop_alpha = 0;
    for (i = 0; i < 6; i++) {
        slot = forge_orb_slots[i];
        slot->unk_30 = 0;
        slot->magic_id = 0;
    }

    item_act_c_clear_ring_slots();
    shop_gems_owned = 0;
    for (i = 0; i < 64; i++) {
        shop_gems_owned += magic_level_table[i];
    }

    ring_menu_buffer = buffer;
    bytes = buffer;
    for (i = 0; (u32)i < sizeof(RingMenuBuffer); i++) {
        *bytes++ = 0;
    }

    ring_menu_list_entries = &ring_menu_buffer->preview.list.rows[1];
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

s32 ShopMenu_Run(void) {
    char text[0x40];
    s32 alpha;
    s32 result;
    s32 i;
    s32 sel;
    s32 id;

    if (ring_menu_work.frame_count % 32 < 16) {
        alpha = ring_menu_work.frame_count % 32;
    } else {
        alpha = 32 - ring_menu_work.frame_count % 32;
    }

    alpha = alpha * 4 + 0x40;
    switch (item_tex_state->state) {
    case 0:
        func_0016C9A0();
        if (shop_gems_needed != 0) {
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
        }

        item_act_a_draw_item_icon(0, 1, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        item_act_a_draw_item_icon(4, 4, 0x1A0, 0xCA);
        if (shop_gems_needed == 0) {
            ring_menu_buffer->name_list.flags |= 8;
        } else {
            ring_menu_buffer->name_list.flags &= ~8;
        }

        result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
        if (result == 9) {
            ring_clear_menu_selection();
            ring_menu_work.result = -1;
        }

        if (result == 2) {
            ring_clear_menu_selection();
            for (i = 63; i >= 0; i--) {
                D_01ADE990[i].active = 0;
            }

            for (i = 0; i < ring_menu_buffer->name_list.item_count; i++) {
                D_01ADE990[i] = shop_inventory_slots[shop_menu_idx][i];
                D_01ADE990[i].count = ring_menu_buffer->name_list.chosen_counts[i];
            }

            ring_build_magic_menu_entries();
            ring_menu_buffer->name_list.prev_selected = 999;
            ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
            ring_menu_buffer->name_list.icon_id = 1;
            ring_menu_buffer->name_list.flags = 0x20C;
            ring_menu_buffer->name_list.selected = 0;
            item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
            item_tex_state->state++;
        }

        UiPanel_DrawFrame(0x20, 0x40, 0x200, 0, 0x80);
        sel = ring_menu_buffer->name_list.selected;
        id = ring_menu_buffer->name_list.slot_indices[sel];
        if (ring_menu_buffer->name_list.entry_types[sel] == 0) {
            item_act_h_draw_text_fmt_a(0x38, 0x44, item_info_table[id].name);
            item_act_h_draw_text_fmt_b(0x50, 0x52, "_773Type: Item");
            Hud_DrawSmallTextWithColor(0x140, 0x48, item_info_table[id].desc, 0x555);
        }

        if (ring_menu_buffer->name_list.entry_types[sel] == 1) {
            item_act_h_draw_text_fmt_a(0x38, 0x44, ring_info_table[id].name);
            item_act_h_draw_text_fmt_b(0x50, 0x52, "_773Type: Weapon");
            Hud_DrawSmallTextWithColor(0x140, 0x48, ring_info_table[id].desc, 0x555);
        }

        UiPanel_DrawFrame(0x180, 8, 0xA0, 8, 0x80);
        item_act_h_draw_text_fmt_b(0x198, 0x10, "Gems Owned    :");
        sprintf(text, "~%4d", shop_gems_owned);
        MenuText_DrawString(0x21C, 0x10, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x18, "Gems Needed   :");
        sprintf(text, "~%4d", shop_gems_needed);
        MenuText_DrawString(0x21C, 0x18, text, 0, 0x100);
        break;
    case 1:
        if (shop_gems_needed == shop_gems_selected) {
            item_act_a_draw_item_icon(1, 0, 0x80, 0xCA);
        }

        item_act_a_draw_item_icon(0, 9, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        item_act_a_draw_item_icon(4, 4, 0x1A0, 0xCA);
        func_0016C9F0();
        result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
        UiPanel_DrawFrame(0x180, 8, 0xA0, 8, 0x80);
        item_act_h_draw_text_fmt_b(0x198, 0x10, "Gems Owned    :");
        sprintf(text, "~%4d", shop_gems_owned);
        MenuText_DrawString(0x21C, 0x10, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x18, "Gems Needed   :");
        sprintf(text, "~%4d", shop_gems_needed);
        MenuText_DrawString(0x21C, 0x18, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x20, "Gems Selected :");
        sprintf(text, "~%4d", shop_gems_selected);
        MenuText_DrawString(0x21C, 0x20, text, 0, 0x100);
        if (result == 4 && shop_gems_needed == shop_gems_selected) {
            item_tex_state->fade_timer = 0;
            ring_menu_buffer->name_list.flags |= 0x10;
            item_tex_state->state++;
        }

        if (result == 9) {
            ring_build_shop_list(shop_menu_idx);
            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->name_list.chosen_counts[i] = D_01ADE990[i].count;
            }

            ring_menu_buffer->name_list.prev_selected = 999;
            ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
            ring_menu_buffer->name_list.icon_id = 1;
            ring_menu_buffer->name_list.flags = 0x104;
            ring_menu_buffer->name_list.selected = 0;
            item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
            item_tex_state->state = 0;
        }

        break;
    case 2:
        item_act_a_draw_item_icon(0, 0, 0x80, 0xCA);
        item_act_a_draw_item_icon(1, 1, 0xD0, 0xCA);
        item_act_a_draw_item_icon(5, 2, 0x138, 0xCA);
        RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
        UiPanel_DrawFrame(0x180, 8, 0xA0, 8, 0x80);
        item_act_h_draw_text_fmt_b(0x198, 0x10, "Gems Owned    :");
        sprintf(text, "~%4d", shop_gems_owned);
        MenuText_DrawString(0x21C, 0x10, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x18, "Gems Needed   :");
        sprintf(text, "~%4d", shop_gems_needed);
        MenuText_DrawString(0x21C, 0x18, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x20, "Gems Selected :");
        sprintf(text, "~%4d", shop_gems_selected);
        MenuText_DrawString(0x21C, 0x20, text, 0, 0x100);
        UiPanel_DrawBackground(0xAA, 0x4A, 0x12C, 0x34, 0xF0);
        UiPanel_DrawFrame(0xA8, 0x48, 0xF0, 0x18, 0x80);
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0xE4, 0x4E, "_883Is this okay?");
        CALL_UNPROTOTYPED(s32, Hud_DrawSolidRectangle, (s32, s32, s32, s32, s32, s32))(
                0xF8, item_tex_state->fade_timer * 14 + 0x5E, 0x98, 0xC, 0x202080, alpha);
        if (item_tex_state->fade_timer == 0) {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x120, 0x5E, "Yes");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x120, 0x5E, "_444Yes");
        }

        if (item_tex_state->fade_timer == 1) {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x120, 0x6C, "No");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x120, 0x6C, "_444No");
        }

        if (((pad_buttons_held & 0x10) && (pad_buttons_pressed & 0x10)) ||
                ((pad_buttons_held & 0x40) && (pad_buttons_pressed & 0x40))) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            item_tex_state->fade_timer = item_tex_state->fade_timer == 0;
        } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
            if (item_tex_state->fade_timer == 1) {
                item_tex_state->state = 10;
            } else {
                item_tex_state->fade_timer = 0;
                item_tex_state->state++;
            }
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_tex_state->state = 10;
        }

        break;
    case 3:
        if (ring_menu_work.frame_count % 3 == 0) {
            item_tex_state->fade_timer++;
            if (ring_menu_work.frame_count % 6 == 0) {
                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
            }
        }

        UiPanel_DrawFrame(0x180, 8, 0xA0, 8, 0x80);
        item_act_h_draw_text_fmt_b(0x198, 0x10, "Gems Owned    :");
        sprintf(text, "~%4d", shop_gems_owned - item_tex_state->fade_timer);
        MenuText_DrawString(0x21C, 0x10, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x18, "Gems Needed   :");
        sprintf(text, "~%4d", shop_gems_needed - item_tex_state->fade_timer);
        MenuText_DrawString(0x21C, 0x18, text, 0, 0x100);
        if (item_tex_state->fade_timer == shop_gems_needed) {
            item_tex_state->state = 10;
            for (i = 0; i < 64; i++) {
                sel = ring_menu_buffer->name_list.slot_indices[i];
                magic_level_table[sel] -= ring_menu_buffer->name_list.chosen_counts[i];
            }

            for (i = 0; i < 64; i++) {
                if (D_01ADE990[i].count != 0) {
                    if (D_01ADE990[i].kind == 0) {
                        sel = D_01ADE990[i].item_id;
                        item_icon_flags[sel] += D_01ADE990[i].count;
                        player_render_work.items_bought += D_01ADE990[i].count;
                    }

                    if (D_01ADE990[i].kind == 1) {
                        sel = D_01ADE990[i].item_id;
                        ring_icon_flags[sel] += D_01ADE990[i].count;
                        player_render_work.items_bought += D_01ADE990[i].count;
                    }
                }
            }
        }

        break;
    case 10:
        shop_gems_owned = 0;
        for (i = 0; i < 64; i++) {
            shop_gems_owned += magic_level_table[i];
        }

        UiPanel_DrawFrame(0x180, 8, 0xA0, 8, 0x80);
        item_act_h_draw_text_fmt_b(0x198, 0x10, "Gems Owned    :");
        sprintf(text, "~%4d", shop_gems_owned);
        MenuText_DrawString(0x21C, 0x10, text, 0, 0x100);
        item_act_h_draw_text_fmt_b(0x198, 0x18, "Gems Needed   :");
        sprintf(text, "~%4d", 0);
        MenuText_DrawString(0x21C, 0x18, text, 0, 0x100);
        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
        ring_build_shop_list(shop_menu_idx);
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
        item_tex_state->state = 0;
        break;
    }

    ring_menu_work.frame_count++;

    return ring_menu_work.result;
}
