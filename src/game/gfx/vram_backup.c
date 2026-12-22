#include "common.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

#define VRAM_PAGE_PRIMARY_ADDR 0x2640
#define VRAM_PAGE_SECONDARY_ADDR 0x3C40
#define VRAM_PAGE_BUF_WIDTH 4
#define VRAM_PAGE_WIDTH 256
#define VRAM_PAGE_PRIMARY_HEIGHT 128
#define VRAM_PAGE_SECONDARY_HEIGHT 64
#define VRAM_PSMCT32 0

void Vram_SaveTexturePages(void) {
    sceGsStoreImage transfer;

    sceGsSetDefStoreImage(&transfer, VRAM_PAGE_PRIMARY_ADDR, VRAM_PAGE_BUF_WIDTH, VRAM_PSMCT32, 0,
            0, VRAM_PAGE_WIDTH, VRAM_PAGE_PRIMARY_HEIGHT);
    FlushCache(0);
    sceGsExecStoreImage(&transfer, gfx_work_buffer);
    GS_WAIT_TRANSFER_IDLE();
    sceGsSetDefStoreImage(&transfer, VRAM_PAGE_SECONDARY_ADDR, VRAM_PAGE_BUF_WIDTH, VRAM_PSMCT32, 0,
            0, VRAM_PAGE_WIDTH, VRAM_PAGE_SECONDARY_HEIGHT);
    FlushCache(0);
    sceGsExecStoreImage(&transfer, model_lit_colors);
    GS_WAIT_TRANSFER_IDLE();
}

void Vram_RestoreTexturePages(void) {
    sceGsLoadImage transfer;

    sceGsSetDefLoadImage(&transfer, VRAM_PAGE_PRIMARY_ADDR, VRAM_PAGE_BUF_WIDTH, VRAM_PSMCT32, 0, 0,
            VRAM_PAGE_WIDTH, VRAM_PAGE_PRIMARY_HEIGHT);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, gfx_work_buffer);
    GS_WAIT_TRANSFER_IDLE();
    sceGsSetDefLoadImage(&transfer, VRAM_PAGE_SECONDARY_ADDR, VRAM_PAGE_BUF_WIDTH, VRAM_PSMCT32, 0,
            0, VRAM_PAGE_WIDTH, VRAM_PAGE_SECONDARY_HEIGHT);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, model_lit_colors);
    GS_WAIT_TRANSFER_IDLE();
}
