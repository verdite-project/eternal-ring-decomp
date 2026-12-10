/* Font state reset, data loading, and GS glyph texture upload helpers. */
#include "common.h"
#include "game/core.h"
#include "sdk/eeregs.h"
#include "item/item_act_h.h"
#include "sdk/libgraph.h"
#include "game/item.h"
#include "game/ui.h"
#include "sdk/eekernel.h"
#include "game/gfx.h"

void item_act_h_reset_font_state(void) {
    D_0035C544 = 0;
    D_0035C33C = 0x270F;
    D_0035C548 = 0;
}

void item_act_h_init_font_data(u8 *font_buf) {
    Texture_UploadTableMode1(6, stage_asset_buf_a, 1);
    CdArchive_ReadEntry(5, icon_images, 0, 0);
    CdArchive_WaitAll();
    D_0035C540 = font_buf;
    D_0035C548 = 0;
    D_0035C530 = font_buf + 0x108C00;
}

void item_act_h_upload_glyph_tex(void *glyph_data, void *clut_data, s32 flags) {
    sceGsLoadImage load_img;

    sceGsSetDefLoadImage(&load_img, 0x3B20, 0, 0x13, 0, 0, (flags & 0x10) ? 0x18 : 0x10, 0x18);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, glyph_data);
    if (flags & 1) {
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        sceGsSetDefLoadImage(&load_img, 0x3FFC, 1, 0, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, clut_data);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}

void item_act_h_upload_small_glyph(s32 glyph_idx, s32 load_clut) {
    sceGsLoadImage load_img;

    sceGsSetDefLoadImage(&load_img, 0x3B20, 0, 0x13, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, D_0035C540 + (glyph_idx * 0x100 + 0xBA000));
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    if (load_clut != 0) {
        sceGsSetDefLoadImage(&load_img, 0x3FFC, 1, 0, 0, 0, 0x10, 0x10);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, D_0035C540);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
