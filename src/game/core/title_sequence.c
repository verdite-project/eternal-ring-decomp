#include "common.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/save.h"
#include "game/ui.h"
#include "include_asm.h"

INCLUDE_ASM(func_00101F20);
INCLUDE_ASM(func_00103160);
/* retail calls it with no prototype in scope (implicit int) */
extern s32 TextLog_Flush(void);

s32 McSave_RunUnformatLoop(void) {
    u8 unused[0xA0]; /* never used; retail's frame has room for it */
    s32 frames;

    (void)unused;
    frames = 0;
    McSave_InitWork(0, 0);
    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        GamePad_Update();
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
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
        pad_buttons_pressed = ~pad_buttons_held;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
    }

    return 1;
}
