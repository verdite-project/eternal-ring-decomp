#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/debug.h"
#include "game/display.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/ui.h"

s32 RingMenu_Run(s32 mode) {
    s32 fbp0; /* the frame buffer pages of the two display environments, put back after the menu */
    s32 fbp1;
    s32 frames;
    s32 result;
    s32 ret;

    frames = 0;
    fbp0 = (s32)game_dbuff.disp[0].dispfb & 0x1FF;
    fbp1 = (s32)game_dbuff.disp[1].dispfb & 0x1FF;
    Vram_SaveTexturePages();
    Memory_ZeroWords(&item_use_request, sizeof(ItemUseRequest) / sizeof(u32));
    RingMenu_Init(mode, &ring_menu_storage.menu);
    while (1) {
        frames++;
        Display_SwapMainBuffer();
        Pad_Update();
        /* retail calls the pad poll with no prototype in scope (implicit int) */
        CALL_UNPROTOTYPED(s32, GamePad_Update, (void))();
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        core_w44_b_draw_menu_overlay();
        sceGsSyncPath(0, 0);
        CdArchive_UpdateRead();
        result = RingMenu_Update();
        if (result == -1) {
            ret = -1;
            break;
        }

        if (result == -2) {
            ret = -2;
            break;
        }

        if (player_render_work.unk_1BC != 0) {
            player_render_work.unk_1BC--;
        }

        pad_buttons_pressed = ~pad_buttons_held;
        TextLog_Flush();
    }

    if (frames & 1) {
        Display_SwapMainBuffer();
    }

    game_dbuff.disp[0].dispfb = (game_dbuff.disp[0].dispfb & ~0x1FF) | fbp0;
    game_dbuff.disp[1].dispfb = (game_dbuff.disp[1].dispfb & ~0x1FF) | fbp1;
    game_dbuff_context2.disp[0].dispfb = (game_dbuff_context2.disp[0].dispfb & ~0x1FF) | fbp0;
    game_dbuff_context2.disp[1].dispfb = (game_dbuff_context2.disp[1].dispfb & ~0x1FF) | fbp1;
    Vram_RestoreTexturePages();
    sceGsSyncPath(0, 0);

    return ret;
}
