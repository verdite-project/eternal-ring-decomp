#ifndef ER_GAME_DEBUG_H
#define ER_GAME_DEBUG_H

#include "common.h"

/* One line of a debug value editor (DebugTune_EditS16, DebugTune_EditS32, DebugTune_EditF32):
   its label, the value it edits (NULL lines are skipped), the step and the range. */
typedef struct DebugTuneS16 {
    char *label;
    s16 *value;
    s16 step;
    s16 min_val;
    s16 max_val;
    u8 pad_0E[2];
} DebugTuneS16;

typedef struct DebugTuneS32 {
    char *label;
    s32 *value;
    s32 step;
    s32 min_val;
    s32 max_val;
} DebugTuneS32;

typedef struct DebugTuneF32 {
    char *label;
    f32 *value;
    f32 step;
    f32 min_val;
    f32 max_val;
} DebugTuneF32;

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

/* The cursor mask of the debug tune pages (the light matrix page and the fog page): nonzero
   marks a selected element of the 4x4 grid the page edits. */
extern s32 D_001F666C[];
extern s32 debug_tuning_page;
extern s8 debug_tune_mask[4][4];

void DebugPage_RunMode(s32 mode);
void DebugPage_TuneLightMatrix(void);
void DebugPage_TuneFog(void);
void Debug_ViewFramePages(void);
void DebugTune_EditS16(DebugTuneS16 *entries, s32 count, char *format, s32 wrap);
void DebugTune_EditS32(DebugTuneS32 *entries, s32 count, char *format, s32 wrap);
void DebugTune_EditF32(DebugTuneF32 *entries, s32 count, char *format, s32 wrap);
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
