#include "common.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/ring.h"
#include "game/ui.h"
#include "game/input.h"
#include "game/sound.h"
#include "game/core.h"

void Ui_InitImageTable(UiImageBlock *block) {
    s32 i;

    for (i = 127; i >= 0; i--) {
        ui_image_headers[i] = &block->headers[i];
    }

    ui_image_data = block->data;
}

void RingMenu_Init(s32 mode, void *buffer) {
    u8 *bytes;
    s32 i;
    u32 n;

    D_0035C4D0 = mode;
    D_0035C4E8 = 1;
    if (mode == 0) {
        ring_menu_work.state = 1;
        ring_menu_work.frame_count = 0;
        ring_menu_work.step = 0;
        ring_menu_work.result = 0;
    }

    if (mode == 1) {
        ring_menu_work.state = 0x16;
        ring_menu_work.frame_count = 0;
        ring_menu_work.step = 0;
        ring_menu_work.result = 0;
    }

    if (mode == 2) {
        ring_menu_work.state = 0x14;
        ring_menu_work.step = 8;
        ring_menu_work.frame_count = 0;
        ring_menu_work.result = 0;
    }

    menu_cursor_drawn_x = -0x80;
    menu_cursor_drawn_y = ring_menu_work.page_index * 16 + 0x70;
    menu_cursor_x = -0x80;
    menu_cursor_y = ring_menu_work.page_index * 16 + 0x70;
    item_cursor_interp.duration = 0;
    shop_gems_owned = 0;
    for (i = 0; i < 64; i++) {
        shop_gems_owned += magic_level_table[i];
    }

    for (i = 7; i >= 0; i--) {
        ring_menu_work.equip_slots[i] = 0;
    }

    ring_menu_buffer = buffer;
    bytes = buffer;
    for (n = 0; n < sizeof(RingMenuBuffer); n++) {
        *bytes++ = 0;
    }

    ring_menu_list_entries = &ring_menu_buffer->preview.list.rows[1];
    Player_UpdateElemPower();
    item_act_g_reset_cd_req();
    item_act_g_play_cancel_sfx(1);
}

s32 RingMenu_Update(void) {
    u8 unused[0x50]; /* never used; retail's frame has room for it */
    s32 i;

    (void)unused;
    ring_menu_work.pending_slot = -1;
    ring_menu_state_handlers[ring_menu_work.state]();
    if (ring_menu_work.result >= 0) {
        if (D_0035C4E8 != 0) {
            MenuCursor_Draw();
        }

        ring_draw_menu_prompts();
        if ((pad_buttons_held & 1) && (pad_buttons_pressed & 1)) {
            item_act_g_noop_b();
        }

        ring_menu_work.frame_count++;
    }

    for (i = 0; i < 8; i++) {
        game_work_state.unk_90[i] = game_work_state.elem_power[i];
    }

    Sound_StepAndPollBgm();

    return ring_menu_work.result;
}
