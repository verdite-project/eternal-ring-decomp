#include "common.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/debug.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/save.h"
#include "game/ui.h"
#include "include_asm.h"

INCLUDE_ASM(func_00101F20);

s32 CdArchive_RunLoadingScreen(void) {
    u8 unused[0xA0]; /* Retail leaves this part of the loading screen frame unused. */
    s32 black;

    (void)unused;
    black = GsState_FogChannelInline(0.0f);
    GsState_SetFogColor(black, black, black);
    game_dbuff_clear_rgbaq[0] = game_dbuff_context2_clear_rgbaq[0] =
            game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] =
                    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = 0x180000000ULL;
    sceGsSyncPath(0, 0);
    Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
    sceGsSyncPath(0, 0);
    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        GamePad_Update();
        pad_buttons_pressed = ~pad_buttons_held;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        PAD_DEBUG_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_debug_report);
        FlushCache(0);
        Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
        sceGsSyncPath(0, 0);
        McSave_DrawAccessIcon(532, 170, 1);
        CdArchive_UpdateRead();
        if (cd_archive_state.last_completed != 0) {
            break;
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }

        sceGsSyncPath(0, 0);
    }

    return 1;
}

s32 McSave_RunUnformatLoop(void) {
    u8 unused[0xA0]; /* The card loop reserves this space in its frame. */
    /* Sharing the button word across the poll and flush keeps both pad reads in order. */
    u32 buttons;
    s32 frames;

    (void)unused;
    frames = 0;
    McSave_InitWork(0, 0);
    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        GamePad_Update();
        buttons = PAD_REPORT_HELD(pad_report);
        PAD_BUTTONS_HELD_LOW = buttons;
        PAD_DEBUG_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_debug_report);
        FlushCache(0);
        McSave_DrawAccessIcon(0x21C, 0xB2, 1);
        if (McSave_UpdateUnformat() == -1) {
            break;
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }

        sceGsSyncPath(0, 0);
        frames++;
        TextLog_Flush();
        mc_save_work.frame_counter = frames;
        buttons = pad_buttons_held;
        pad_buttons_pressed = ~buttons;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
    }

    return 1;
}
