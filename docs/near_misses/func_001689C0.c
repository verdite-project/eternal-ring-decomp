/*
 * func_001689C0 (0x1689C0): exact, blocked by rule.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs func_001689C0.headers.diff and, in its unit, game/gfx.h and sdk/eeregs.h.
 * Exact only with the space test reading the character through the inline helper below
 * (see func_001689C0.md); with a plain `*str == ' '` it is 4 off.
 */
#include "game/gfx.h"
#include "sdk/eeregs.h"

/* the permuter's form; no evidence that retail had such a helper */
static inline char MenuText_PeekCharInline(char *text) {
    return *text;
}

void func_001689C0(s32 pos_x, s32 pos_y, char *str, s32 color, s32 scale) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 frame_u[8] = { 0.0f, 0.125f, 0.25f, 0.375f, 0.5f, 0.625f, 0.75f, 0.875f };
    UiTextColor *rgb;
    s32 advance;
    s32 glyph;

    advance = 16;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[3] = 0x80;
    rgb = &ui_text_colors[color];
    rgba[0] = rgb->r * scale / 256;
    rgba[1] = rgb->g * scale / 256;
    rgba[2] = rgb->b * scale / 256;
    func_00166410(9, 0, 0);
    while (*str != '\0') {
        if (MenuText_PeekCharInline(str) == ' ') {
            str++;
            pos_x += advance;
            continue;
        }
        if (*str == '~') {
            advance = 13;
            str++;
            continue;
        }
        for (glyph = 0; glyph < 64; glyph++) {
            if (*str == ui_glyph_chars[glyph]) {
                break;
            }
        }
        tex_uv[0] = frame_u[glyph % 8];
        tex_uv[1] = frame_u[glyph / 8];
        tex_uv[2] = tex_uv[0] + 0.1249f;
        tex_uv[3] = tex_uv[1] + 0.1249f;
        CALL_UNPROTOTYPED(s32, Texture_SendTexFlush, (void))();
        pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 16) * 16;
        pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
        func_00178700(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
        str++;
        pos_x += advance;
    }
    GS_WAIT_TRANSFER_IDLE();
}
