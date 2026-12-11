/*
 * GsVram_CopyRect (0x116140): near 77 of 82.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
/* GS VRAM rectangle copy (top-left first) and the scroll-up of a VRAM area that uses it. */
#include "common.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

#define GS_REG_BITBLTBUF 0x50
#define GS_REG_TRXPOS 0x51
#define GS_REG_TRXREG 0x52
#define GS_REG_TRXDIR 0x53
#define GS_TRXDIR_LOCAL_TO_LOCAL 2
typedef struct {
    u64 data;
    u64 reg;
} GsAdPair;
typedef union {
    u32 *word;
    GsAdPair *pair;
} GsPacketCursor;
extern u32 D_01ADDD60[];

void GsVram_CopyRect(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height, s32 dbp,
        s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y) {
    u32 *cursor = D_01ADDD60;
    GsAdPair *pairs;
    GsPacketCursor p;

    *cursor++ = 0x8004;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    p.word = cursor;
    pairs = p.pair;
    pairs[0].data = (s64)sbp | ((s64)sbw << 16) | ((s64)spsm << 24) | ((s64)dbp << 32) | ((s64)dbw << 48) | ((s64)dpsm << 56);
    pairs[0].reg = GS_REG_BITBLTBUF;
    pairs++;
    pairs[0].data = (s64)src_x | ((s64)src_y << 16) | ((s64)dst_x << 32) | ((s64)dst_y << 48);
    pairs[0].reg = GS_REG_TRXPOS;
    pairs[1].data = (s64)width | ((s64)height << 32);
    pairs[1].reg = GS_REG_TRXREG;
    pairs[2].data = GS_TRXDIR_LOCAL_TO_LOCAL;
    pairs[2].reg = GS_REG_TRXDIR;
    pairs += 3;
    p.pair = pairs;
    GifDma_SendChainWithTag((u32)D_01ADDD60, (p.word - D_01ADDD60) / 4);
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
