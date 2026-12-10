#ifndef ER_GAME_DEBUG_H
#define ER_GAME_DEBUG_H

#include "common.h"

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
