#include "common.h"
#include "game/gfx.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libdma.h"
#include "sdk/libgraph.h"

void Texture_LoadTm2(TextureHeader *header) {
    sceGsLoadImage load_img;
    s32 psm;
    s32 width_shift;
    s32 height_shift;

    sceDmaGetChan(2);
    width_shift = header->tex0.tw;
    height_shift = header->tex0.th;
    sceGsSetDefLoadImage(&load_img, header->tex0.tbp0, header->tex0.tbw, header->tex0.psm, 0, 0,
            1 << width_shift, 1 << height_shift);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, header->image);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    psm = header->tex0.psm;
    if (psm == 0x13) {
        sceGsSetDefLoadImage(&load_img, header->tex0.cbp, 1, header->tex0.cpsm, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, header->image + header->image_size);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    } else if (psm == 0x14) {
        sceGsSetDefLoadImage(&load_img, header->tex0.cbp, 1, header->tex0.cpsm, 0, 0, 8, 2);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, header->image + header->image_size);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
