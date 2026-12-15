/* GS VRAM slot buffer restore and guarded animation binding wrapper. */
#include "common.h"
#include "gfx/tex_ops_a.h"
#include "sdk/stdio.h"
#include "game/gfx.h"
#include "sdk/eekernel.h"

void tex_ops_a_load_slot_buffers(s32 slot) {
    sceGsLoadImage load_img;

    if (tex_slot_upper_bank != 0) {
        sceGsSetDefLoadImage(&load_img, 0x3C20, 1, 0, 0, 0, 0x40, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, tex_slot_clut_bufs + (slot << 13));
        sceGsSetDefLoadImage(&load_img, 0x2340, 8, 0, 0, 0, 0x200, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, tex_slot_page_bufs + (slot << 16));
    } else {
        sceGsSetDefLoadImage(&load_img, 0x3C00, 1, 0, 0, 0, 0x40, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, tex_slot_clut_bufs + (slot << 13));
        sceGsSetDefLoadImage(&load_img, 0x2240, 8, 0, 0, 0, 0x200, 0x20);
        FlushCache(0);
        sceGsExecLoadImage(&load_img, tex_slot_page_bufs + (slot << 16));
    }

    tex_slot_upper_bank = (tex_slot_upper_bank == 0);
}

u8 *ModelAnim_LoadMi2File(const char *filename, u8 *data, ModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(filename, data) != 0) {
        printf("Cannot Read MI2 File\n");

        return data;
    }

    return ModelAnim_BindClip(data, model, relocate);
}
