#include "common.h"
#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "game_work.h"
#include "game/gfx.h"

void ModelPacket_SendToVu1WithVectors(void *packet, sceVu0FMATRIX view_mat, sceVu0FMATRIX light_mat,
        sceVu0FMATRIX color_mat, f32 *vec0, f32 *vec1, ModelInstance *model) {
    Vu1PacketCursor p;

    p.word = D_01ADCA20;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C040000;
    *p.word++ = 0x30000004;
    *p.word++ = (u32)view_mat;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C04000C;
    *p.word++ = 0x30000004;
    *p.word++ = (u32)light_mat;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C040010;
    *p.word++ = 0x30000004;
    *p.word++ = (u32)color_mat;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C010040;
    *p.word++ = 0x30000001;
    *p.word++ = (u32)vec0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C010041;
    *p.word++ = 0x30000001;
    *p.word++ = (u32)vec1;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C010014;
    *p.word++ = 0x30000001;
    *p.word++ = (u32)stage_control->settings.fog_vec;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x20000000;
    *p.word++ = (u32)packet;
    *p.word++ = 0;
    *p.word = 0;
    while (*D1_CHCR & D_CHCR_STR) {
    }

    ModelPacket_BindBoneMatrices(model);
    FlushCache(0);
    *D1_MADR = 0;
    *D1_TADR = (s32)D_01ADCA20;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

void ModelPacket_SendToVu1(
        void *packet, sceVu0FMATRIX light_mat, sceVu0FMATRIX color_mat, ModelInstance *model) {
    Vu1PacketCursor p;

    p.word = D_01ADCBB0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C040000;
    *p.word++ = 0x30000004;
    *p.word++ = (u32)world_view_matrix;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C04000C;
    *p.word++ = 0x30000004;
    *p.word++ = (u32)light_mat;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000001;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C040010;
    *p.word++ = 0x30000004;
    *p.word++ = (u32)color_mat;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x10000002;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0;
    *p.word++ = 0x6C010014;
    *p.row++ = D_001FF330;
    *p.word++ = 0x20000000;
    *p.word++ = (u32)packet;
    *p.word++ = 0;
    *p.word = 0;
    while (*D1_CHCR & D_CHCR_STR) {
    }

    ModelPacket_BindBoneMatrices(model);
    FlushCache(0);
    *D1_TADR = (s32)D_01ADCBB0;
    *D1_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}
