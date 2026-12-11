/*
 * GsVram_CopyRectReverse (0x115CE8): near 76 of 86.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * In this draft the function is still called func_00115CE8.
 */
/* GS local-to-local VRAM rectangle copy, transmitted from the lower right corner. */
#include "common.h"
#include "gs_regs.h"
#include "sdk/eeregs.h"
#include "game/core.h"
#include "game/gfx.h"

typedef union {
    u32 *word;
    GsAdPair *pair;
} GsPacketCursor;

void func_00115CE8(s32 sbp, s32 sbw, s32 spsm, s32 src_x, s32 src_y, s32 width, s32 height, s32 dbp,
        s32 dbw, s32 dpsm, s32 dst_x, s32 dst_y) {
    u32 *cursor = D_01ADDC60;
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
    pairs[0].data = (s64)src_x | ((s64)src_y << 16) | ((s64)dst_x << 32) | ((s64)dst_y << 48) | ((s64)3 << 59);
    pairs[0].reg = GS_REG_TRXPOS;
    pairs[1].data = (s64)width | ((s64)height << 32);
    pairs[1].reg = GS_REG_TRXREG;
    pairs[2].data = GS_TRXDIR_LOCAL_TO_LOCAL;
    pairs[2].reg = GS_REG_TRXDIR;
    pairs += 3;
    p.pair = pairs;
    GifDma_SendChainWithTag((u32)D_01ADDC60, (p.word - D_01ADDC60) / 4);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}
