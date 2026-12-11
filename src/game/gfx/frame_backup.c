#include "common.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

void Vram_BackupFrame(void) {
    s32 row;
    s32 col;

    sceGsSyncPath(0, 0);
    if (context1_buffer_half != 0) {
        for (row = 0; row < 10; row++) {
            for (col = 0; col < 7; col++) {
                CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
                        (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(0x8C0, 10, 0,
                        row * 64, col * 32, 64, 32, 0x1180, 10, 0, row * 64, col * 32);
            }
        }
    } else {
        for (row = 0; row < 10; row++) {
            for (col = 0; col < 7; col++) {
                CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
                        (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
                        0, 10, 0, row * 64, col * 32, 64, 32, 0x1180, 10, 0, row * 64, col * 32);
            }
        }
    }

    sceGsSyncPath(0, 0);
}

void Vram_RestoreFrame(void) {
    s32 row;
    s32 col;

    sceGsSyncPath(0, 0);
    if (context1_buffer_half != 0) {
        for (row = 0; row < 10; row++) {
            for (col = 0; col < 7; col++) {
                CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
                        (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(0x1180, 10, 0,
                        row * 64, col * 32, 64, 32, 0x8C0, 10, 0, row * 64, col * 32);
            }
        }
    } else {
        for (row = 0; row < 10; row++) {
            for (col = 0; col < 7; col++) {
                CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
                        (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
                        0x1180, 10, 0, row * 64, col * 32, 64, 32, 0, 10, 0, row * 64, col * 32);
            }
        }
    }

    sceGsSyncPath(0, 0);
}
