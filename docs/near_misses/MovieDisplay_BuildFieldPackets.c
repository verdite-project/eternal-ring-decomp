/*
 * MovieDisplay_BuildFieldPackets (0x1C6160): near 16 of 229, registers only.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void MovieDisplay_BuildFieldPackets(
        MovieDisplay *display, u32 packet_start, u32 picture, s32 field) {
    s32 screen_rect[4];
    s32 texture_rect[4];
    s32 mb_width = display->picture_width >> 4;
    s32 mb_height = display->picture_height >> 4;
    s32 field_height = display->height / 2;
    s32 buffer_width = (display->width + 63) / 64;
    s32 stride = (display->width + 63) / 64 * 64;
    s32 texture_base = (field_height + 31) / 32 * stride;
    s32 packet = (packet_start & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS;
    s32 x;
    s32 y;

    if (field == 0) {
        screen_rect[0] = display->screen_x * 16;
        screen_rect[1] = (display->screen_y + ROUND_UP(field_height, 32)) * 16;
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
        for (x = 0; x < mb_width; x++) {
            for (y = 0; y < mb_height; y++) {
                packet = GsPacket_AddDmaTag(packet, 0, 0, 0, 1, 0, 4);
                packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 0, 2);
                packet = GsPacket_AddTrxpos(packet, 0, x * 16, y * 16);
                packet = GsPacket_AddTrxdir(packet, 0);
                packet = GsPacket_AddGifTag(packet, 0, 0, 2, 0, 0, 0, 0x40);
                packet = GsPacket_AddDmaTag(
                        packet, 0, picture & EE_PHYSICAL_ADDRESS_MASK, 0, 3, 0, 0x40);
                picture += 0x400;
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
