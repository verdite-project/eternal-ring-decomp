#ifndef ER_GAME_DEBUG_H
#define ER_GAME_DEBUG_H

#include "common.h"

/* One corner of a glyph sprite as the GIF packs it: UV, RGBAQ and XYZ2. */
typedef struct {
    s32 tex_u;
    s32 tex_v;
    u8 pad_08[8];
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_2C[4];
} TextLogVertex;

typedef struct {
    TextLogVertex corners[2];
} TextLogGlyph;

/* The GIF packet TextLog_Flush sends: a tag and one sprite per character. */
typedef struct {
    s32 tag[4];
    TextLogGlyph glyphs[37];
} TextLogPacket;

typedef struct {
    TextLogGlyph *packet;
    u8 pad_04[0xC];
    s32 left;
    s32 top;
    s32 width;
    s32 height;
    s32 depth;
    u8 pad_24[0xC];
    s32 red;
    s32 green;
    s32 blue;
    u8 pad_3C[4];
    s32 font_base;
    s32 palette_base;
    s32 font_buffer_width;
    s32 used;
    char text[0x800];
} TextLog;

void TextLog_LoadFont(s32 font_base, s32 palette_base);
void TextLog_SetWindow(s32 window_x, s32 window_y, s32 width, s32 height, s32 offset_x,
        s32 offset_y, s32 screen_width, s32 screen_height, s32 depth);
void TextLog_PutChar(char character, s32 pos_x, s32 pos_y, s32 pos_z);
void TextLog_SendGsRegs(void);
void TextLog_AppendV(char *format, char *args);
void TextLog_Printf(char *format, ...);
void TextLog_Flush(void);
void TextLog_SetColor(s32 *color);
#endif
