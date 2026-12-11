/* Main-screen GS draw environment switching. */
#include "gfx/draw_env.h"
#include "gfx/packet.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

void DrawEnv_PutOffscreen(void) {
    GsDrawPacket packet;

    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 0, 0);
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 64, 0);
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 0, 64);
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 64, 64);
    packet.tag[0] = 0x8008;
    packet.tag[1] = 0x10000000;
    packet.tag[2] = 0xE;
    packet.tag[3] = 0;
    sceGsSetDefDrawEnv(&packet.env, 0xA, 0x100, 0x80, 0, 0);
    packet.env.scissor = 0x7E000100FE0001;
    packet.env.frame = 0xA0401C2;
    FlushCache(0);
    sceGsPutDrawEnv(&packet);
}

void DrawEnv_PutScreen(void) {
    GsDrawPacket packet;

    packet.tag[0] = 0x8008;
    packet.tag[1] = 0x10000000;
    packet.tag[2] = 0xE;
    packet.tag[3] = 0;
    packet.env = *(context1_buffer_half != 0 ? &game_dbuff.draw0 : &game_dbuff.draw1);
    FlushCache(0);
    sceGsPutDrawEnv(&packet);
}
