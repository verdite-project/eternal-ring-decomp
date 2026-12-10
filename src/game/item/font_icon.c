#include "common.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"
#include "game/item.h"

void IconImage_Upload(s32 icon_id, s32 mode) {
    sceGsLoadImage transfer;
    s32 index;

    (void)mode; /* callers pass it; this upload ignores it */
    if (icon_id == 0x7F) {
        icon_id = 0;
    }

    index = icon_id;
    sceGsSetDefLoadImage(&transfer, 0x3B00, 0, 0x13, 0, 0, 32, 32);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, icon_images[index].pixels);
    GS_WAIT_TRANSFER_IDLE();
    sceGsSetDefLoadImage(&transfer, 0x3FF4, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, icon_images[index].clut);
    GS_WAIT_TRANSFER_IDLE();
}
