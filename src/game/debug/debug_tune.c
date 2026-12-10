#include "common.h"
#include "game/core.h"
#include "game/debug.h"
#include "game/entity.h"
#include "game/input.h"

void DebugTune_EditS16(DebugTuneS16 *entries, s32 count, char *format, s32 wrap) {
    static s32 cursor = 0;
    static s32 visible = 1;
    static u32 last_frame = -1;
    DebugTuneS16 *entry;
    s32 i;

    (void)format;
    if (last_frame == game_frame_counter) {
        return;
    }

    last_frame = game_frame_counter;
    if (pad_buttons_held & pad_buttons_pressed & 1) {
        visible = visible == 0;
    }

    if (visible == 0) {
        return;
    }

    while (debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &cursor,
                   1, 0, count - 1, 1) != 0 &&
            entries[cursor].value == NULL) {
    }

    entry = &entries[cursor];
    entity_w46_h_step_s16_range(pad_debug_buttons_held, 0x20, 0x80, entry->value, entry->step,
            entry->min_val, entry->max_val, wrap);
    /* the list print of the debug build is compiled out; retail keeps its empty loop */
    for (i = 0; i < count; i++) {
    }
}

void DebugTune_EditS32(DebugTuneS32 *entries, s32 count, char *format, s32 wrap) {
    static s32 cursor = 0;
    static s32 visible = 1;
    static u32 last_frame = -1;
    DebugTuneS32 *entry;
    s32 i;

    (void)format;
    if (last_frame == game_frame_counter) {
        return;
    }

    last_frame = game_frame_counter;
    if (pad_buttons_held & pad_buttons_pressed & 1) {
        visible = visible == 0;
    }

    if (visible == 0) {
        return;
    }

    while (debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &cursor,
                   1, 0, count - 1, 1) != 0 &&
            entries[cursor].value == NULL) {
    }

    entry = &entries[cursor];
    debug_adjust_s32(pad_debug_buttons_held, 0x20, 0x80, entry->value, entry->step, entry->min_val,
            entry->max_val, wrap);
    /* the list print of the debug build is compiled out; retail keeps its empty loop */
    for (i = 0; i < count; i++) {
    }
}

void DebugTune_EditF32(DebugTuneF32 *entries, s32 count, char *format, s32 wrap) {
    static s32 cursor = 0;
    static s32 visible = 1;
    static u32 last_frame = -1;
    DebugTuneF32 *entry;
    s32 i;

    (void)format;
    if (last_frame == game_frame_counter) {
        return;
    }

    last_frame = game_frame_counter;
    if (pad_buttons_held & pad_buttons_pressed & 1) {
        visible = visible == 0;
    }

    if (visible == 0) {
        return;
    }

    while (debug_adjust_s32(pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &cursor,
                   1, 0, count - 1, 1) != 0 &&
            entries[cursor].value == NULL) {
    }

    entry = &entries[cursor];
    debug_adjust_f32(pad_debug_buttons_held, 0x20, 0x80, entry->value, entry->step, wrap,
            entry->min_val, entry->max_val);
    /* the list print of the debug build is compiled out; retail keeps its empty loop */
    for (i = 0; i < count; i++) {
    }
}
