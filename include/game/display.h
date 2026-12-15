/* The game's two GS double buffers, which the display code swaps each frame. */
#ifndef ER_GAME_DISPLAY_H
#define ER_GAME_DISPLAY_H

#include "common.h"
#include "sdk/libgraph.h"

typedef struct {
    u32 tag[4];
    sceGsDrawEnv env;
} GsDrawPacket;

typedef struct {
    s64 pmode;
    s64 smode2;
    s32 dispfb_lo;
    s32 dispfb_hi;
    s64 display;
    s64 bgcolor;
    s32 frame_base[2];
    s32 screen_x;
    s32 screen_y;
    s32 width;
    s32 height;
    s32 picture_width;
    s32 picture_height;
} MovieDisplay;

/* context 1 and context 2 (sceGsDBuff in sdk/libgraph.h) */
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern MovieDisplay movie_display;

void MovieDisplay_Init(MovieDisplay *display, s32 screen_x, s32 screen_y, s32 width, s32 height,
        s32 picture_width, s32 picture_height);
void MovieDisplay_Delete(MovieDisplay *display);
void MovieDisplay_BuildFieldPackets(
        MovieDisplay *display, u8 *packet_start, const u8 *picture, s32 field);
void MovieDisplay_ShowField(MovieDisplay *display, s32 second);
void MovieDisplay_Clear(MovieDisplay *display, u32 color);
#endif
