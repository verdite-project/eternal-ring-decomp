#include "common.h"
#include "include_asm.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/ui.h"

/* retail calls it as returning int (no prototype in scope); it returns nothing */
extern s32 item_act_f_close_quick_item_bar(void);
INCLUDE_ASM(func_0017AA60);
INCLUDE_ASM(func_0017AB90);
INCLUDE_ASM(func_0017ADC0);
INCLUDE_ASM(func_0017B000);
INCLUDE_ASM(func_0017B380);

void HudMessage_Add(const char *text, s32 color) {
    s32 i;

    for (i = 0; i < 32 && hud_messages[i].active != 0; i++) {
    }

    if (i != 32) {
        HudMessage *msg = &hud_messages[i];

        msg->active = 1;
        msg->timer = 0xAA;
        msg->color = color;
        msg->fade = 0;
        msg->fading_out = 0;
        strcpy(msg->text, text);
    }
}

void HudMessage_AddPrefixed(const char *text, s32 color) {
    s32 i;

    for (i = 0; i < 32 && hud_messages[i].active != 0; i++) {
    }

    if (i != 32) {
        HudMessage *msg = &hud_messages[i];

        msg->active = 1;
        msg->timer = 0x80;
        msg->color = color;
        msg->fade = 0;
        msg->fading_out = 0;
        sprintf(msg->text, D_0035C340, text);
    }
}

INCLUDE_ASM(func_0017B810);

void Hud_Reset(void) {
    s32 i;

    message_window.state = 0;
    ring_select_bar.timer = 0;
    ring_select_bar.slot = 0;
    message_window.fade_state = message_window.alpha = message_window.open_size =
            message_window.wait = message_window.frames = message_window.entry_count = 0;
    item_act_f_close_quick_item_bar();
    for (i = 0; i < 32; i++) {
        hud_messages[i].active = 0;
    }

    game_work_state.ring_charge = 0;
    game_work_state.regen_frames = 0;
}

void Hud_ClearOverlays(void) {
    s32 i;

    message_window.state = 0;
    ring_select_bar.timer = 0;
    ring_select_bar.slot = 0;
    message_window.fade_state = message_window.alpha = message_window.open_size =
            message_window.wait = message_window.frames = message_window.entry_count = 0;
    item_act_f_close_quick_item_bar();
    for (i = 0; i < 32; i++) {
        hud_messages[i].active = 0;
    }
}

INCLUDE_ASM(func_0017BCB8);
