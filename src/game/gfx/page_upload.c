#include "common.h"
#include "include_asm.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

INCLUDE_ASM(func_00166410);

void Texture_UploadStagePage(s32 unused, s32 page) {
    sceGsLoadImage transfer;
    s32 tex_vram = 0x2640;
    s32 clut_vram = 0x3C40;

    (void)unused; /* callers pass it; this upload ignores it */
    Texture_SendTexFlush();
    sceGsSetDefLoadImage(&transfer, tex_vram, 4, 0x13, 0, 0, 256, 256);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, &stage_asset_buf_a[page * 65536 + 2048]);
    GS_WAIT_TRANSFER_IDLE();
    sceGsSetDefLoadImage(&transfer, clut_vram, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, &stage_asset_buf_a[page * 1024]);
    GS_WAIT_TRANSFER_IDLE();
}
