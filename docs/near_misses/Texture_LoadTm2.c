/*
 * Texture_LoadTm2 (0x111780): near 4 of 142.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/gfx.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libdma.h"
#include "sdk/libgraph.h"

void Texture_LoadTm2(TextureHeader *header) {
    sceGsLoadImage load_img;
    s32 psm;

    sceDmaGetChan(2);
    sceGsSetDefLoadImage(&load_img, header->tex0.tbp0, header->tex0.tbw, header->tex0.psm, 0, 0,
            1 << header->tex0.tw, 1 << header->tex0.th);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, header->image);
    GS_WAIT_TRANSFER_IDLE();
    psm = header->tex0.psm;
    if (psm == 0x13) {
        sceGsSetDefLoadImage(&load_img, header->tex0.cbp, 1, header->tex0.cpsm, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, header->image + header->image_size);
        GS_WAIT_TRANSFER_IDLE();
    } else if (psm == 0x14) {
        sceGsSetDefLoadImage(&load_img, header->tex0.cbp, 1, header->tex0.cpsm, 0, 0, 8, 2);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, header->image + header->image_size);
        GS_WAIT_TRANSFER_IDLE();
    }
}
