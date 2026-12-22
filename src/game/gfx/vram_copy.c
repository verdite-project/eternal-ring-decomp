#include "common.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

void GsVram_CopyRectReverse(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
        s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y) {
    GsAdCursor p;

    p.word = gs_reverse_copy_packet;
    *p.word++ = 0x8004;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair[0].data = (s64)sbp | ((s64)sbw << 16) | ((s64)spsm << 24) | ((s64)dbp << 32) |
                     ((s64)dbw << 48) | ((s64)dpsm << 56);
    p.pair[0].reg = GS_REG_BITBLTBUF;
    /* Both cursor steps use explicit sums to retain the separate transfer block. */
    p.pair = p.pair + 1;
    p.pair[0].data = (s64)src_x | ((s64)src_y << 16) | ((s64)dst_x << 32) | ((s64)dst_y << 48) |
                     ((s64)3 << 59);
    p.pair[0].reg = GS_REG_TRXPOS;
    p.pair[1].data = (s64)width | ((s64)height << 32);
    p.pair[1].reg = GS_REG_TRXREG;
    p.pair[2].data = 2;
    p.pair[2].reg = GS_REG_TRXDIR;
    p.pair = p.pair + 3;
    GifDma_SendChainWithTag((uptr)gs_reverse_copy_packet, (p.word - gs_reverse_copy_packet) / 4);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void GsVram_ShiftDown(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_y) {
    sceGsLoadImage load_img;
    sceGsStoreImage store_img;
    s32 buf_w;
    s32 copy_h;

    buf_w = width / 64;
    copy_h = height - shift_y;
    sceGsSetDefStoreImage(&store_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, (s16)copy_h,
            (s16)width, (s16)shift_y);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, EE_SPR);
    GsVram_CopyRectReverse(
            vram_bp, buf_w, psm, 0, 0, width, copy_h, vram_bp, buf_w, psm, 0, shift_y);
    sceGsSetDefLoadImage(
            &load_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, 0, (s16)width, (s16)shift_y);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, EE_SPR);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void GsVram_ShiftLeft(s32 vram_bp, s32 width, s32 height, s32 psm, s32 shift_x) {
    sceGsLoadImage load_img;
    sceGsStoreImage store_img;
    s32 buf_w;
    s32 copy_w;

    buf_w = width / 64;
    sceGsSetDefStoreImage(
            &store_img, (s16)vram_bp, (s16)buf_w, (s16)psm, 0, 0, (s16)shift_x, (s16)height);
    copy_w = width - shift_x;
    FlushCache(0);
    sceGsExecStoreImage(&store_img, EE_SPR);
    GsVram_CopyRectReverse(
            vram_bp, buf_w, psm, shift_x, 0, copy_w, height, vram_bp, buf_w, psm, 0, 0);
    sceGsSetDefLoadImage(&load_img, (s16)vram_bp, (s16)buf_w, (s16)psm, (s16)copy_w, 0,
            (s16)shift_x, (s16)height);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, EE_SPR);
}

void GsVram_CopyRect(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height,
        s32 dbp, s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y) {
    GsAdCursor p;

    p.word = gs_copy_packet;
    *p.word++ = 0x8004;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair[0].data = (s64)sbp | ((s64)sbw << 16) | ((s64)spsm << 24) | ((s64)dbp << 32) |
                     ((s64)dbw << 48) | ((s64)dpsm << 56);
    p.pair[0].reg = GS_REG_BITBLTBUF;
    /* Both cursor steps use explicit sums to retain the separate transfer block. */
    p.pair = p.pair + 1;
    p.pair[0].data = (s64)src_x | ((s64)src_y << 16) | ((s64)dst_x << 32) | ((s64)dst_y << 48);
    p.pair[0].reg = GS_REG_TRXPOS;
    p.pair[1].data = (s64)width | ((s64)height << 32);
    p.pair[1].reg = GS_REG_TRXREG;
    p.pair[2].data = 2;
    p.pair[2].reg = GS_REG_TRXDIR;
    p.pair = p.pair + 3;
    GifDma_SendChainWithTag((uptr)gs_copy_packet, (p.word - gs_copy_packet) / 4);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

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
