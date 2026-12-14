/* Display setup at boot: the two GS double buffers, the view-screen matrices, the VU1 programs. */
#include "common.h"
#include "gs_reg.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"
#include "game/display.h"
#include "game/gfx.h"
#include "game/math.h"

void Display_Init(void) {
    /* through a pointer: retail sets the bit with a word access, not a doubleword one */
    sceGsPrim *prim;

    sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 3, 0x30, 1);
    sceVu0ViewScreenMatrix(
            D_001FF100[0], 512.0f, 1.0f, 0.5f, 2048.0f, 2048.0f, 0.0f, 16777215.0f, 1.0f, 65536.0f);
    sceVu0ViewScreenMatrix(D_001FF140[0], 512.0f, 0.04f, 0.02f, 2048.0f, 2048.0f, 0.0f, 16777215.0f,
            1.0f, 65536.0f);
    sceVu0CopyMatrix(D_001FF180, identity_matrix);
    sceVu0CopyMatrix(D_001FF1C0, identity_matrix);
    context1_buffer_half = 0;
    gif_packet_index = 0;
    Vu1_UploadMicroprograms();
    game_dbuff.clear0.rgbaq = 0x100000000;
    game_dbuff.clear1.rgbaq = 0x100000000;
    sceGsSetDefDBuff(&game_dbuff_context2, 0, 640, 224, 3, 0x30, 1);
    game_dbuff_context2.draw0.frame_addr = GS_REG_FRAME_2;
    game_dbuff_context2.draw0.zbuf_addr = GS_REG_ZBUF_2;
    game_dbuff_context2.draw0.xyoffset_addr = GS_REG_XYOFFSET_2;
    game_dbuff_context2.draw1.frame_addr = GS_REG_FRAME_2;
    game_dbuff_context2.draw0.scissor_addr = GS_REG_SCISSOR_2;
    game_dbuff_context2.draw0.test_addr = GS_REG_TEST_2;
    game_dbuff_context2.clear0.test_1_addr = GS_REG_TEST_2;
    prim = &game_dbuff_context2.clear0.prim;
    prim->CTXT = 1;
    game_dbuff_context2.clear0.rgbaq = 0x100000000;
    game_dbuff_context2.clear0.test_1r_addr = GS_REG_TEST_2;
    game_dbuff_context2.draw1.zbuf_addr = GS_REG_ZBUF_2;
    game_dbuff_context2.draw1.xyoffset_addr = GS_REG_XYOFFSET_2;
    game_dbuff_context2.draw1.scissor_addr = GS_REG_SCISSOR_2;
    game_dbuff_context2.draw1.test_addr = GS_REG_TEST_2;
    game_dbuff_context2.clear1.test_1_addr = GS_REG_TEST_2;
    prim = &game_dbuff_context2.clear1.prim;
    prim->CTXT = 1;
    game_dbuff_context2.clear1.test_1r_addr = GS_REG_TEST_2;
    game_dbuff_context2.clear1.rgbaq = 0x100000000;
    context2_buffer_half = 0;
}
