/* A debug view that pages the display through VRAM: up and down step the frame buffer page. */
#include "common.h"
#include "sdk/libgraph.h"
#include "sdk/stdio.h"
#include "game/core.h"
#include "game/debug.h"
#include "game/display.h"
#include "game/input.h"

static s32 view_page = 0xD2;

void Debug_ViewFramePages(void) {
    u8 unused[0x10060]; /* never read; gives retail its frame size */
    union {
        u32 bits;
        u16 held;
    } buttons;
    u32 released;
    s32 frames;
    u32 fbp0;
    u32 fbp1;
    u64 fbp;

    (void)unused;
    frames = 0;
    fbp0 = (u32)game_dbuff.disp[0].dispfb & 0x1FF;
    fbp1 = (u32)game_dbuff.disp[1].dispfb & 0x1FF;
    sceGsSetDefDBuff(&game_dbuff, 0, 512, 224, 3, 0x30, 1);
    while (1) {
        printf("tbp:%d\n", view_page << 5);
        Display_SwapMainBuffer();
        Pad_Update();
        /* retail calls the pad poll with no prototype in scope (implicit int) */
        CALL_UNPROTOTYPED(s32, GamePad_Update, (void))();
        buttons.held = PAD_REPORT_HELD(pad_report);
        if ((buttons.bits & PAD_UP) && (released & PAD_UP)) {
            view_page -= 8;
            if (view_page < 0) {
                view_page = 0;
            }
        }

        if ((buttons.bits & PAD_DOWN) && (released & PAD_DOWN)) {
            view_page += 8;
        }

        frames++;
        if (buttons.bits & PAD_CIRCLE) {
            break;
        }

        released = ~buttons.bits;
        fbp = (u32)view_page;
        game_dbuff.disp[0].dispfb = (game_dbuff.disp[0].dispfb & ~0x1FF) | (fbp & 0x1FF);
        game_dbuff.disp[1].dispfb = (game_dbuff.disp[1].dispfb & ~0x1FF) | (fbp & 0x1FF);
    }

    if (frames & 1) {
        Display_SwapMainBuffer();
    }

    sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 3, 0x30, 1);
    game_dbuff.disp[0].dispfb = (game_dbuff.disp[0].dispfb & ~0x1FF) | fbp0;
    game_dbuff.disp[1].dispfb = (game_dbuff.disp[1].dispfb & ~0x1FF) | fbp1;
    game_dbuff_context2.disp[0].dispfb = (game_dbuff_context2.disp[0].dispfb & ~0x1FF) | fbp0;
    game_dbuff_context2.disp[1].dispfb = (game_dbuff_context2.disp[1].dispfb & ~0x1FF) | fbp1;
    sceGsSyncPath(0, 0);
    Display_SwapBuffers();
}
