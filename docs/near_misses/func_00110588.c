/*
 * func_00110588 (0x110588): near 49 of 61.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "gs_reg.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"

void func_00110588(void) {
    GsAdCursor p;
    GsAdPair *pairs;

    p.word = D_01ADD530;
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
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = 0x44;
    pairs[1].reg = GS_REG_ALPHA_2;
    pairs += 2;
    pairs[0].data = 0x70FF5;
    pairs[0].reg = GS_REG_TEST_1;
    pairs[1].data = 0x70FF5;
    pairs[1].reg = GS_REG_TEST_2;
    pairs[2].data = stage_control->fog.red | (stage_control->fog.green << 8)
            | (stage_control->fog.blue << 16);
    pairs[2].reg = GS_REG_FOGCOL;
    pairs += 3;
    p.pair = pairs;
    GifDma_SendChainWithTag((u32)D_01ADD530, (p.word - D_01ADD530) / 4);
}

void func_00110678(void) {
    GsAdCursor p;
    GsAdPair *pairs;

    p.word = D_01ADD6C0;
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
    pairs[0].data = 0;
    pairs[0].reg = GS_REG_PABE;
    pairs[1].data = 0x48;
    pairs[1].reg = GS_REG_ALPHA_2;
    pairs += 2;
    pairs[0].data = 0x70FF5;
    pairs[0].reg = GS_REG_TEST_1;
    pairs[1].data = 0x71FF1;
    pairs[1].reg = GS_REG_TEST_2;
    pairs[2].data = 0;
    pairs[2].reg = GS_REG_FOGCOL;
    pairs += 3;
    p.pair = pairs;
    GifDma_SendChainWithTag((u32)D_01ADD6C0, (p.word - D_01ADD6C0) / 4);
}

void func_00110748(s32 a, s32 b, s32 c, s32 d, s32 fix, s32 context) {
    GsAdCursor p;

    p.word = D_01ADD850;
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
    GifDma_SendChainWithTag((u32)D_01ADD850, (p.word - D_01ADD850) / 4);
}

void func_001107F8(s32 alpha_test, s32 alpha_method, s32 alpha_ref, s32 alpha_fail,
        s32 dest_alpha_test, s32 dest_alpha_mode, s32 depth_test, s32 depth_method, s32 context) {
    GsAdCursor p;

    p.word = D_01ADD8D0;
    *p.word++ = 0x8001;
    *p.word++ = 0x10004000;
    *p.word++ = 0xE;
    *p.word++ = 0;
    p.pair->data = (s64)alpha_test | ((s64)alpha_method << 1) | ((s64)alpha_ref << 4)
            | ((s64)alpha_fail << 12) | ((s64)dest_alpha_test << 14) | ((s64)dest_alpha_mode << 15)
            | ((s64)depth_test << 16) | ((s64)depth_method << 17);
    if (context == 1) {
        p.pair->reg = GS_REG_TEST_1;
    } else {
        p.pair->reg = GS_REG_TEST_2;
    }
    p.pair++;
    GifDma_SendChainWithTag((u32)D_01ADD8D0, (p.word - D_01ADD8D0) / 4);
}

void func_001108B8(s32 zbp, s32 psm, s32 zmsk, s32 context) {
    GsAdCursor p;

    p.word = D_01ADD950;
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
    GifDma_SendChainWithTag((u32)D_01ADD950, (p.word - D_01ADD950) / 4);
}
