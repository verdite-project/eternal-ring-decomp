/* GS VRAM rectangle copy (top-left first) and the scroll-up of a VRAM area that uses it. */
#include "common.h"
#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

INCLUDE_ASM(GsVram_CopyRect);

void GsVram_ShiftUp(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y) {
    sceGsLoadImage load_img;
    sceGsStoreImage store_img;
    s32 buf_w;
    s32 copy_h;

    buf_w = width / 64;
    sceGsSetDefStoreImage(
            &store_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, 0, (s16)width, (s16)shift_y);
    copy_h = height - shift_y;
    FlushCache(0);
    sceGsExecStoreImage(&store_img, EE_SPR);
    GsVram_CopyRect(vram_bp, buf_w, psm, 0, shift_y, width, copy_h, vram_bp, buf_w, psm, 0, 0);
    sceGsSetDefLoadImage(&load_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, (s16)copy_h, (s16)width,
            (s16)shift_y);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, EE_SPR);
}
