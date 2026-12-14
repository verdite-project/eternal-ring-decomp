#include "common.h"
#include "game/input.h"
#include "game/ui.h"

s32 func_001765B0(s32 delay) {
    s32 key;
    s32 limit;

    limit = 30;
    key = 0;
    if (pad_buttons_held & 0xCF0) {
        menu_key_repeat_frames++;
    } else {
        menu_key_repeat_frames = 0;
    }

    if (menu_key_repeat_frames > limit) {
        key = pad_buttons_held & 0x80;
        if (pad_buttons_held & 0x20) {
            key = 0x20;
        }

        if (pad_buttons_held & 0x10) {
            key = 0x10;
        }

        if (pad_buttons_held & 0x40) {
            key = 0x40;
        }

        if (pad_buttons_held & 0x800) {
            key = 0x800;
        }

        if (pad_buttons_held & 0x400) {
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
