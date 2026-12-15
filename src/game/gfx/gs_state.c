/* GS register writes sent as A+D packets over GIF DMA, one static packet buffer per setter. */
#include "common.h"
#include "gs_reg.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"

void GsState_SetStageDefaults(void) {
    GsAdCursor p;
    GsAdPair *pairs;
    s32 red;
    s32 green;
    s32 blue;

    p.word = gs_stage_state_packet;
    *p.word++ = 0x8007;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    pairs = p.pair;
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = 0xA;
    pairs[1].reg = GS_REG_ALPHA_1;
    pairs += 2;
    p.pair = pairs;
    p.pair[0].data = 0;
    p.pair[0].reg = GS_REG_PABE;
    p.pair[1].data = 0x44;
    p.pair[1].reg = GS_REG_ALPHA_2;
    pairs = p.pair + 2;
    pairs[0].data = 0x70FF5;
    pairs[0].reg = GS_REG_TEST_1;
    pairs[1].data = 0x70FF5;
    pairs[1].reg = GS_REG_TEST_2;
    red = stage_control->settings.fog_red;
    green = stage_control->settings.fog_green;
    blue = stage_control->settings.fog_blue;
    pairs[2].data = (s64)red | ((s64)green << 8) | ((s64)blue << 16);
    pairs[2].reg = GS_REG_FOGCOL;
    p.pair = pairs + 3;
    GifDma_SendChainWithTag((uptr)gs_stage_state_packet, (p.word - gs_stage_state_packet) / 4);
}

void GsState_SetBlackFogDefaults(void) {
    GsAdCursor p;
    GsAdPair *pairs;

    p.word = gs_black_fog_state_packet;
    *p.word++ = 0x8007;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    pairs = p.pair;
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = 0x48;
    pairs[1].reg = GS_REG_ALPHA_1;
    pairs += 2;
    p.pair = pairs;
    p.pair[0].data = 0;
    p.pair[0].reg = GS_REG_PABE;
    p.pair[1].data = 0x48;
    p.pair[1].reg = GS_REG_ALPHA_2;
    pairs = p.pair + 2;
    pairs[0].data = 0x70FF5;
    pairs[0].reg = GS_REG_TEST_1;
    pairs[1].data = 0x71FF1;
    pairs[1].reg = GS_REG_TEST_2;
    pairs[2].data = 0;
    pairs[2].reg = GS_REG_FOGCOL;
    p.pair = pairs + 3;
    GifDma_SendChainWithTag(
            (uptr)gs_black_fog_state_packet, (p.word - gs_black_fog_state_packet) / 4);
}

void GsState_SetAlpha(s32 a, s32 b, s32 c, s32 d, s32 fix, s32 context) {
    GsAdCursor p;

    p.word = gs_alpha_packet;
    *p.word++ = 0x8002;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair[0].data = 0;
    p.pair[0].reg = GS_REG_PABE;
    p.pair[1].data = (s64)a | ((s64)b << 2) | ((s64)c << 4) | ((s64)d << 6) | ((s64)fix << 32);
    if (context == 1) {
        p.pair[1].reg = GS_REG_ALPHA_1;
    } else {
        p.pair[1].reg = GS_REG_ALPHA_2;
    }

    p.pair += 2;
    GifDma_SendChainWithTag((u32)gs_alpha_packet, (p.word - gs_alpha_packet) / 4);
}

void GsState_SetTest(s32 alpha_test, s32 alpha_method, s32 alpha_ref, s32 alpha_fail,
        s32 dest_alpha_test, s32 dest_alpha_mode, s32 depth_test, s32 depth_method, s32 context) {
    GsAdCursor p;

    p.word = gs_test_packet;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair->data = (s64)alpha_test | ((s64)alpha_method << 1) | ((s64)alpha_ref << 4) |
                   ((s64)alpha_fail << 12) | ((s64)dest_alpha_test << 14) |
                   ((s64)dest_alpha_mode << 15) | ((s64)depth_test << 16) |
                   ((s64)depth_method << 17);
    if (context == 1) {
        p.pair->reg = GS_REG_TEST_1;
    } else {
        p.pair->reg = GS_REG_TEST_2;
    }

    p.pair++;
    GifDma_SendChainWithTag((u32)gs_test_packet, (p.word - gs_test_packet) / 4);
}

void GsState_SetZbuf(s32 zbp, s32 psm, s32 zmsk, s32 context) {
    GsAdCursor p;

    p.word = gs_zbuf_packet;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair->data = zbp | ((s64)psm << 24) | ((s64)zmsk << 32);
    if (context == 1) {
        p.pair->reg = GS_REG_ZBUF_1;
    } else {
        p.pair->reg = GS_REG_ZBUF_2;
    }

    p.pair++;
    GifDma_SendChainWithTag((u32)gs_zbuf_packet, (p.word - gs_zbuf_packet) / 4);
}

void GsState_SetTexA(s32 ta0, s32 aem, s32 ta1) {
    GsAdCursor p;
    GsAdPair *pairs;

    p.word = gs_texa_packet;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    pairs = p.pair;
    pairs[0].data = (s64)ta0 | ((s64)aem << 15) | ((s64)ta1 << 32);
    pairs[0].reg = GS_REG_TEXA;
    pairs++;
    p.pair = pairs;
    GifDma_SendChainWithTag((u32)gs_texa_packet, (p.word - gs_texa_packet) / 4);
}

void GsState_SetFogColor(s32 red, s32 green, s32 blue) {
    GsAdCursor p;
    GsAdPair *pairs;

    p.word = gs_fogcol_packet;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    pairs = p.pair;
    pairs[0].data = (s64)red | ((s64)green << 8) | ((s64)blue << 16);
    pairs[0].reg = GS_REG_FOGCOL;
    pairs++;
    p.pair = pairs;
    GifDma_SendChainWithTag((u32)gs_fogcol_packet, (p.word - gs_fogcol_packet) / 4);
}

void GsState_SetTex1(s32 lcm, s32 mxl, s32 mmag, s32 mmin, s32 mtba, s32 l, s32 k, s32 context) {
    GsAdCursor p;

    p.word = gs_tex1_packet;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair->data = (s64)lcm | ((s64)mxl << 2) | ((s64)mmag << 5) | ((s64)mmin << 6) |
                   ((s64)mtba << 9) | ((s64)l << 19) | ((s64)k << 32);
    if (context == 1) {
        p.pair->reg = GS_REG_TEX1_1;
    } else {
        p.pair->reg = GS_REG_TEX1_2;
    }

    p.pair++;
    GifDma_SendChainWithTag((u32)gs_tex1_packet, (p.word - gs_tex1_packet) / 4);
}

void GsState_SetTex2(s32 psm, s32 cbp, s32 cpsm, s32 csm, s32 csa, s32 cld, s32 context) {
    GsAdCursor p;

    p.word = gs_tex2_packet;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair->data = ((s64)psm << 20) | ((s64)cbp << 37) | ((s64)cpsm << 51) | ((s64)csm << 55) |
                   ((s64)csa << 56) | ((s64)cld << 61);
    if (context == 1) {
        p.pair->reg = GS_REG_TEX2_1;
    } else {
        p.pair->reg = GS_REG_TEX2_2;
    }

    p.pair++;
    GifDma_SendChainWithTag((u32)gs_tex2_packet, (p.word - gs_tex2_packet) / 4);
}
