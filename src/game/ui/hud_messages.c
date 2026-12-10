#include "common.h"
#include "include_asm.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/input.h"
#include "game/ui.h"

/* retail calls it as returning int (no prototype in scope); it returns nothing */
extern s32 item_act_f_close_quick_item_bar(void);
/* func_001789C8 is called the same way here (as int), through CALL_UNPROTOTYPED since ui.h
   declares it */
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

void HudMessage_Update(void) {
    HudMessage tmp;
    char text[0x100];
    HudMessage *msg;
    s32 removed;
    s32 i;
    s32 j;

    removed = 0;
    for (i = 0; i < 32; i++) {
        if (hud_messages[i].active != 0) {
            msg = &hud_messages[i];
            sprintf(text, "@%1d_%03x%s", msg->fade / 2, msg->color, msg->text);
            func_00178028((640 - strlen(msg->text) * 12) / 2, 0xC0, text);
            if (msg->fade < 16 && msg->fading_out == 0) {
                msg->fade++;
                if (msg->fade == 16) {
                    msg->fading_out = 1;
                }
            }

            if (msg->fading_out == 1 && msg->timer < 0x33) {
                msg->fade--;
                if (msg->fade <= 0) {
                    msg->fade = 0;
                }
            }

            msg->timer--;
            if (msg->timer <= 0) {
                msg->timer = 0;
                removed = 1;
                msg->active = 0;
            }

            break;
        }
    }

    if (removed) {
        for (i = 0; i < 31; i++) {
            for (j = i + 1; j < 32; j++) {
                if (hud_messages[i].active == 0 && hud_messages[j].active == 1) {
                    tmp = hud_messages[i];
                    hud_messages[i] = hud_messages[j];
                    hud_messages[j] = tmp;
                }
            }
        }
    }
}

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

s32 MessageWindow_Update(void) {
    s32 drawn;
    u32 cmd;
    s32 value;
    u32 kind;

    drawn = 0;
    if (message_window.state == 0) {
        return 0;
    }

    if (message_window.entry == 0 && message_window.state == 1) {
        if (message_window.open_size == 0) {
            message_window.fade_state = 1;
            message_window.alpha = 0;
        }

        message_window.open_size += 8;
        CALL_UNPROTOTYPED(s32, func_001789C8, (s32, s32, s32))(
                0x48, 0x98, message_window.open_size | (message_window.style & 0xFF00));
        drawn = 1;
        if (message_window.open_size < 0x40) {
            goto opening;
        }
    }

    if (message_window.state == 3 && message_window.entry == 0 && message_window.entry_count != 0) {
        message_window.state = 1;
        message_window.open_size = 0x40;
    }

    if (message_window.state == 2) {
        message_window.open_size -= 8;
        CALL_UNPROTOTYPED(s32, func_001789C8, (s32, s32, s32))(
                0x48, 0x98, message_window.open_size | (message_window.style & 0xFF00));
        if (message_window.open_size >= 8) {
opening:

            return 1;
        }

        message_window.state = 0;

        return 0;
    }

    if (message_window.state == 3) {
        CALL_UNPROTOTYPED(s32, func_001789C8, (s32, s32, s32))(
                0x48, 0x98, (message_window.style & 0xFF00) | 0x40);

        return message_window.state;
    }

    switch ((u8)message_window.style) {
    case 0:
    case 0x10:
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
            if (message_window.entry != message_window.entry_count) {
                message_window.entry = message_window.entry_count;
            } else {
                message_window.entry_count = 0;
                message_window.entry = 0;
                message_window.state = (message_window.style & 0x10) ? 2 : 3;
            }
        }

        break;
    case 1:
    case 0x11:
        if (message_window.entry != message_window.entry_count) {
            message_window.frames = 0;
        } else {
            if (message_window.hold_frames < message_window.frames + 0x10 &&
                    message_window.fade_state == 1) {
                message_window.fade_state = 2;
            }

            if (message_window.hold_frames < message_window.frames++) {
                message_window.entry_count = 0;
                message_window.frames = 0;
                message_window.entry = 0;
                message_window.state = (message_window.style & 0x10) ? 2 : 3;
            }
        }

        break;
    }

    if (message_window.fade_state == 1) {
        message_window.alpha += 8;
        if (message_window.alpha >= 0x80) {
            message_window.alpha = 0x80;
        }
    }

    if (message_window.fade_state == 2) {
        message_window.alpha -= 8;
        if (message_window.alpha <= 0) {
            message_window.alpha = 0;
        }
    }

    cmd = message_window.entries[message_window.entry];
    kind = cmd >> 16;
    value = cmd & 0xFFFF;
    if (message_window.delay > 0) {
        message_window.delay--;
    } else if (message_window.wait == 0) {
        switch (kind) {
        case 0:
            if (D_0035B844 == 0) {
                message_window.entry++;
            }

            message_window.delay = message_window.speed;
            break;
        case 1:
        case 2:
        case 4:
        case 6:
            message_window.entry++;
            break;
        case 3:
            message_window.wait = value;
            break;
        case 5:
            message_window.speed = value;
            message_window.entry++;
            break;
        }

        if (message_window.entry >= message_window.entry_count) {
            message_window.entry = message_window.entry_count;
        }
    } else {
        message_window.wait = message_window.wait - 1;
        if (message_window.wait <= 0) {
            message_window.wait = 0;
            message_window.entry++;
        }
    }

    if (drawn == 0) {
        CALL_UNPROTOTYPED(s32, func_001789C8, (s32, s32, s32))(
                0x48, 0x98, (message_window.style & 0xFF00) | 0x40);
    }

    func_00179B30(message_window.style);

    return message_window.state;
}
