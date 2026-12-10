/* Scene brightness: the colour matrix diagonal and the GS clear colour for a brightness mode. */
#include "common.h"
#include "game/gfx.h"

/* Mode 0: full colour on a white clear; 1 and 5: full colour; 2-4: dimmed to 0.5, 0.48 and 0.35.
   Any other mode clears to black and copies the rows unset (retail does the same). */
void Light_SetBrightnessMode(s32 mode) {
    f32 color[4];
    ColorRow rows[3];
    f32 scale;
    f32 offset;
    u64 rgba;
    u64 *clear_rgbaq;

    /* Retail also sets the w of a fourth row, past the array, in spare frame bytes. */
    *(rows[2].v + 7) = 1.0f;
    rows[2].v[3] = 1.0f;
    rows[1].v[3] = 1.0f;
    rows[0].v[3] = 1.0f;
    switch (mode) {
    case 0:
        scale = 1.0f;
        offset = 255.0f;
        goto common;
    case 2:
        scale = 0.5f;
        offset = 0.0f;
        goto common;
    case 3:
        scale = 0.48f;
        offset = 0.0f;
        goto common;
    case 4:
        scale = 0.35f;
        offset = 0.0f;
        goto common;
    case 1:
    case 5:
        scale = 1.0f;
        offset = 0.0f;
common:
        color[2] = offset;
        color[1] = offset;
        rows[0].v[2] = scale;
        rows[0].v[1] = scale;
        rows[0].v[0] = scale;
        rows[1].v[2] = scale;
        rows[1].v[1] = scale;
        rows[1].v[0] = scale;
        rows[2].v[2] = scale;
        rows[2].v[1] = scale;
        rows[2].v[0] = scale;
        color[0] = offset;
        break;
    default:
        scale = 0.0f;
        color[2] = scale;
        color[1] = scale;
        color[0] = scale;
        break;
    }

    clear_rgbaq = game_dbuff_clear_rgbaq;
    rgba = (u64)color[0] | (u64)color[1] << 8 | (u64)color[2] << 16 | 0x80000000 | 0x100000000;
    clear_rgbaq[0] = rgba;
    clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = rgba;
    game_dbuff_context2_clear_rgbaq[0] = rgba;
    entity_color_matrix.row[0] = rows[0];
    entity_color_matrix.row[1] = rows[1];
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = rgba;
    entity_color_matrix.row[2] = rows[2];
}
