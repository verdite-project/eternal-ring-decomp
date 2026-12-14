/*
 * func_00166410 (0x166410): near 2 of 107.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * In its unit it also needs game/ui.h included.
 */
void func_00166410(s32 image, s32 tex_vram, s32 clut_vram) {
    sceGsLoadImage transfer;
    s32 width_blocks;
    s32 tex_dbp;

    Texture_SendTexFlush();
    if (clut_vram == 0) {
        clut_vram = 0x3C40;
    }
    tex_dbp = tex_vram != 0 ? tex_vram : 0x2640;
    width_blocks = ui_image_headers[image]->width / 64;
    if (ui_image_headers[image]->width & 0x3F) {
        width_blocks++;
    }
    sceGsSetDefLoadImage(&transfer, tex_dbp, width_blocks, 0x13, 0, 0,
            ui_image_headers[image]->width, ui_image_headers[image]->height);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, ui_image_data + ui_image_headers[image]->image_offset);
    GS_WAIT_TRANSFER_IDLE();
    sceGsSetDefLoadImage(&transfer, clut_vram, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(&transfer, ui_image_data + ui_image_headers[image]->clut_offset);
    GS_WAIT_TRANSFER_IDLE();
}
