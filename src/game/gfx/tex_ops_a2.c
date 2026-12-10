/* GS VRAM slot buffer restore and guarded animation binding wrapper. */
#include "common.h"
#include "gfx/tex_ops_a.h"
#include "game/gfx.h"
#include "sdk/eekernel.h"

void tex_ops_a_load_slot_buffers(s32 slot) {
    sceGsLoadImage load_img;

    if (D_0035B8E4 != 0) {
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

    D_0035B8E4 = (D_0035B8E4 == 0);
}

u8 *tex_ops_a_bind_anim_guarded(s32 guard_flag, u8 *data, ModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(guard_flag, data) != 0) {
        printf(D_003541B0);

        return data;
    }

    return ModelAnim_BindClip(data, model, relocate);
}
