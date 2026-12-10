/* GS A+D register state packet submission helpers over GIF channel 2. */
#include "gfx/gs_state.h"
#include "gfx/gs.h"
#include "core/display.h"
#include "game/core.h"
#include "game/gfx.h"

void GsState_SetTexA(s32 ta0, s32 aem, s32 ta1) {
    u32 *cursor = D_01ADD9D0;
    GsAdPair *pairs;

    *cursor++ = 0x8001;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    pairs = (GsAdPair *)cursor;
    pairs[0].data = (s64)ta0 | ((s64)aem << 15) | ((s64)ta1 << 32);
    pairs[0].reg = GS_REG_TEXA;
    pairs++;
    GifDma_SendChainWithTag((u32)D_01ADD9D0, ((u32 *)pairs - D_01ADD9D0) / 4);
}

void GsState_SetFogColor(s32 red, s32 green, s32 blue) {
    u32 *cursor = D_01ADDA50;
    GsAdPair *pairs;

    *cursor++ = 0x8001;
    *cursor++ = 0x10004000;
    *cursor++ = 0xE;
    *cursor++ = 0;
    pairs = (GsAdPair *)cursor;
    pairs[0].data = (s64)red | ((s64)green << 8) | ((s64)blue << 16);
    pairs[0].reg = GS_REG_FOGCOL;
    pairs++;
    GifDma_SendChainWithTag((u32)D_01ADDA50, ((u32 *)pairs - D_01ADDA50) / 4);
}
