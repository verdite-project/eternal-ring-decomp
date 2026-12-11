#include "common.h"
#include "include_asm.h"
#include "game/debug.h"
#include "game/gfx.h"
#include "game/input.h"

INCLUDE_ASM(func_001C8EE0);

/* The light matrix debug page: the pad arrows move the 4x4 cursor mask (with wrap), held L/R
   step every selected element of the light matrix by 0.001. */
void DebugPage_TuneLightMatrix(void) {
    s8 row[4];
    s32 i;
    s32 j;
    s8 first;

    /* the matrix print of the debug build is compiled out; retail keeps its empty loops */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
        }
    }

    if ((pad_debug_buttons_held & 0x10) && (pad_debug_buttons_pressed & 0x10)) {
        for (i = 0; i < 4; i++) {
            row[i] = debug_tune_mask[0][i];
        }

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i + 1][j];
            }
        }

        for (i = 0; i < 4; i++) {
            debug_tune_mask[3][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x40) && (pad_debug_buttons_pressed & 0x40)) {
        for (i = 0; i < 4; i++) {
            row[i] = debug_tune_mask[3][i];
        }

        for (i = 3; i > 0; i--) {
            for (j = 0; j < 4; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i - 1][j];
            }
        }

        for (i = 0; i < 4; i++) {
            debug_tune_mask[0][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x20) && (pad_debug_buttons_pressed & 0x20)) {
        for (i = 0; i < 4; i++) {
            first = debug_tune_mask[i][3];
            for (j = 3; j > 0; j--) {
                debug_tune_mask[i][j] = debug_tune_mask[i][j - 1];
            }

            debug_tune_mask[i][0] = first;
        }
    }

    if ((pad_debug_buttons_held & 0x80) && (pad_debug_buttons_pressed & 0x80)) {
        for (i = 0; i < 4; i++) {
            first = debug_tune_mask[i][0];
            for (j = 0; j < 3; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i][j + 1];
            }

            debug_tune_mask[i][3] = first;
        }
    }

    if (pad_debug_buttons_held & 0x1000) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (debug_tune_mask[i][j] != 0) {
                    D_001F5880.m[i][j] += 0.001f;
                }
            }
        }
    }

    if (pad_debug_buttons_held & 0x4000) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (debug_tune_mask[i][j] != 0) {
                    D_001F5880.m[i][j] -= 0.001f;
                }
            }
        }
    }
}

INCLUDE_ASM(func_001C9680);
