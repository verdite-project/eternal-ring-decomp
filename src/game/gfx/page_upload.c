#include "common.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/ui.h"

void Texture_UploadUiPage(s32 image, s32 tex_vram, s32 clut_vram) {
    sceGsLoadImage transfer;
    s32 width_blocks;
    s32 tex_dbp;

    Texture_SendTexFlush();
    if (clut_vram == 0) {
        clut_vram = 0x3C40;
    }

    tex_dbp = tex_vram != 0 ? tex_vram : 0x2640;
    width_blocks = ui_image_headers[image]->width / 64;
    if (ui_image_headers[image]->width & 0x3F) {
        width_blocks++;
    }

    sceGsSetDefLoadImage(&transfer, tex_dbp, width_blocks, 0x13, 0, 0,
            ui_image_headers[image]->width, ui_image_headers[image]->height);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, ui_image_data + ui_image_headers[image]->image_offset);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    sceGsSetDefLoadImage(&transfer, clut_vram, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, ui_image_data + ui_image_headers[image]->clut_offset);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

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
