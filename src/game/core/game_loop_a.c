/* SPR GIF tag setup and VIF1 DMA packet submission helpers. */
#include "common.h"
#include "sdk/eeregs.h"
#include "core/game_loop_a.h"
#include "game/core.h"
#include "sdk/eekernel.h"

void game_loop_a_set_spr_gif_tag(void) {
    GameLoopASpr *spr = GAME_LOOP_A_SPR;

    spr->tag_90.words[2] = 0x41;
    spr->tag_90.words[3] = 0;
}

void game_loop_a_send_vif1_light_packet(void *call_addr, sceVu0FMATRIX *view_mat,
        sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat) {
    u32 *cursor;

    cursor = D_01ADC700;
    *cursor++ = 0x10000001;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x6C040000;
    *cursor++ = 0x30000004;
    *cursor++ = (u32)view_mat;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x10000001;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x6C04000C;
    *cursor++ = 0x30000004;
    *cursor++ = (u32)light_mat;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x10000001;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x6C040010;
    *cursor++ = 0x30000004;
    *cursor++ = (u32)color_mat;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x10000001;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x6C010014;
    *cursor++ = 0x30000001;
    *cursor++ = (u32)stage_control->settings.fog_vec;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x20000000;
    *cursor++ = (u32)call_addr;
    *cursor++ = 0;
    *cursor = 0;
    FlushCache(0);
    while (*D1_CHCR & D_CHCR_STR) {
    }

    *D1_TADR = (s32)D_01ADC700;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

void game_loop_a_send_vif1_matrix_packet(u32 call_addr, u32 ref_addr) {
    u32 *cursor;

    cursor = D_01ADC890;
    *cursor++ = 0x10000001;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x6C040000;
    *cursor++ = 0x30000004;
    *cursor++ = ref_addr;
    *cursor++ = 0;
    *cursor++ = 0;
    *cursor++ = 0x20000000;
    *cursor++ = call_addr;
    *cursor++ = 0;
    *cursor = 0;
    FlushCache(0);
    while (*D1_CHCR & D_CHCR_STR) {
    }

    *D1_TADR = (s32)D_01ADC890;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}
