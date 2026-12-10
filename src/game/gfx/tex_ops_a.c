/* GS VRAM texture page load and store transfers. */
#include "common.h"
#include "sdk/eeregs.h"
#include "gfx/tex_ops_a.h"
#include "game/gfx.h"
#include "sdk/eekernel.h"

void tex_ops_a_load_vram_pair(s32 use_alt) {
    sceGsLoadImage load_img;

    *TEX_OPS_A_GIF_MODE |= 4;
    if (use_alt != 0) {
        sceGsSetDefLoadImage(&load_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, memory_arena->vram_buf_b);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }

        sceGsSetDefLoadImage(&load_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, memory_arena->vram_buf_b + 0x40000);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }

        return;
    }

    sceGsSetDefLoadImage(&load_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, memory_arena->mid_base);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }

    sceGsSetDefLoadImage(&load_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, memory_arena->mid_base + 0x40000);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void tex_ops_a_store_vram_pair(s32 use_alt) {
    sceGsStoreImage store_img;

    if (use_alt != 0) {
        sceGsSetDefStoreImage(&store_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecStoreImage(&store_img, memory_arena->vram_buf_b);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }

        sceGsSetDefStoreImage(&store_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecStoreImage(&store_img, memory_arena->vram_buf_b + 0x40000);
        while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
        }

        return;
    }

    sceGsSetDefStoreImage(&store_img, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, memory_arena->mid_base);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }

    sceGsSetDefStoreImage(&store_img, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, memory_arena->mid_base + 0x40000);
    while ((*D2_CHCR & D_CHCR_STR) || (*GIF_STAT & GIF_STAT_APATH)) {
    }
}

void tex_ops_a_load_vram_half(s32 slot) {
    *TEX_OPS_A_GIF_MODE |= 4;
    if (slot == 0) {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->mid_base);
    } else if (slot == 1) {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->mid_base + 0x40000);
    } else if (slot == 2) {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1A40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->vram_buf_b + 0x20);
    } else {
        sceGsSetDefLoadImage(&tex_gs_load_image, 0x1E40, 8, 0, 0, 0, 0x200, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&tex_gs_load_image, memory_arena->vram_buf_b + 0x40020);
    }
}

void Texture_CaptureTableToSlot(void *buf, s32 slot) {
    TextureTableHeader *table;
    TextureTableEntry *entry;
    u8 *base;
    TextureChunkAddr chunk;
    sceGsStoreImage store_img;
    sceGsLoadImage load_img;
    u32 i;

    table = buf;
    base = buf;
    sceGsSetDefStoreImage(&store_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, EE_SPR);
    sceGsSetDefStoreImage(&store_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, stage_asset_buf_a + VRAM_SAVE_HALF);
    entry = table->entries;
    for (i = 0; i < table->entry_count; i++) {
        chunk.addr = entry[i].offset + (u32)base;
        Texture_UploadChunk(chunk.ptr, 1);
    }

    sceGsSetDefStoreImage(&store_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, tex_slot_clut_bufs + (slot << 13));
    sceGsSetDefStoreImage(&store_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
    FlushCache(0);
    sceGsExecStoreImage(&store_img, tex_slot_page_bufs + (slot << 16));
    sceGsSetDefLoadImage(&load_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, EE_SPR);
    sceGsSetDefLoadImage(&load_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, stage_asset_buf_a + VRAM_SAVE_HALF);
}
