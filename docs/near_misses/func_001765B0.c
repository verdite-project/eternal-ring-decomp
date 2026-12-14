/*
 * func_001765B0 (0x1765B0): near 33, register allocation only.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/input.h"
#include "game/ui.h"

s32 func_001765B0(s32 delay) {
    s32 held;
    s32 key;
    s32 limit;

    limit = 30;
    held = pad_buttons_held;
    key = 0;
    if (held & 0xCF0) {
        menu_key_repeat_frames++;
    } else {
        menu_key_repeat_frames = 0;
    }

    if (menu_key_repeat_frames > limit) {
        key = held & 0x80;

        if (held & 0x20) {
            key = 0x20;
        }

        if (held & 0x10) {
            key = 0x10;
        }

        if (held & 0x40) {
            key = 0x40;
        }

        if (held & 0x800) {
            key = 0x800;
        }

        if (held & 0x400) {
            key = 0x400;
        }

        if (key != 0) {
            menu_key_repeat_frames = limit - delay;
        }
    }

    if (pad_buttons_held & 0x80) {
        if (pad_buttons_pressed & 0x80) {
            key = 0x80;
        }
    }

    if (pad_buttons_held & 0x20) {
        if (pad_buttons_pressed & 0x20) {
            key = 0x20;
        }
    }

    if (pad_buttons_held & 0x10) {
        if (pad_buttons_pressed & 0x10) {
            key = 0x10;
        }
    }

    if (pad_buttons_held & 0x40) {
        if (pad_buttons_pressed & 0x40) {
            key = 0x40;
        }
    }

    if (pad_buttons_held & 0x800) {
        if (pad_buttons_pressed & 0x800) {
            key = 0x800;
        }
    }

    if (pad_buttons_held & 0x400) {
        if (pad_buttons_pressed & 0x400) {
            key = 0x400;
        }
    }

    return key;
}
