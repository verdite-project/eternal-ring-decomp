/* GS movie field display switch, framebuffer clear, and shared movie playback state flags. */
#include "gfx/movie.h"
#include "gfx/gs.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

volatile s32 movie_pictures_enabled = 0;
volatile s32 movie_picture_vblanks = 0;
volatile s32 movie_picture_shown = 0;
volatile s32 movie_start_field = 0;
volatile s32 movie_path3_busy = 0;
static u32 movie_clear_packet[0x70];

void MovieDisplay_BuildFieldPackets(
        MovieDisplay *display, u8 *packet_start, const u8 *picture, s32 field) {
    s32 screen_rect[4];
    s32 texture_rect[4];
    s32 macroblock_columns;
    s32 macroblock_rows;
    s32 field_height;
    s32 buffer_width;
    s32 field_rows;
    s32 stride;
    s32 texture_base;
    s32 packet;
    s32 x;
    s32 y;

    packet = ((uptr)packet_start & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS;
    macroblock_columns = display->picture_width >> 4;
    macroblock_rows = display->picture_height >> 4;
    field_height = display->height / 2;
    field_rows = (field_height + 31) / 32;
    buffer_width = (display->width + 63) / 64;
    stride = buffer_width * 64;
    texture_base = field_rows * stride;
    if (field == 0) {
        screen_rect[0] = display->screen_x * 16;
        screen_rect[1] = (display->screen_y + field_rows * 32) * 16;
        screen_rect[2] = display->width * 16;
        screen_rect[3] = field_height * 16;
        texture_rect[0] = 8;
        texture_rect[1] = 0x18;
        texture_rect[2] = display->picture_width * 16;
        texture_rect[3] = display->picture_height * 16;
        packet = GsPacket_AddDmaTag(packet, 0, 0, 0, 1, 0, 3);
        packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 0, 2);
        packet = GsPacket_AddBitbltbuf(packet, texture_base, buffer_width, 0);
        packet = GsPacket_AddTrxreg(packet, 16, 16);
        for (x = 0; x < macroblock_columns; x++) {
            for (y = 0; y < macroblock_rows; y++) {
                packet = GsPacket_AddDmaTag(packet, 0, 0, 0, 1, 0, 4);
                packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 0, 2);
                packet = GsPacket_AddTrxpos(packet, 0, x * 16, y * 16);
                packet = GsPacket_AddTrxdir(packet, 0);
                packet = GsPacket_AddGifTag(packet, 0, 0, 2, 0, 0, 0, 0x40);
                packet = GsPacket_AddDmaTag(
                        packet, 0, (uptr)picture & EE_PHYSICAL_ADDRESS_MASK, 0, 3, 0, 0x40);
                picture += 16 * 16 * sizeof(u32);
            }
        }
    } else {
        screen_rect[0] = display->screen_x * 16;
        screen_rect[1] = display->screen_y * 16;
        screen_rect[2] = display->width * 16;
        screen_rect[3] = field_height * 16;
        texture_rect[0] = 8;
        texture_rect[1] = 8;
        texture_rect[2] = display->picture_width * 16;
        texture_rect[3] = display->picture_height * 16;
    }

    packet = GsPacket_AddDmaTag(packet, 0, 0, 0, 7, 0, 9);
    packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 1, 8);
    packet = GsPacket_AddTexflush(packet);
    packet = GsPacket_AddTex0(packet, texture_base, buffer_width, 0, 10, 10, 0, 1, 0, 0, 0, 0, 0);
    packet = GsPacket_AddTex1(packet, 0, 0, 1, 1, 0, 0, 0);
    GsPacket_AddTexturedSprite(packet, screen_rect, texture_rect);
}

void MovieDisplay_ShowField(MovieDisplay *display, s32 second) {
    s32 frame_base;

    if (second) {
        frame_base = display->frame_base[1];
    } else {
        frame_base = display->frame_base[0];
    }

    display->dispfb_lo = (display->dispfb_lo & ~0x1FF) | (frame_base & 0x1FF);
    sceGsPutDispEnv((sceGsDispEnv *)display);
}

void MovieDisplay_Clear(MovieDisplay *display, u32 color) {
    s32 rect[4];
    s32 packet_start = (u32)movie_clear_packet & EE_PHYSICAL_ADDRESS_MASK;
    s32 packet;

    rect[0] = 0;
    rect[1] = 0;
    rect[2] = display->width << 4;
    rect[3] = (((display->height + 15) / 16) * 16 * 2) << 4;
    packet = GsPacket_AddGifTag(packet_start | EE_UNCACHED_ALIAS, 0xE, 1, 0, 0, 0, 1, 6);
    packet = GS_PACKET_ADD_SCISSOR_32(packet, 0, display->width, 0, display->height << 1);
    packet = GsPacket_AddColorSprite(packet, rect, color);
    GS_PACKET_ADD_SCISSOR_32(packet, 0, display->width - 1, 0, display->height - 1);
    *D2_MADR = packet_start;
    *D2_QWC = 7;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY;
    sceGsSyncPath(0, 0);
}
